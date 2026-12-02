#!/usr/bin/env python3
"""Diff two SH4 objects' data sections via `sh4objtest inspect --format=json -x`.

Goal is functional equivalence, so code sections (P, PSG, ...; incl. literal pools)
may differ; every other section (C/D/B, the SDK's CSG/DSG/BSG/BSG32/..., whatever
the object holds) should match when the objects are meant to be equivalent. A
section is code or data by the object's own section attributes, not by its name.
Each data section's layout is checked too: its size, and the offset of every
symbol exported by both objects (one exported by only one side is a difference)
-- a bss section has no bytes, so for it that is the whole check.
Two things are normalised so faithful pointers don't look like diffs:
  * relocated 4-byte slots are masked out before the byte compare (the assembler
    stores addends in the reloc entry, the compiler stores them in-place);
  * relocations are compared as an ordered list of (TARGET, address). TARGET is the
    external symbol name, or internal section name; address is the addend for
    internal relocs (offset into the target section) or the addend for external
    ones. Address is NOT checked for relocations that target a code section: its
    layout isn't required to match, so an offset into it isn't meaningful to compare.
A data section with nothing to compare (empty on both sides) is an error, not a match.

Best for objects that should be identical: before/after a rename, or isolated
data-only objects. A not-yet-matched unit whose compiler lays constants out in a
different order will (correctly) report a difference.

Usage: scripts/dcdiff.py <a.obj> <b.obj>
Env:   SH4OBJTEST=path/to/sh4objtest   (default: sh4objtest)
"""
import json, os, subprocess, sys

SH4OBJTEST = os.environ.get("SH4OBJTEST", "sh4objtest")


def inspect(obj):
    txt = subprocess.run([SH4OBJTEST, "inspect", obj, "--format=json", "-x"],
                         capture_output=True, text=True, check=True).stdout
    return json.loads(txt[txt.index("{"):])   # skip any WARN line ahead of the JSON


def sections(doc):
    """{section name: section summary} for one object's inspect JSON."""
    secs = doc["sections"]
    names = [s["name"] for s in secs]
    if len(set(names)) != len(names):
        sys.exit(f"dcdiff: duplicate section names {names}")
    idx = {s["index"]: s for s in secs}
    out = {}
    for s in secs:
        buf = bytearray(bytes.fromhex(s.get("objectDataHex", "")))
        def addend(r):
            # the compiler stores the addend in-place in the section bytes
            a = r["address"]
            return r["addend"] if r["addend"] is not None \
                else int.from_bytes(buf[a:a + 4], "little")
        rel = [(r["address"], r["name"], addend(r)) for r in s["externalRelocations"]]
        for r in s["internalRelocations"]:
            target = idx[r["sectionIndex"]]
            rel.append((r["address"], "->" + target["name"],
                        None if target["contents"] == "code" else addend(r)))
        for addr, _, _ in rel:
            buf[addr:addr + 4] = b"\0\0\0\0"                # mask reloc slots
        rel.sort()
        out[s["name"]] = {
            "code": s["contents"] == "code",
            "size": s["length"],
            "bytes": bytes(buf),
            "targets": [t for _, t, _ in rel],
            "addends": [a for _, _, a in rel],
            "exports": {e["name"]: e["offset"] for e in s.get("exports", [])},
        }
    return out


def first_diff(xs, ys, what):
    n = min(len(xs), len(ys))
    i = next((k for k in range(n) if xs[k] != ys[k]), n)
    first = f"{xs[i] if i < len(xs) else None} vs {ys[i] if i < len(ys) else None}"
    count = sum(x != y for x, y in zip(xs, ys)) + abs(len(xs) - len(ys))
    return f"{count} {what} differ; first at #{i}: {first}"


def compare(sa, sb, name_a, name_b):
    """Messages describing how two same-named sections differ ([] if they match)."""
    msgs = []
    if sa["code"] != sb["code"]:
        msgs.append("code in one object, data in the other")
    if sa["bytes"] != sb["bytes"]:
        ba, bb = sa["bytes"], sb["bytes"]
        n = min(len(ba), len(bb))
        off = next((i for i in range(n) if ba[i] != bb[i]), n)
        msgs.append(f"data differs at 0x{off:x} (len {len(ba)} vs {len(bb)})")
    if sa["targets"] != sb["targets"]:
        msgs.append(first_diff(sa["targets"], sb["targets"], "reloc target(s)"))
    if sa["addends"] != sb["addends"]:
        msgs.append(first_diff(sa["addends"], sb["addends"], "reloc address(es)"))
    if sa["code"] and sb["code"]:
        return msgs
    if sa["size"] != sb["size"]:
        msgs.append(f"size differs (0x{sa['size']:x} vs 0x{sb['size']:x})")
    ea, eb = sa["exports"], sb["exports"]
    moved = [n for n in sorted(ea.keys() & eb.keys(), key=ea.get) if ea[n] != eb[n]]
    if moved:
        n = moved[0]
        msgs.append(f"{len(moved)} symbol offset(s) differ; first {n}: 0x{ea[n]:x} vs 0x{eb[n]:x}")
    for mine, theirs, side in ((ea, eb, name_a), (eb, ea, name_b)):
        only = sorted(mine.keys() - theirs.keys(), key=mine.get)
        if only:
            msgs.append(f"{len(only)} symbol(s) exported only by {side}: "
                        + ", ".join(only[:5]) + (", ..." if len(only) > 5 else ""))
    return msgs


def diff(a, b, name_a, name_b):
    """Print the per-section report; return the number of differing data sections."""
    diffs = 0
    for name in sorted(set(a) | set(b)):
        if name not in a or name not in b:
            only = a.get(name) or b.get(name)
            print(f"[{name}] only in {name_a if name in a else name_b}")
            diffs += not only["code"]
            continue
        sa, sb = a[name], b[name]
        code = sa["code"] and sb["code"]
        msgs = compare(sa, sb, name_a, name_b)
        if msgs:
            print(f"[{name}] " + "; ".join(msgs)
                  + ("  (code, differences expected)" if code else ""))
            diffs += not code
        elif code:
            print(f"[{name}] code match ({sa['size']} bytes, {len(sa['targets'])} relocs)")
        elif sa["size"] == 0 and not sa["exports"]:
            print(f"[{name}] ERROR: empty data section, nothing compared")
            diffs += 1
        else:
            print(f"[{name}] match ({sa['size']} bytes, {len(sa['targets'])} relocs, "
                  f"{len(sa['exports'])} symbols)")
    return diffs


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    a, b = sections(inspect(sys.argv[1])), sections(inspect(sys.argv[2]))
    diffs = diff(a, b, sys.argv[1], sys.argv[2])
    no_data = all(s["code"] for s in list(a.values()) + list(b.values()))
    print(f"\n{diffs} section(s) differ" if diffs
          else "\nMATCH (no data sections)" if no_data else "\nMATCH")
    sys.exit(1 if diffs else 0)


if __name__ == "__main__":
    main()
