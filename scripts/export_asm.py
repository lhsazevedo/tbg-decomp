#!/usr/bin/env python3
"""Export, from another release's 1ST_READ.BIN, the asm of every unit whose
code or data differs from the original.

  scripts/export_asm.py --version reva BINARY [UNIT ...]

Needs a fresh `./build.py matching` (the original): its map and objects give
every symbol's original address and name. Each object of the map is looked
up in BINARY at its original address plus the running shift; one found equal
(pointer words aside) is placed there, one that is not is a changed unit.
Function starts inside a run of changed units are mapped through an
instruction alignment of the original bytes with BINARY's, and must land on
an address BINARY itself calls or points at.

Each changed unit with code (or each UNIT given) is disassembled into
asm/<version>/<unit>.src in the archives' style, every pointer resolved to
our names, then assembled and compared with BINARY, relocations resolved.
Changed units without code are only listed.
"""
import argparse
import bisect
import difflib
import hashlib
import json
import os
import platform
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
import build  # noqa: E402

BASE = 0x8C010000
OUT = ROOT / "build" / "output_matching"
SH4OBJTEST = ROOT / "build" / "tools" / "sh4objtest"
OBJDUMP = os.environ.get("OBJDUMP", "sh-elf-objdump")


def u32(buf, off):
    return int.from_bytes(buf[off:off + 4], "little")


def u16(buf, off):
    return int.from_bytes(buf[off:off + 2], "little")


def is_ptr(w):
    return w >> 24 == 0x8C


def inspect(path):
    return json.loads(subprocess.run([str(SH4OBJTEST), "inspect", "--format=json", str(path)],
                                     capture_output=True, text=True, check=True).stdout)


# ---------------------------------------------------------------- original build

def parse_map(path):
    """-> ([(section, module, start, length)] in map order, {symbol: address})"""
    mods, syms = [], {}
    sec = pending = None
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"^(\S+)\s+H'([0-9A-F]{8})\s+-\s+H'[0-9A-F]{8}\s+H'([0-9A-F]{8})", line)
        if m and m.group(1) != "*":
            sec, pending = m.group(1), (int(m.group(2), 16), int(m.group(3), 16))
            continue
        m = re.match(r"^\s+H'([0-9A-F]{8})\s+-\s+H'[0-9A-F]{8}\s+H'([0-9A-F]{8})", line)
        if m and sec:
            pending = (int(m.group(1), 16), int(m.group(2), 16))
            continue
        m = re.match(r"^\s{14}(\S+)\s+\S+\s*$", line)
        if m and sec and pending:
            mods.append((sec, m.group(1), *pending))
            pending = None
            continue
        m = re.match(r"^(_\w+)\s+H'([0-9A-F]{8})\s+(?:ENT|DAT)", line)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    return mods, syms


def unit_objects():
    """unit name -> its object in the original matching build."""
    out = {}
    for unit in build.UNITS:
        name = Path(unit).name
        if unit in build.EXTRA_UNITS:
            continue
        asm = OUT / build.DECOMPILED_ASM_DIR / f"{name}.obj"
        out[name] = asm if (ROOT / build.DECOMPILED_ASM_DIR / f"{name}.src").exists() \
            else OUT / "src" / f"{unit}.obj"
    return out


class Unit:
    """One game object: its sections and symbols, as the original build has them."""

    def __init__(self, name, path):
        self.name = name
        d = inspect(path)
        self.secs = {s["name"]: s for s in d["sections"]}
        idx = {s["index"]: s["name"] for s in d["sections"]}
        self.exported = set()
        self.syms = {}  # name -> (section, offset)
        for s in d["sections"]:
            for e in s["exports"]:
                self.exported.add(e["name"])
                self.syms[e["name"]] = (s["name"], e["offset"])
        for x in d["debugSymbols"]:
            if x["section"] is None or x["address"] is None:
                continue
            sec = idx[x["section"]]
            if x["type"] == "Func" or (x["type"] == "Var" and sec != "P") or (
                    x["type"] == "Label" and x["name"].startswith("_") and "_8c" in x["name"]):
                name = x["externalName"] or "_" + x["name"].lstrip("_")
                self.syms.setdefault(name, (sec, x["address"]))

    def functions(self):
        return sorted((off, n) for n, (s, off) in self.syms.items() if s == "P")


# ---------------------------------------------------------------- placement

def masked_equal(a, b):
    if a == b:
        return True
    if len(a) != len(b):
        return False
    for i in range(0, len(a) - 3, 4):
        wa, wb = a[i:i + 4], b[i:i + 4]
        if wa != wb and not (wa[3] == 0x8C and wb[3] == 0x8C):
            return False
    return a[len(a) & ~3:] == b[len(b) & ~3:]


def place(mods, orig, target):
    """Every module section inside the image -> its address in target, or None
    for a changed one (its start is then the running shift's)."""
    end = BASE + len(orig)
    placed, delta = {}, 0
    for sec, mod, start, length in mods:
        if length and start < BASE:  # IP.BIN
            placed[(sec, mod)] = (start, True)
    for sec, mod, start, length in sorted((m for m in mods if m[3] and BASE <= m[2] < end),
                                          key=lambda m: m[2]):
        a = orig[start - BASE:start - BASE + length]
        def at(d):
            t = start + d - BASE
            return 0 <= t and t + length <= len(target) and masked_equal(a, target[t:t + length])
        if at(delta):
            placed[(sec, mod)] = (start + delta, True)
            continue
        found = None
        if length >= 8:
            for k in sorted(range(-0x40, 0x400), key=abs):
                if k and at(delta + k):
                    found = delta + k
                    break
        if found is None:
            placed[(sec, mod)] = (start + delta, False)
        else:
            delta = found
            placed[(sec, mod)] = (start + delta, True)
    bss = len(target) - len(orig)
    for sec, mod, start, length in mods:
        if length and start >= end:
            placed[(sec, mod)] = (start + bss, True)
    return placed


# ---------------------------------------------------------------- disassembly

LINE = re.compile(r"^\s*([0-9a-f]+):\t[0-9a-f]{2} [0-9a-f]{2}\s*\t(\S+)\s*(.*)$")


def disassemble(buf, addr):
    """address -> (mnemonic, operands) for every halfword."""
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(buf)
        f.flush()
        text = subprocess.run([OBJDUMP, "-D", "-b", "binary", "-m", "sh4", "-EL",
                               f"--adjust-vma={addr:#x}", f.name],
                              capture_output=True, text=True, check=True).stdout
    out = {}
    for line in text.splitlines():
        m = LINE.match(line)
        if m:
            out[int(m.group(1), 16)] = (m.group(2), m.group(3).split("!")[0].strip())
    return out


def s8(x):
    return x - 0x100 if x & 0x80 else x


def s12(x):
    return x - 0x1000 if x & 0x800 else x


def kind(w):
    hi, top = w >> 12, w >> 8
    if hi == 0xA:
        return "bra"
    if hi == 0xB:
        return "bsr"
    if top in (0x89, 0x8B, 0x8D, 0x8F):
        return {0x89: "bt", 0x8B: "bf", 0x8D: "bt/s", 0x8F: "bf/s"}[top]
    if w == 0x000B:
        return "rts"
    if w & 0xF0FF == 0x402B:
        return "jmp"
    if w & 0xF0FF == 0x400B:
        return "jsr"
    if w & 0xF0FF == 0x0023:
        return "braf"
    if w & 0xF0FF == 0x0003:
        return "bsrf"
    if hi == 0x9:
        return "movw_pc"
    if hi == 0xD:
        return "movl_pc"
    if top == 0xC7:
        return "mova"
    return None


DELAYED = {"bra", "bsr", "rts", "jmp", "jsr", "braf", "bsrf", "bt/s", "bf/s"}
ENDS = {"bra", "rts", "jmp", "braf"}


def branch_target(pc, w, k):
    if k in ("bra", "bsr"):
        return pc + 4 + 2 * s12(w & 0xFFF)
    return pc + 4 + 2 * s8(w & 0xFF)


def pcrel_target(pc, w, k):
    if k == "movw_pc":
        return pc + 4 + 2 * (w & 0xFF)
    return (pc & ~3) + 4 + 4 * (w & 0xFF)


class Code:
    """Recursive descent over [start, end) of target from the function starts:
    code halfwords, branch targets, pool slots, jump tables."""

    def __init__(self, buf, starts, end):
        self.buf = buf
        self.code, self.targets, self.slots, self.jt = set(), set(), {}, set()
        bounds = sorted(starts) + [end]
        for i, s in enumerate(bounds[:-1]):
            self.descend(s, bounds[i + 1])

    def hw(self, a):
        return u16(self.buf, a - BASE)

    def descend(self, start, end):
        work = [start]
        while work:
            pc = work.pop()
            while start <= pc < end and pc not in self.code:
                w = self.hw(pc)
                k = kind(w)
                self.code.add(pc)
                self.pcrel(pc)
                if k in ("bra", "bt", "bf", "bt/s", "bf/s"):
                    t = branch_target(pc, w, k)
                    self.targets.add(t)
                    if start <= t < end:
                        work.append(t)
                if k == "braf":
                    for t in self.jump_table(pc, start, end):
                        self.targets.add(t)
                        work.append(t)
                if k in DELAYED:
                    self.code.add(pc + 2)
                    self.pcrel(pc + 2)
                    if k in ENDS:
                        break
                    pc += 4
                    continue
                pc += 2

    def pcrel(self, pc):
        w = self.hw(pc)
        k = kind(w)
        if k == "mova":
            self.slots.setdefault(pcrel_target(pc, w, k), "mova")
        elif k in ("movw_pc", "movl_pc"):
            self.slots[pcrel_target(pc, w, k)] = 2 if k == "movw_pc" else 4

    def jump_table(self, pc, start, end):
        """`mova table,r0; mov.w @(r0,Rx),r0; braf r0`: 16-bit offsets from
        braf+4, counted by a `mov #n,Rk; cmp/hs|cmp/hi Rk,..` before it."""
        mova = next((p for p in range(pc - 2, max(start, pc - 24) - 2, -2)
                     if kind(self.hw(p)) == "mova"), None)
        if mova is None:
            sys.exit(f"braf at {pc:08X} without mova")
        table = pcrel_target(mova, self.hw(mova), "mova")
        count, imms = None, {}
        for p in range(max(start, pc - 40), pc, 2):
            w = self.hw(p)
            if w >> 12 == 0xE:
                imms[(w >> 8) & 0xF] = s8(w & 0xFF)
            elif w & 0xF00F in (0x3002, 0x3006) and (w >> 4) & 0xF in imms:
                count = imms[(w >> 4) & 0xF] + (1 if w & 0xF == 6 else 0)
        if count is None:
            sys.exit(f"braf at {pc:08X}: no table bound")
        self.slots.pop(table, None)
        out = []
        for i in range(count):
            e = self.hw(table + 2 * i)
            self.jt.add(table + 2 * i)
            out.append(pc + 4 + (e - 0x10000 if e & 0x8000 else e))
        self.slots[table] = "table"
        return out


# ---------------------------------------------------------------- symbols in target

class Layout:
    def __init__(self, mods, map_syms, units, placed, funcs):
        """funcs: name -> target address for functions of changed P sections."""
        self.mods = mods
        self.placed = placed
        self.addr = {}                  # name -> target address
        self.owner = {}                 # name -> (section, module)
        self.ranges = []                # (target start, target end, section, module)
        self.changed_data = set()
        msort = sorted((s, sec, mod, ln) for sec, mod, s, ln in mods if ln)
        starts = [m[0] for m in msort]
        ends = self.target_ends(msort)
        for (s, sec, mod, ln), e in zip(msort, ends):
            self.ranges.append((placed[(sec, mod)][0], e, sec, mod))
            if not placed[(sec, mod)][1] and sec != "P":
                self.changed_data.add((sec, mod))
        self.ranges.sort()
        self.rstarts = [r[0] for r in self.ranges]
        for name, u in units.items():
            for sym, (sec, off) in u.syms.items():
                if sec == "P" and not placed[("P", name)][1]:
                    if sym in funcs:
                        self.addr[sym] = funcs[sym]
                else:
                    self.addr[sym] = placed[(sec, name)][0] + off
                self.owner[sym] = (sec, name)
        for sym, a in map_syms.items():
            if sym in self.addr:
                continue
            i = bisect.bisect_right(starts, a) - 1
            s, sec, mod, ln = msort[i]
            if s <= a < s + max(ln, 1):
                self.addr[sym] = placed[(sec, mod)][0] + a - s
                self.owner[sym] = (sec, mod)
        self.by_module = {}
        for sym, a in self.addr.items():
            self.by_module.setdefault(self.owner[sym], []).append((a, sym))
        for v in self.by_module.values():
            v.sort()

    def target_ends(self, msort):
        """A placed module ends where it did plus the shift; a changed one where
        the next one starts, less the original gap."""
        ends = []
        for i, (s, sec, mod, ln) in enumerate(msort):
            t, ok = self.placed[(sec, mod)]
            if ok or i + 1 == len(msort):
                ends.append(t + ln)
            else:
                ns, nsec, nmod, _ = msort[i + 1]
                ends.append(self.placed[(nsec, nmod)][0] - (ns - s - ln))
        return ends

    def section_of(self, v):
        i = bisect.bisect_right(self.rstarts, v) - 1
        if i >= 0:
            s, e, sec, mod = self.ranges[i]
            if s <= v < e or (v == e and e > s):
                return sec, mod, s
        return None

    def symbolize(self, v, unit):
        """pointer value -> 'sym' / 'sym+H'off'', or None. Unnamed data of
        unit itself is reached from its section's start label."""
        hit = self.section_of(v)
        if not hit:
            return None
        sec, mod, start = hit
        lst = self.by_module.get((sec, mod), [])
        i = bisect.bisect_right(lst, (v, "\x7f")) - 1
        if i < 0:
            if mod != unit:
                return None
            lst, i = [(start, start_label(sec, start))], 0
        a, sym = lst[i]
        if (sec, mod) in self.changed_data and a != v:
            print(f"warning: {v:08X} = {sym}+{v - a:#x} inside changed {mod} {sec}",
                  file=sys.stderr)
        return sym if a == v else f"{sym}+H'{v - a:X}"


def start_label(sec, addr):
    return f"L{sec}_{addr:08x}"


# ---------------------------------------------------------------- function starts

def tokens(buf, start, end):
    dis = disassemble(buf[start - BASE:end - BASE], start)
    out = []
    for a in range(start, end, 2):
        if a % 4 == 0 and a + 4 <= end and is_ptr(u32(buf, a - BASE)):
            out.append("PTR")
        elif a % 4 == 2 and out and out[-1] == "PTR":
            out.append("PTR2")
        else:
            m, ops = dis.get(a, ("?", ""))
            out.append(m + " " + re.sub(r"0x[0-9a-f]+|-?\d+", "N", ops))
    return out


def code_refs(target, start, end):
    """Addresses in [start, end) that target points at from any word, or bsr's."""
    refs = set()
    for i in range(0, len(target) - 3, 4):
        w = u32(target, i)
        if start <= w < end:
            refs.add(w)
    for a in range(start, end, 2):
        w = u16(target, a - BASE)
        if kind(w) == "bsr":
            t = branch_target(a, w, "bsr")
            if start <= t < end:
                refs.add(t)
    return refs


def map_functions(run, units, orig, target, region):
    """Function name -> target address for a run of consecutive changed P
    sections. run: [(module, orig start)], region: (orig start, orig end,
    target start, target end)."""
    os_, oe, ts, te = region
    a, b = tokens(orig, os_, oe), tokens(target, ts, te)
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    blocks = [(m.a, m.b, m.size) for m in sm.get_matching_blocks() if m.size]
    refs = code_refs(target, ts, te)
    out = []
    for mod, mstart in run:
        for off, name in units[mod].functions():
            i = (mstart + off - os_) // 2
            exact = next((tb + i - ta for ta, tb, n in blocks if ta <= i < ta + n), None)
            if exact is not None:
                t = ts + 2 * exact
                how = "aligned"
            else:
                ta, tb, n = max((x for x in blocks if x[0] <= i), default=(0, 0, 0))
                approx = ts + 2 * (tb + i - ta)
                near = sorted(refs, key=lambda r: abs(r - approx))
                if not near or abs(near[0] - approx) > 0x40:
                    sys.exit(f"{name}: no start near {approx:08X}")
                t, how = near[0], "referenced"
            out.append([name, t, how])
    return snap(target, sorted(out, key=lambda f: f[1]), refs, te)


def covered(c):
    """Halfwords the descent explains: code, pool slots, jump tables."""
    size = {"mova": 4, "table": 2, 2: 2, 4: 4}
    out = set(c.code) | c.jt
    for a, k in c.slots.items():
        out |= set(range(a, a + size[k], 2))
    return out


def snap(target, funcs, refs, end):
    """Code nothing reaches right before a function is its head (the
    alignment pointed into its body): move an unreferenced start back.
    Pools are shared, so a pool slot of any function counts as reached."""
    seen = covered(Code(target, [f[1] for f in funcs], end))
    for f in funcs[1:]:
        a = f[1]
        while a - 2 not in seen and u16(target, a - 2 - BASE) not in (0x0009, 0x0000):
            a -= 2
        if a != f[1]:
            if f[1] in refs:
                sys.exit(f"{f[0]}: unreached code before it at {a:08X}")
            f[1:] = [a, f[2] + f", moved back from {f[1]:08X}"]
    for f in funcs:
        if f[1] not in refs:
            f[2] += ", not referenced"
    return funcs


# ---------------------------------------------------------------- emission

COND = {"bt.s": "BT/S", "bf.s": "BF/S"}


def emit_code(target, lay, unit, start, end, funcs, labels_out):
    """P section lines of [start, end)."""
    starts = {a: n for n, a in funcs}
    code = Code(target, list(starts), end)
    labels = dict((a, n) for a, n in starts.items())
    for t in code.targets:
        if start <= t < end:
            labels.setdefault(t, f"LAB_{t:08x}".replace("LAB_8C", "LAB_8c"))
    for t in code.slots:
        labels.setdefault(t, f"LP_{t:08x}")
    dis = disassemble(target[start - BASE:end - BASE], start)
    labels_out.update(labels)
    seen = covered(code)
    odd = [a for a in range(start, end, 2)
           if a not in seen and u16(target, a - BASE) not in (0x0009, 0x0000)]
    if odd:
        print(f"warning: {unit}: halfwords no code reaches: "
              + " ".join(f"{a:08X}" for a in odd[:8]), file=sys.stderr)
    lines, used = [], set()

    def ref(v):
        """symbol text of a target address from code: own label or global."""
        if v in labels:
            return labels[v]
        s = lay.symbolize(v, unit)
        if s is None:
            sys.exit(f"{unit}: nothing at {v:08X}")
        return s

    a = start
    while a < end:
        if a in labels:
            lines.append(f"{labels[a]}:")
        w = u16(target, a - BASE)
        if a in code.code:
            k = kind(w)
            m, ops = dis.get(a, (".word", ""))
            if k in ("bra", "bsr", "bt", "bf", "bt/s", "bf/s"):
                ops = ref(branch_target(a, w, k))
                if not (start <= branch_target(a, w, k) < end):
                    sys.exit(f"{unit}: branch out of the section at {a:08X}")
            elif k in ("movw_pc", "movl_pc", "mova"):
                t = pcrel_target(a, w, k)
                reg = "R0" if k == "mova" else f"R{(w >> 8) & 0xF}"
                ops = f"{labels[t]},{reg}"
            elif m == ".word":
                lines.append(f"          .DATA.W     H'{w:04X}")
                a += 2
                continue
            m = COND.get(m, m).upper()
            ops = re.sub(r"\b(r\d+|fr\d+|dr\d+|xd\d+|fv\d+|pr|fpul|fpscr|gbr|vbr|macl|mach|xmtrx|pc)\b",
                         lambda x: x.group(1).upper(), ops)
            lines.append(f"          {m:<12}{ops}".rstrip())
            a += 2
            continue
        slot = code.slots.get(a)
        if a % 4 == 0 and a + 4 <= end and slot != 2 and (a + 2) not in labels \
                and (a + 2) not in code.code and a not in code.jt:
            v = u32(target, a - BASE)
            s = lay.symbolize(v, unit) if slot == 4 and is_ptr(v) else None
            if s:
                used.add(s.split("+")[0])
            lines.append(f"          .DATA.L     {s or f'H{chr(39)}{v:08X}'}")
            a += 4
            continue
        lines.append(f"          .DATA.W     H'{w:04X}")
        a += 2
    for line in lines:
        for tok in re.findall(r"\b_\w+", line):
            used.add(tok)
    return lines, used


def emit_data(target, lay, unit, sec, start, length, names, check_relocs):
    """C/D section lines; names: offset -> [label]."""
    lines, used, ptrs = [], set(), set()
    off = 0
    buf = target[start - BASE:start - BASE + length]
    while off < length:
        for n in names.get(off, []):
            lines.append(f"{n}:")
        nxt = min([o for o in names if o > off] + [length])
        if off % 4 == 0 and off + 4 <= nxt:
            v = u32(buf, off)
            s = lay.symbolize(v, unit) if is_ptr(v) else None
            if s:
                used.add(s.split("+")[0])
                ptrs.add(off)
            lines.append(f"          .DATA.L     {s or f'H{chr(39)}{v:08X}'}")
            off += 4
        else:
            n = min(nxt - off, 4 - off % 4) if off % 4 else nxt - off
            lines.append("          .DATA.B     " + ",".join(f"H'{x:02X}" for x in buf[off:off + n]))
            off += n
    if check_relocs is not None and ptrs != check_relocs:
        print(f"warning: {unit} {sec}: pointer words differ from the original's relocations: "
              f"{sorted(ptrs ^ check_relocs)[:8]}", file=sys.stderr)
    return lines, used


def write_unit(path, unit, u, lay, target, version, funcs, ranges):
    """ranges: section -> (target start, length)."""
    body, used, defined = [], set(), set()
    by_sec = {}
    for sym, (sec, off) in u.syms.items():
        by_sec.setdefault(sec, {}).setdefault(off, []).append(sym)
    labels = {}
    if "P" in ranges:
        s, ln = ranges["P"]
        body.append("          .SECTION    P, CODE, ALIGN=4")
        lines, us = emit_code(target, lay, unit, s, s + ln, funcs, labels)
        body += lines
        used |= us
        defined |= {n for n, _ in funcs}
    for sec in ("C", "D"):
        if sec not in ranges:
            continue
        s, ln = ranges[sec]
        names = {o: sorted(v) for o, v in by_sec.get(sec, {}).items()}
        if 0 not in names:
            names[0] = [start_label(sec, s)]
        orig = u.secs[sec]
        relocs = {r["address"] for r in orig["externalRelocations"] + orig["internalRelocations"]} \
            if orig["length"] == ln else None
        body.append(f"          .SECTION    {sec}, DATA, ALIGN=4")
        lines, us = emit_data(target, lay, unit, sec, s, ln, names, relocs)
        body += lines
        used |= us
        defined |= {n for v in names.values() for n in v}
    if "B" in u.secs:
        body.append("          .SECTION    B, DATA, ALIGN=4")
        offs = sorted(by_sec.get("B", {}))
        if not offs or offs[0]:
            sys.exit(f"{unit}: B without a symbol at its start")
        offs.append(u.secs["B"]["length"])
        for o, nx in zip(offs, offs[1:]):
            for n in sorted(by_sec["B"][o]):
                body.append(f"{n}:")
                defined.add(n)
            body.append(f"          .RES.B      {nx - o}")
    head = [f"; {unit}, {version}: generated by scripts/export_asm.py, do not edit"]
    for n in sorted(used - defined):
        head.append(f"          .IMPORT     {n}")
    public = sorted(n for n in u.syms if n in u.exported)
    private = sorted(n for n in u.syms if n not in u.exported and n in defined)
    head += [f"          .EXPORT     {n}" for n in public]
    if private:
        head.append("          .AIFDEF UNIT_TESTING")
        head += [f"          .EXPORT     {n}" for n in private]
        head.append("          .AENDI")
    path.write_text("\n".join(head + body + ["          .END", ""]))


# ---------------------------------------------------------------- verification

def verify(src, lay, target, ranges):
    """Assemble src and compare each section with target, relocations resolved."""
    os.chdir(ROOT)
    sdk = build.Toolchain(build.PLATFORMS[platform.system()](), False, False)
    obj = build.BUILD / "tmp" / "export_asm.obj"
    sdk.asmsh(Path(os.path.relpath(src, ROOT)), obj)
    d = inspect(obj)
    base = {s["index"]: ranges[s["name"]][0] if s["name"] in ranges else None
            for s in d["sections"]}
    bad = []
    for s in d["sections"]:
        if s["name"] == "B":
            continue
        data = bytearray(bytes.fromhex(s["objectDataHex"]))
        for r in s["externalRelocations"]:
            v = lay.addr[r["name"]] + (r["addend"] or 0) + u32(data, r["address"])
            data[r["address"]:r["address"] + 4] = v.to_bytes(4, "little")
        for r in s["internalRelocations"]:
            v = base[r["sectionIndex"]] + (r["addend"] or 0) + u32(data, r["address"])
            data[r["address"]:r["address"] + 4] = v.to_bytes(4, "little")
        t0 = ranges[s["name"]][0] - BASE
        want = target[t0:t0 + ranges[s["name"]][1]]
        if bytes(data) != want:
            first = next((i for i in range(min(len(data), len(want))) if data[i] != want[i]),
                         min(len(data), len(want)))
            bad.append(f"{s['name']} differs at +{first:#x} (len {len(data):#x}/{len(want):#x})")
    obj.unlink()
    return bad


# ---------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--version", required=True, choices=build.VERSIONS)
    ap.add_argument("binary", type=Path)
    ap.add_argument("units", nargs="*", help="units to export even if unchanged")
    ap.add_argument("-o", "--out-dir", type=Path, help="default: asm/VERSION")
    a = ap.parse_args()

    target = a.binary.read_bytes()
    if hashlib.sha1(target).hexdigest() != build.VERSIONS[a.version][1]:
        sys.exit(f"{a.binary} is not {a.version}")
    orig = (OUT / "tbg.bin").read_bytes()
    if hashlib.sha1(orig).hexdigest() != build.VERSIONS["orig"][1]:
        sys.exit("build/output_matching is not the original: run ./build.py matching")
    mods, map_syms = parse_map(OUT / "tbg.map")
    objs = unit_objects()
    units = {n: Unit(n, p) for n, p in objs.items()}
    placed = place(mods, orig, target)

    changed = sorted({mod for (sec, mod), (_, ok) in placed.items() if not ok},
                     key=lambda m: next(s for sec, mm, s, ln in mods if mm == m))
    print("changed: " + " ".join(changed))
    unknown = [m for m in changed if m not in units]
    if unknown:
        sys.exit(f"changed objects that are not ours: {unknown}")

    # Function starts in each run of consecutive changed P sections.
    pmods = [(mod, s, ln) for sec, mod, s, ln in sorted(mods, key=lambda m: m[2])
             if sec == "P" and ln]
    funcs, report = {}, []
    i = 0
    while i < len(pmods):
        if placed[("P", pmods[i][0])][1]:
            i += 1
            continue
        j = i
        while j < len(pmods) and not placed[("P", pmods[j][0])][1]:
            j += 1
        nxt = pmods[j]
        gap = nxt[1] - (pmods[j - 1][1] + pmods[j - 1][2])
        region = (pmods[i][1], pmods[j - 1][1] + pmods[j - 1][2],
                  placed[("P", pmods[i][0])][0], placed[("P", nxt[0])][0] - gap)
        for name, t, how in map_functions([(m, s) for m, s, _ in pmods[i:j]], units,
                                          orig, target, region):
            funcs[name] = t
            report.append((name, t, how))
        for m, s, _ in pmods[i + 1:j]:
            first = units[m].functions()[0]
            assert first[0] == 0
            placed[("P", m)] = (funcs[first[1]], False)
        i = j

    lay = Layout(mods, map_syms, units, placed, funcs)
    outdir = (a.out_dir or ROOT / "asm" / a.version).resolve()
    outdir.mkdir(exist_ok=True)
    failed = False
    code_changed = [m for m in changed if not placed[("P", m)][1]]
    for unit in code_changed + [u for u in a.units if u not in code_changed]:
        u = units[unit]
        ranges = {}
        for s, e, sec, mod in lay.ranges:
            if mod == unit:
                ranges[sec] = (s, e - s)
        ufuncs = sorted(((n, funcs[n] if n in funcs else lay.addr[n]) for _, n in u.functions()),
                        key=lambda x: x[1])
        path = outdir / f"{unit}.src"
        write_unit(path, unit, u, lay, target, a.version, ufuncs, ranges)
        bad = verify(path, lay, target, ranges)
        sizes = " ".join(f"{k} {v[0]:08X}+{v[1]:#x}" for k, v in sorted(ranges.items()))
        print(f"{unit:24} {sizes}: {'OK' if not bad else '; '.join(bad)}")
        failed |= bool(bad)
    for name, t, how in report:
        if how != "aligned":
            print(f"  {name} at {t:08X}: {how}")
    for m in changed:
        if m not in code_changed:
            print(f"{m}: data only, not exported")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
