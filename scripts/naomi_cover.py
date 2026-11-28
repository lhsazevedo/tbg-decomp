#!/usr/bin/env python3
"""Align a DC unit's functions with a NAOMI unit's, across the whole unit.

Both files' P sections are split into functions (a `_name:` label, or an SHC
listing's `; function:` comment) and normalised: a pool load becomes `=value`,
symbol values `=SYM`, branch targets `L`. One SequenceMatcher runs over every
instruction of the unit, so a function still pairs with its NAOMI copy where
NAOMI inserted or reordered functions (a per-position diff loses the pairing
from the first insertion on).

For each REF function it prints how many of its instructions align and with
which NAOMI functions; then, per NAOMI function, how many of its instructions
align with anything. A NAOMI function near 0 is new; a REF function near 0 is
gone or replaced. Raw `.DATA` code does not align: decode it first
(`scripts/decode_raw.py`).

    scripts/naomi_cover.py <Rev A listing>.obj.src naomi/asm/<unit>.src
"""
import re, sys, difflib


def parse(path):
    """[(function name, [normalised insn])] for the P section of a listing or .src."""
    lines = open(path, encoding="latin-1").read().splitlines()
    pools = {}
    cur = None; off = 0; sec = None
    funcs = []; fn = None
    for raw in lines:
        line = raw.split(";")[0].rstrip() if not raw.strip().startswith(";") else ""
        comment = raw.split(";", 1)[1].strip() if ";" in raw else ""
        m = re.match(r"\s*\.SECTION\s+(\w+)", line)
        if m: sec = m.group(1); continue
        if sec != "P": continue
        mf = re.search(r"; function: (\w+)", raw)
        if mf and not (fn and fn[0] == "_" + mf.group(1) and not fn[1]):
            fn = ["_" + mf.group(1), []]; funcs.append(fn)
        m = re.match(r"^([A-Za-z_][\w]*):", line)
        if m:
            lab = m.group(1); cur = lab; off = 0
            if lab.startswith("_") and not mf:
                fn = [lab, []]; funcs.append(fn)
            rest = line[len(m.group(0)):].strip()
            if not rest: continue
            line = "  " + rest
        s = line.strip()
        if not s: continue
        m = re.match(r"\.(DATA|RES)\.(\w)\s+(.*)", s)
        if m:
            kind, sz, val = m.groups()
            n = {"B": 1, "W": 2, "L": 4}[sz]
            if kind == "RES": off += n * int(val); continue
            pools.setdefault(cur, {})[off] = val
            off += n
            continue
        if s.startswith("."): continue
        if fn is not None:
            fn[1].append((s, comment))
    out = []
    for name, ins in funcs:
        norm = []
        for s, c in ins:
            parts = s.split(None, 1)
            op = parts[0].upper().replace("FMOV.S", "FMOV"); args = parts[1] if len(parts) > 1 else ""
            def poolsub(mm):
                lab, o = mm.group(1), int(mm.group(2) or 0)
                if lab in pools and o in pools[lab]:
                    return "=" + pools[lab][o]
                return "=?" + (c or lab)
            if op.startswith("MOV") and ("@" not in args.split(",")[0]) and re.match(r"(L\w+|LP_\w+)", args):
                args = re.sub(r"\b(L[\w]+)(?:\+(\d+))?", poolsub, args, count=1)
            elif op == "MOVA":
                args = re.sub(r"\b(L[\w]+)(?:\+(\d+))?", "L", args)
            elif op in ("BRA", "BSR", "BT", "BF", "BT/S", "BF/S"):
                args = re.sub(r"\b(L[\w]+|LAB_\w+)", "L", args)
            args = args.replace(" ", "").upper()
            l = f"{op:8s} {args}"
            l = re.sub(r"=(H'[0-9A-F]+\+)?_?[A-Z_][\w]*(\+H'[0-9A-F]+)?", "=SYM", l)
            l = re.sub(r"=L\d+(-L\d+)?", "=SYM", l)
            l = re.sub(r"(BSR|BRA)(\s+)_\w+", r"\1\2L", l)
            norm.append(l)
        out.append((name, norm))
    return out


def flatten(funcs):
    insns, owner = [], []
    for k, (_, body) in enumerate(funcs):
        insns += body; owner += [k] * len(body)
    return insns, owner


A, B = parse(sys.argv[1]), parse(sys.argv[2])
a, ai = flatten(A)
b, bi = flatten(B)
blocks = [op for op in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if op[0] == "equal"]
aeq = [0] * len(A); beq = [0] * len(B); where = [{} for _ in A]
for _, i1, i2, j1, _ in blocks:
    for d in range(i2 - i1):
        ka, kb = ai[i1 + d], bi[j1 + d]
        aeq[ka] += 1; beq[kb] += 1
        where[ka][B[kb][0]] = where[ka].get(B[kb][0], 0) + 1
for k, (n, body) in enumerate(A):
    print(f"{n:40s} {aeq[k]:4d}/{len(body):4d}  {where[k]}")
print("-- naomi")
for k, (n, body) in enumerate(B):
    print(f"{n:40s} {beq[k]:4d}/{len(body):4d}")
