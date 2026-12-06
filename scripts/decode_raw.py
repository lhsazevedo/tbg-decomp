#!/usr/bin/env python3
"""Turn raw `.DATA.W`/`.DATA.L` code in a naomi/asm unit's P back into instructions.

The bootstrap emitted code no function start reaches as raw words. Each START END
range (NAOMI addresses, hex, END exclusive; the unit's P starts at the address in
its file name) is disassembled with sh-elf-objdump: words a decoded PC-relative
load or `mova` reaches become pool data (one label per pool, by merge_pools.py),
the rest code; branch targets get `LAB_<addr>` labels, inserted outside the range too where the file
has none. Pool words that point into a known section are named from
build/output_matching_naomi/tbg.map (so it needs a matching NAOMI build) and
imported. `--data START END ...` marks ranges that are all pool data.

Caveat: a pointer into the unit's own static data gets the nearest map symbol's
name (`sym+H'n`), which may be the wrong label; check the result against the
code that reads it.

With no ranges it lists the runs of numeric data words in P (pools included). Rewrites FILE in place;
verify with `./build.py matching --version naomi`.

    scripts/decode_raw.py naomi/asm/<unit>.src [START END ...] [--data START END ...]
"""
import re, sys, struct, subprocess, tempfile, os

path = sys.argv[1]
args = sys.argv[2:]
dranges = []
if "--data" in args:
    k = args.index("--data"); d = args[k + 1:]; args = args[:k]
    dranges = [(int(a, 16), int(b, 16)) for a, b in zip(d[0::2], d[1::2])]
ranges = [(int(a, 16), int(b, 16)) for a, b in zip(args[0::2], args[1::2])]
ranges += dranges
base = int("8c" + re.match(r"(\w{6})", os.path.basename(path)).group(1), 16)
lines = open(path, encoding="ascii").read().split("\n")

# symbol map
syms = {}
for l in open("build/output_matching_naomi/tbg.map", encoding="latin-1"):
    m = re.match(r"(_\w+)\s+H'([0-9A-F]{8})\s+(DAT|ENT)", l)
    if m: syms.setdefault(int(m.group(2), 16), m.group(1))
saddrs = sorted(syms)
import bisect
def symref(v):
    if v in syms: return syms[v]
    i = bisect.bisect_right(saddrs, v) - 1
    if i >= 0 and v - saddrs[i] < 0x1000 and not syms[saddrs[i]].startswith(("_FUN_", "_LAB")):
        return f"{syms[saddrs[i]]}+H'{v - saddrs[i]:X}"
    return None

# address every P line
sec = None; addr = None; info = []  # (line index, addr, kind, size, value)
for i, l in enumerate(lines):
    s = l.split(";")[0].strip()
    m = re.match(r"\.SECTION\s+(\w+)", s)
    if m:
        sec = m.group(1)
        if sec in ("P", "PSG") and addr is None: addr = base
        continue
    if sec not in ("P", "PSG") or not s: continue
    m = re.match(r"^([A-Za-z_]\w*):\s*(.*)$", s)
    if m:
        lab = m.group(1)
        mm = re.search(r"8c([0-9a-f]{6})$", lab)
        if lab.startswith(("LAB_", "LP_")) and mm:
            assert int("8c" + mm.group(1), 16) == addr, (lab, hex(addr))
        info.append((i, addr, "label", 0, lab))
        s = m.group(2)
        if not s: continue
    if s.startswith(".ALIGN"):
        n = int(s.split()[1]); pad = (-addr) % n
        info.append((i, addr, "align", pad, None)); addr += pad; continue
    if s.startswith("."):
        m = re.match(r"\.DATA\.(W|L)\s+(\S+)", s)
        if m:
            n = 2 if m.group(1) == "W" else 4
            info.append((i, addr, "data", n, m.group(2))); addr += n
        continue
    info.append((i, addr, "insn", 2, s)); addr += 2

if not ranges:
    run = None
    for i, a, k, n, v in info + [(None, None, "end", 0, None)]:
        if k == "data" and v.startswith("H'"):
            if run is None: run = [a, a + n, i]
            elif run[1] == a: run[1] = a + n
            else: print(f"{run[0]:x} {run[1]:x}  ({run[1]-run[0]} bytes, line {run[2]+1})"); run = [a, a + n, i]
        elif k in ("insn", "end") or (k == "data"):
            if run: print(f"{run[0]:x} {run[1]:x}  ({run[1]-run[0]} bytes, line {run[2]+1})"); run = None
    sys.exit()
labels = {}
for i, a, k, n, v in info:
    if k == "label": labels.setdefault(a, v)
# words the file's loads already reach (`LP_<addr>+<offset>`, one label per pool)
loaded = {}
for i, a, k, n, v in info:
    m = k == "insn" and re.match(r"(MOV\.[LW]|MOVA)\s+LP_([0-9a-f]{8})(?:\+(\d+))?,", v)
    if m: loaded[int(m.group(2), 16) + int(m.group(3) or 0)] = 2 if m.group(1) == "MOV.W" else 4

out_lines = {}
new_labels = {}  # addr -> name to insert
imports = set()
for lo, hi in ranges:
    raw = [(i, a, n, v) for i, a, k, n, v in info if k == "data" and lo <= a < hi]
    assert raw and raw[0][1] == lo, "range must start on a raw word"
    blob = b""; symdata = {}
    for i, a, n, v in raw:
        assert a == lo + len(blob), hex(a)
        if not v.startswith("H'"):
            symdata[a] = v; blob += bytes(n); continue
        x = int(v.replace("H'", ""), 16)
        blob += struct.pack("<H" if n == 2 else "<I", x)
    assert lo + len(blob) == hi, (hex(lo + len(blob)), hex(hi))
    f = tempfile.NamedTemporaryFile(delete=False); f.write(blob); f.close()
    dis = subprocess.run(["sh-elf-objdump", "-D", "-b", "binary", "-m", "sh4", "-EL", f"--adjust-vma={lo:#x}", f.name],
                         capture_output=True, text=True).stdout
    os.unlink(f.name)
    insn = {}
    for l in dis.split("\n"):
        m = re.match(r"\s*([0-9a-f]+):\s+([0-9a-f]{2} [0-9a-f]{2})\s+(.*)$", l)
        if m: insn[int(m.group(1), 16)] = m.group(3).strip()
    # pools
    pool = {}
    if (lo, hi) in dranges:
        insn = {}
        for i, a, n, v in raw: pool[a] = n
    # A pool word decodes as an instruction too; drop the loads it seems to make.
    known = dict(pool)
    for _ in range(10):
        new = dict(known)
        for a, t in insn.items():
            if any(p <= a < p + n for p, n in pool.items()): continue
            m = re.match(r"(mov\.l|mov\.w|mova)\s+0x([0-9a-f]+),", t)
            if m:
                new[int(m.group(2), 16)] = 2 if m.group(1) == "mov.w" else 4
        if new == pool: break
        pool = new
    for i, a, n, v in raw:
        if a in symdata or a in loaded or any(b == a and k == "label" and vv.startswith("LP_") for j, b, k, nn, vv in info):
            pool.setdefault(a, loaded.get(a, n))
    def word(a, n):
        o = a - lo
        return int.from_bytes(blob[o:o + n], "little")
    res = []
    a = lo
    while a < hi:
        if a in pool:
            n = pool[a]
            if not (lo <= a and a + n <= hi): sys.exit(f"pool {a:#x} outside range")
            if f"LP_{a:08x}" not in labels.values() and labels.get(a) is None: res.append((a, f"LP_{a:08x}:", None))
            x = word(a, n)
            if a in symdata:
                res.append((a, f".DATA.L     {symdata[a]}", None))
            elif n == 4 and (x >> 24) == 0x8C and symref(x):
                r = symref(x); res.append((a, f".DATA.L     {r}", None)); imports.add(r.split("+")[0])
            else:
                res.append((a, f".DATA.{'W' if n == 2 else 'L'}     H'{x:0{2*n}X}", None))
            a += n; continue
        t = insn.get(a)
        if t is None:
            res.append((a, f".DATA.W     H'{word(a, 2):04X}", None)); a += 2; continue
        mn, _, ops = t.partition("\t") if "\t" in t else t.partition(" ")
        mn = mn.strip(); ops = ops.strip().split("!")[0].strip()
        isload = bool(re.match(r"(mov\.[lw]|mova)$", mn))
        def fix_target(o):
            def sub(m):
                ta = int(m.group(1), 16)
                if ta in pool and lo <= ta < hi: return labels.get(ta) or f"LP_{ta:08x}"
                lab = labels.get(ta) or new_labels.get(ta)
                if not lab:
                    lab = f"{'LP' if isload else 'LAB'}_{ta:08x}"
                    if not any(dlo <= ta < dhi for dlo, dhi in dranges): new_labels[ta] = lab
                return lab
            return re.sub(r"0x([0-9a-f]+)", sub, o)
        if mn in ("bt", "bf", "bt.s", "bf.s", "bra", "bsr") or re.match(r"(mov\.[lw]|mova)$", mn) and "0x" in ops:
            ops = fix_target(ops)
        mnu = mn.upper().replace("BT.S", "BT/S").replace("BF.S", "BF/S")
        if mnu == "FMOV.S": mnu = "FMOV"
        if mnu.startswith(".WORD"):
            res.append((a, f".DATA.W     H'{word(a, 2):04X}", None)); a += 2; continue
        def ureg(o):
            return re.sub(r"\b(r\d+|fr\d+|dr\d+|xd\d+|fpul|fpscr|pr|gbr|vbr|sr|macl|mach|pc)\b", lambda m: m.group(1).upper(), o)
        ops = ureg(ops)
        res.append((a, f"{mnu:11s} {ops}".rstrip(), None))
        a += 2
    out_lines[(lo, hi)] = res
    print(f"{lo:#x}-{hi:#x}: {sum(1 for r in res if not r[1].startswith(('LP_','.DATA')))} insns, pools {len(pool)}")

# label insertion targets outside ranges
need_outside = {a: l for a, l in new_labels.items() if not any(lo <= a < hi for lo, hi in ranges)}
first_line_at = {}
for i, a, k, n, v in info:
    if k in ("insn", "data", "label"): first_line_at.setdefault(a, i)

new = []
range_first = {}
for (lo, hi), res in out_lines.items():
    idx = [i for i, a, k, n, v in info if k in ("data", "label") and lo <= a < hi and i >= min(j for j, b, kk, nn, vv in info if kk == "data" and b == lo)]
    range_first[idx[0]] = (lo, hi, set(idx))
skip = set()
for lo, hi, s in range_first.values(): skip |= s
for i, l in enumerate(lines):
    for a, lab in need_outside.items():
        if first_line_at.get(a) == i:
            new.append(f"{lab}:")
    if i in range_first:
        lo, hi, _ = range_first[i]
        exist = {}
        for j, b, kk, nn, vv in info:
            if kk == "label" and j in range_first[i][2]: exist.setdefault(b, []).append(vv)
        done = set()
        for a, t, _ in out_lines[(lo, hi)]:
            if a not in done:
                for lab in exist.get(a, []): new.append(f"{lab}:")
                done.add(a)
            if a in new_labels and new_labels[a] and not t.startswith("LP_"):
                new.append(f"{new_labels[a]}:"); new_labels[a] = None
            new.append(t if t.endswith(":") else "          " + t)
    if i in skip: continue
    new.append(l)
missing = [a for a in need_outside if a not in first_line_at]
if missing: sys.exit("no line at " + ",".join(hex(a) for a in missing))
# imports
defined = set(re.findall(r"^(_\w+):", "\n".join(new), re.M))
have = set(re.findall(r"^\s+\.IMPORT\s+(\S+)", "\n".join(new), re.M))
add = sorted(imports - defined - have)
if add:
    imps = [i for i, l in enumerate(new) if re.match(r"\s+\.IMPORT", l)]
    k = imps[-1] + 1 if imps else next(i for i, l in enumerate(new) if re.match(r"\s+\.(EXPORT|SECTION)", l))
    for s in reversed(add): new.insert(k, f"          .IMPORT     {s}")
print("new imports:", add, "outside labels:", {hex(a): l for a, l in need_outside.items()})
open(path, "w", encoding="ascii").write("\n".join(new))
subprocess.run([sys.executable, os.path.join(os.path.dirname(__file__), "merge_pools.py"), path], check=True)
