#!/usr/bin/env python3
"""Label each literal pool once, the way SHC does, in naomi/asm units.

A run of `LP_<addr>` entries with nothing but data between them becomes one
pool labelled at its first byte (taking in the alignment halfword that sits
between code and a leading `.DATA.L`); loads name `pool+offset` and carry the
loaded value as a comment. Idempotent; checks every label against the sizes
before it. Verify with `./build.py matching --version naomi`.

    scripts/merge_pools.py FILE...
"""
import re, sys

SIZES = {"W": 2, "L": 4}


def data(line):
    m = re.match(r"\s+\.DATA\.(W|L)\s+(\S+)\s*(;.*)?$", line)
    return m and (SIZES[m.group(1)], m.group(2))


def label(line):
    m = re.match(r"(LP_[0-9a-f]{8}):\s*$", line)
    return m and m.group(1)


def run_file(path):
    lines = open(path, encoding="ascii").read().split("\n")
    out, where = [], {}
    i = 0
    while i < len(lines):
        if not (label(lines[i]) and i + 1 < len(lines) and (label(lines[i + 1]) or data(lines[i + 1]))):
            out.append(lines[i]); i += 1; continue
        j, last = i, i
        while j < len(lines) and (label(lines[j]) or data(lines[j])):
            if label(lines[j]) and data(lines[j + 1]): last = j
            j += 1
        end = last + 2
        run = lines[i:end]
        start = int(label(run[0])[3:], 16)
        first = data(run[1])
        if (len(out) > 1 and data(out[-1]) and data(out[-1])[0] == 2 and not data(out[-2])
                and not label(out[-2]) and start % 4 == 0 and first and first[0] == 4):
            run.insert(0, out.pop()); start -= 2
        name = f"LP_{start:08x}"
        out.append(f"{name}:")
        addr = start
        for l in run:
            if label(l):
                assert int(label(l)[3:], 16) == addr, (path, label(l), hex(addr))
                continue
            n, v = data(l)
            where[f"LP_{addr:08x}"] = (name, addr - start, v)
            out.append(l); addr += n
        i = end

    def ref(line):
        if re.match(r"\S", line) or "LP_" not in line: return line
        m = re.match(r"(\s+)(MOV\.[LW]|MOVA)(\s+)LP_([0-9a-f]{8})(?:\+(\d+))?(,R\d+)(?:\s*;.*)?$", line)
        assert m, (path, line)
        at = f"LP_{int(m.group(4), 16) + int(m.group(5) or 0):08x}"
        if at not in where:
            assert f"LP_{m.group(4)}:" in out, (path, line)
            return line
        name, off, v = where[at]
        line = f"{m.group(1)}{m.group(2)}{m.group(3)}{name}{f'+{off}' if off else ''}{m.group(6)}"
        return line if m.group(2) == "MOVA" else f"{line:<42}; {v}"

    text = "\n".join(ref(l) for l in out)
    open(path, "w", encoding="ascii").write(text)


if __name__ == "__main__":
    for p in sys.argv[1:]: run_file(p)
