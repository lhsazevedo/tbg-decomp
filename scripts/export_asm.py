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
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asm_emitter import (ROOT, Code, Image, branch_target, build, covered, disassemble,  # noqa: E402
                         inspect, is_ptr, kind, start_label, u16, u32, verify, write_unit)

BASE = 0x8C010000
OUT = ROOT / "build" / "output_matching"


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


def snap(target, funcs, refs, end):
    """Code nothing reaches right before a function is its head (the
    alignment pointed into its body): move an unreferenced start back.
    Pools are shared, so a pool slot of any function counts as reached."""
    seen = covered(Code(Image(target, BASE), [f[1] for f in funcs], end))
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


def labels(u):
    """section -> {offset: [name]} of u's C, D and B symbols."""
    out = {}
    for sym, (sec, off) in u.syms.items():
        if sec != "P":
            out.setdefault(sec, {}).setdefault(off, []).append(sym)
    return out


def relocs(u, ranges):
    """The original's pointer offsets in each C/D section of the same length."""
    out = {}
    for sec in ("C", "D"):
        orig = u.secs[sec] if sec in ranges else None
        if orig and orig["length"] == ranges[sec][1]:
            out[sec] = {r["address"] for r in orig["externalRelocations"] + orig["internalRelocations"]}
    return out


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
    if hashlib.sha1(target).hexdigest() != build.VERSIONS[a.version].sha1:
        sys.exit(f"{a.binary} is not {a.version}")
    orig = (OUT / "tbg.bin").read_bytes()
    if hashlib.sha1(orig).hexdigest() != build.VERSIONS["orig"].sha1:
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
    img = Image(target, BASE)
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
        write_unit(path, f"; {unit}, {a.version}: generated by scripts/export_asm.py, do not edit",
                   img, lay, unit, ranges, ufuncs, labels(u), u.exported,
                   u.secs["B"]["length"] if "B" in u.secs else None, relocs(u, ranges))
        bad = verify(path, lay, img, ranges)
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
