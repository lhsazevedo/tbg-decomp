"""Disassemble a unit's address ranges of a binary into an archive-style .src,
pointers resolved to names, then assemble it and compare it with the binary.

Names come from a symbol table, any object with:
  symbolize(value, unit) -> "sym" / "sym+H'off'" / None   (a pointer's name)
  addr                   -> {sym: address}                 (for verify)
"""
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


class Image:
    """A binary as loaded at base."""

    def __init__(self, data, base):
        self.data, self.base = data, base

    def u16(self, a):
        return u16(self.data, a - self.base)

    def u32(self, a):
        return u32(self.data, a - self.base)

    def slice(self, start, end):
        return self.data[start - self.base:end - self.base]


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
    """Recursive descent over [start, end) of img from the function starts:
    code halfwords, branch targets, pool slots, jump tables."""

    def __init__(self, img, starts, end):
        self.img = img
        self.code, self.targets, self.slots, self.jt = set(), set(), {}, set()
        bounds = sorted(starts) + [end]
        for i, s in enumerate(bounds[:-1]):
            self.descend(s, bounds[i + 1])

    def hw(self, a):
        return self.img.u16(a)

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
            print(f"warning: braf at {pc:08X} without mova: its targets left as data",
                  file=sys.stderr)
            return []
        table = pcrel_target(mova, self.hw(mova), "mova")
        count, imms = None, {}
        for p in range(max(start, pc - 40), pc, 2):
            w = self.hw(p)
            if w >> 12 == 0xE:
                imms[(w >> 8) & 0xF] = s8(w & 0xFF)
            elif w & 0xF00F in (0x3002, 0x3006) and (w >> 4) & 0xF in imms:
                count = imms[(w >> 4) & 0xF] + (1 if w & 0xF == 6 else 0)
        if count is None:
            print(f"warning: braf at {pc:08X}: no table bound: its targets left as data",
                  file=sys.stderr)
            return []
        self.slots.pop(table, None)
        out = []
        for i in range(count):
            e = self.hw(table + 2 * i)
            self.jt.add(table + 2 * i)
            out.append(pc + 4 + (e - 0x10000 if e & 0x8000 else e))
        self.slots[table] = "table"
        return out


def covered(c):
    """Halfwords the descent explains: code, pool slots, jump tables."""
    size = {"mova": 4, "table": 2, 2: 2, 4: 4}
    out = set(c.code) | c.jt
    for a, k in c.slots.items():
        out |= set(range(a, a + size[k], 2))
    return out


def start_label(sec, addr):
    return f"L{sec}_{addr:08x}"


# ---------------------------------------------------------------- emission

COND = {"bt.s": "BT/S", "bf.s": "BF/S"}


def emit_code(img, syms, unit, start, end, funcs, labels_out, extra=None):
    """P section lines of [start, end); extra: address -> name of labels the
    descent does not start from."""
    starts = {a: n for n, a in funcs}
    code = Code(img, list(starts), end)
    labels = dict(extra or {})
    labels.update(starts)
    for t in code.targets:
        if start <= t < end:
            labels.setdefault(t, f"LAB_{t:08x}".replace("LAB_8C", "LAB_8c"))
    for t in code.slots:
        labels.setdefault(t, f"LP_{t:08x}")
    dis = disassemble(img.slice(start, end), start)
    labels_out.update(labels)
    seen = covered(code)
    odd = [a for a in range(start, end, 2)
           if a not in seen and img.u16(a) not in (0x0009, 0x0000)]
    if odd:
        print(f"warning: {unit}: halfwords no code reaches: "
              + " ".join(f"{a:08X}" for a in odd[:8]), file=sys.stderr)
    lines, used = [], set()

    def ref(v):
        """symbol text of a target address from code: own label or global."""
        if v in labels:
            return labels[v]
        s = syms.symbolize(v, unit)
        if s is None:
            sys.exit(f"{unit}: nothing at {v:08X}")
        return s

    a = start
    while a < end:
        if a in labels:
            lines.append(f"{labels[a]}:")
        w = img.u16(a)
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
            v = img.u32(a)
            s = syms.symbolize(v, unit) if slot == 4 and is_ptr(v) else None
            if s:
                used.add(s.split("+")[0])
            lines.append(f"          .DATA.L     {s or f'H{chr(39)}{v:08X}'}")
            a += 4
            continue
        lines.append(f"          .DATA.W     H'{w:04X}")
        a += 2
    if end in labels:
        lines.append(f"{labels[end]}:")
    for line in lines:
        for tok in re.findall(r"\b_\w+", line):
            used.add(tok)
    return lines, used


def emit_data(img, syms, unit, sec, start, length, names, check_relocs):
    """C/D section lines; names: offset -> [label]."""
    lines, used, ptrs = [], set(), set()
    off = 0
    buf = img.slice(start, start + length)
    while off < length:
        for n in names.get(off, []):
            lines.append(f"{n}:")
        nxt = min([o for o in names if o > off] + [length])
        if off % 4 == 0 and off + 4 <= nxt:
            v = u32(buf, off)
            s = syms.symbolize(v, unit) if is_ptr(v) else None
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


def write_unit(path, header, img, syms, unit, ranges, funcs, labels, exported,
               bss=None, relocs=None, code_labels=None, bss_section="B", code_sections=("P",)):
    """ranges: section -> (start, length) of the code section (one of
    code_sections) and the data sections, in output order; funcs: [(name,
    address)] in the code; labels: section -> {offset: [name]} for the data
    sections and B; bss: length of the bss_section (not emitted from ranges),
    None for none; relocs: section -> pointer
    offsets to check data against (None or missing: unchecked). Names not in
    exported are exported only under UNIT_TESTING. code_labels: address ->
    name in the code, besides the function starts."""
    body, used, defined = [], set(), set()
    code_labels = code_labels or {}
    names = {n for n, _ in funcs} | set(code_labels.values()) \
        | {n for v in labels.values() for ns in v.values() for n in ns}
    relocs = relocs or {}
    fl = {}
    code = next((sec for sec in ranges if sec in code_sections), None)
    if code:
        s, ln = ranges[code]
        body.append(f"          .SECTION    {code}, CODE, ALIGN=4")
        lines, us = emit_code(img, syms, unit, s, s + ln, funcs, fl, code_labels)
        body += lines
        used |= us
        defined |= {n for n, _ in funcs} | set(code_labels.values())
    for sec in ranges:
        if sec in (code, bss_section):
            continue
        s, ln = ranges[sec]
        sec_names = {o: sorted(v) for o, v in labels.get(sec, {}).items()}
        if 0 not in sec_names:
            sec_names[0] = [start_label(sec, s)]
        body.append(f"          .SECTION    {sec}, DATA, ALIGN=4")
        lines, us = emit_data(img, syms, unit, sec, s, ln, sec_names, relocs.get(sec))
        body += lines
        used |= us
        defined |= {n for v in sec_names.values() for n in v}
    if bss is not None:
        body.append(f"          .SECTION    {bss_section}, DATA, ALIGN=4")
        offs = sorted(labels.get("B", {}))
        if not offs or offs[0]:
            sys.exit(f"{unit}: B without a symbol at its start")
        offs.append(bss)
        for o, nx in zip(offs, offs[1:]):
            for n in sorted(labels["B"][o]):
                body.append(f"{n}:")
                defined.add(n)
            body.append(f"          .RES.B      {nx - o}")
    head = [header]
    for n in sorted(used - defined):
        head.append(f"          .IMPORT     {n}")
    public = sorted(n for n in names if n in exported)
    private = sorted(n for n in names if n not in exported and n in defined)
    head += [f"          .EXPORT     {n}" for n in public]
    if private:
        head.append("          .AIFDEF UNIT_TESTING")
        head += [f"          .EXPORT     {n}" for n in private]
        head.append("          .AENDI")
    path.write_text("\n".join(head + body + ["          .END", ""]))


# ---------------------------------------------------------------- verification

def verify(src, syms, img, ranges, sdk="1.55J"):
    """Assemble src and compare each section with img, relocations resolved."""
    os.chdir(ROOT)
    tools = build.Toolchain(build.PLATFORMS[platform.system()](), False, False, sdk)
    obj = build.BUILD / "tmp" / "export_asm.obj"
    tools.asmsh(Path(os.path.relpath(src, ROOT)), obj)
    d = inspect(obj)
    base = {s["index"]: ranges[s["name"]][0] if s["name"] in ranges else None
            for s in d["sections"]}
    bad = []
    for s in d["sections"]:
        if s["name"] not in ranges or not s["objectDataHex"]:
            continue
        data = bytearray(bytes.fromhex(s["objectDataHex"]))
        for r in s["externalRelocations"]:
            v = syms.addr[r["name"]] + (r["addend"] or 0) + u32(data, r["address"])
            data[r["address"]:r["address"] + 4] = v.to_bytes(4, "little")
        for r in s["internalRelocations"]:
            v = base[r["sectionIndex"]] + (r["addend"] or 0) + u32(data, r["address"])
            data[r["address"]:r["address"] + 4] = v.to_bytes(4, "little")
        want = img.slice(ranges[s["name"]][0], ranges[s["name"]][0] + ranges[s["name"]][1])
        if bytes(data) != want:
            first = next((i for i in range(min(len(data), len(want))) if data[i] != want[i]),
                         min(len(data), len(want)))
            bad.append(f"{s['name']} differs at +{first:#x} (len {len(data):#x}/{len(want):#x})")
    obj.unlink()
    return bad
