#!/usr/bin/env python3
"""Dump the CPU-traffic layout of one course's *_MAC_CPU*.DAT blob.

The file is the course's `macCpu1_0x24` blob. Everything below is derived from the decompiled
026710_traffic.c -- the cited functions are the ground truth:

Relocation (TrafficRelocatePlacementTable_8c026da4)
  The blob is position-independent: it starts with an array of offsets from
  the blob's own base, terminated by 0. Each entry points at a run of
  TrafficPlacement records; within a run, each record's script is an offset
  too, and the run ends at the first record whose script is 0. The loader
  rewrites both levels in place to pointers; this script keeps them as file
  offsets.

  The outer array is the course's traffic *preset* table: each entry is one
  complete alternative traffic set for the whole course, not a segment of one.
  updateTask_8c0275d4 picks `var_trafficPresetTable_8c227e18[presetId]` using
  bits 8-15 of var_busState_8c1bb9d0.scenePresetIds_0x3bc, and re-seeds its
  record cursor whenever the id changes. That word holds three preset ids
  swapped together -- traffic in bits 8-15, pedestrians in 16-23
  (var_pedGroupLists_8c228240), and a set-piece trigger in 24-31 (the FUMI
  railway crossing).

Record (TrafficPlacement; updateTask_8c0275d4, spawnEntry_8c0272b8)
  0xc bytes: { Uint16 typeCode, Uint16 threshold, Uint16 *script, float
  progress }. The task walks one record at a time: once `threshold` frames
  have passed since the previous one, it calls spawnEntry_8c0272b8(typeCode,
  script, progress).

  typeCode (TRAFFIC_TYPE_*): 0x8000 NO_LOOP (despawn at script end, never
  restart), 0x4000 ELEVATED (ground probes match polygon height); the low 12
  bits index var_routeModelSlots_8c1bbddc (always even -- slot n is the large
  LOD, n+1 the small one), and halved they give the 0..15 variant index used
  for init_variantDims_8c0460c8, init_variantAccel_8c0461c8 and
  init_variantBodyType_8c04622c. Variants 14/15 (police, ambulance, i.e. low
  byte 0x1c/0x1e) only run on the days in init_dayMasks_8c046208.

Script (TrafficRunEntryScript_8c027012; TRAFFIC_OP_* in 026710_traffic.h)
  A stream of 16-bit words: SPAWN, then per path block a DRIVE and the cues
  armed for that block, then END; or PARK, END. Each instruction is the
  opcode then its operands, its word length in init_scriptOpWords_8c0460bc:

      0  SPAWN           1 word   on block 0, at the record's progress
      1  DRIVE           3 words  block, speed (cruise speed * 65536)
      2  TURN_LEFT       3 words  blink from startSignalId until endSignalId
      3  TURN_RIGHT      3 words  startSignalId, endSignalId
      4  NOP             3 words  skipped; no script has one
      5  SIGNAL_WAIT     2 words  stop at the block's end until signalId
                                  shows frame 1 and the junction is clear
      6  CROSSING_WAIT   3 words  stop while crossingId has pedestrians;
                                  mark it occupied until exitSignalId
      7  MERGE_WAIT      2 words  stop while anyone else is on signalId
      8  LANE_CHANGE     4 words  from signalId, blink (dir 0 left) and
                                  move onto block
      9  END             1 word
      10 PARK            4 words  parked at (xTenths, zTenths) / 10,
                                  heading in BAMS

  `block` operands index CurrentCourse.lineCpu_0x1c, a different blob
  holding the path blocks. Signal ids are attr ids of the junction regions.

Usage:
  scripts/dump_traffic_layout.py <course_MAC_CPU1.DAT> [-o out.txt]
"""
import argparse
import collections
import struct
import sys

RECORD_SIZE = 0xC

# init_scriptOpWords_8c0460bc: word length of each opcode.
OPCODE_LENGTHS = [1, 3, 3, 3, 3, 2, 3, 2, 4, 1, 4, 0]

OPCODE_NAMES = {
    0: "SPAWN",
    1: "DRIVE",
    2: "TURN_LEFT",
    3: "TURN_RIGHT",
    4: "NOP",
    5: "SIGNAL_WAIT",
    6: "CROSSING_WAIT",
    7: "MERGE_WAIT",
    8: "LANE_CHANGE",
    9: "END",
    10: "PARK",
}

# init_variantBodyType_8c04622c: variant index (typeCode & 0xfff) >> 1 -> body
# model index into init_trafficModelFiles_8c043d64.
VARIANT_TO_BODY = [0, 0, 1, 2, 2, 2, 3, 4, 4, 5, 6, 6, 7, 8, 9, 10]

# init_trafficModelFiles_8c043d64 body names.
BODY_NAMES = [
    "2do", "4wd", "sed", "tax", "tor", "kto", "dan", "wag", "bus", "pat", "kyu",
]

# The 16 variants, named from init_8c043dc4's slot pairs (large/small LOD).
VARIANT_NAMES = [
    "2do0", "2do1", "4wd", "sed0", "sed1", "sed2", "tax", "tor0",
    "tor1", "kto", "dan0", "dan1", "wag", "bus0", "pat", "kyu",
]

# init_variantDims_8c0460c8.
VARIANT_DIMS = [
    (2.42, 1.67, 0.65, 3.0500002),
    (2.42, 1.67, 0.65, 3.0500002),
    (2.2, 1.73, 0.76, 3.04),
    (2.8, 1.8, 0.9, 3.8),
    (2.8, 1.8, 0.9, 3.8),
    (2.8, 1.8, 0.9, 3.8),
    (2.8, 1.7, 0.7, 3.9),
    (6.1, 2.03, 1.5, 8.9),
    (6.1, 2.03, 1.5, 8.9),
    (2.7, 1.8, 1.0, 4.0),
    (4.0, 2.07, 2.0, 5.3),
    (4.0, 2.07, 2.0, 5.3),
    (2.6, 1.53, 0.9, 3.5),
    (4.9, 2.33, 2.6, 8.0),
    (2.8, 1.69, 0.74, 3.96),
    (2.6, 1.68, 1.0, 3.8999999),
]


class FormatError(Exception):
    """The blob does not match the format the decompiled loader implements."""


def u16(blob, off):
    return struct.unpack_from("<H", blob, off)[0]


def s32(blob, off):
    return struct.unpack_from("<i", blob, off)[0]


def f32(blob, off):
    return struct.unpack_from("<f", blob, off)[0]


def describe_type_code(code):
    """Decode a record typeCode into its variant / model-slot meaning."""
    slot = code & 0xFFF
    variant = slot >> 1
    flags = []
    if code & 0x8000:
        flags.append("no_loop")
    if code & 0x4000:
        flags.append("elevated")
    other = code & ~(0xFFF | 0x8000 | 0x4000)
    if other:
        flags.append("unknown:0x%04x" % other)

    if variant < len(VARIANT_NAMES):
        name = VARIANT_NAMES[variant]
        body = BODY_NAMES[VARIANT_TO_BODY[variant]]
        desc = "%s (3s_%s_x)" % (name, body)
        known = True
    else:
        desc = "variant %d OUT OF RANGE" % variant
        known = False
    if slot & 1:
        desc += " [ODD SLOT]"
        known = False
    if flags:
        desc += " {%s}" % ",".join(flags)
    return desc, known, variant


class Script(object):
    def __init__(self, offset):
        self.offset = offset
        self.kind = None       # first opcode: PARK or SPAWN
        self.instructions = []   # (word_offset, opcode, [operands])
        self.terminator = None   # 9, or None (ran off the end / bad)
        self.error = None


def parse_script(blob, offset):
    """Static walk of one script, using init_scriptOpWords_8c0460bc."""
    script = Script(offset)
    if offset + 2 > len(blob):
        script.error = "script at 0x%x is past end of file" % offset
        return script
    script.kind = u16(blob, offset)

    pos = offset
    while True:
        if pos + 2 > len(blob):
            script.error = "ran off the end of the file at 0x%x" % pos
            return script
        op = u16(blob, pos)
        if op >= len(OPCODE_LENGTHS) or OPCODE_LENGTHS[op] == 0:
            script.error = "unknown opcode %d at 0x%x" % (op, pos)
            return script
        length = OPCODE_LENGTHS[op]
        if pos + length * 2 > len(blob):
            script.error = "opcode %d at 0x%x extends past end of file" % (op, pos)
            return script
        operands = [u16(blob, pos + 2 * i) for i in range(1, length)]
        script.instructions.append((pos, op, operands))
        pos += length * 2
        if op == 9:
            script.terminator = 9
            return script
        if len(script.instructions) > 100000:
            script.error = "script did not terminate within 100000 instructions"
            return script


def format_instruction(word_off, op, operands):
    name = OPCODE_NAMES.get(op, "op%d" % op)
    text = "    %06x  %-13s" % (word_off, name)
    if op == 1 and len(operands) == 2:
        text += " block=%-4d speed=%.1fkm/h" % (operands[0], operands[1] / 65536.0 * 108)
    elif op == 8 and len(operands) == 3:
        text += " signal=%-5d dir=%-5d block=%d" % tuple(operands)
    elif op == 10 and len(operands) == 3:
        text += " x=%-9.1f z=%-9.1f angle=0x%04x" % (
            operands[0] / 10.0, operands[1] / 10.0, operands[2])
    elif operands:
        text += " " + " ".join("%d" % v for v in operands)
    return text.rstrip()


def parse(blob):
    """Return (runs, problems). runs is a list of (index, offset, records)."""
    problems = []
    runs = []
    scripts = {}

    i = 0
    while True:
        if (i + 1) * 4 > len(blob):
            raise FormatError(
                "offset array at index %d runs past end of file without a 0 "
                "terminator" % i)
        value = s32(blob, i * 4)
        if value == 0:
            break
        if not 0 <= value < len(blob):
            raise FormatError(
                "offset array entry %d = 0x%x is outside the file "
                "(size 0x%x)" % (i, value, len(blob)))
        runs.append([i, value, []])
        i += 1
    array_end = (i + 1) * 4

    for run in runs:
        idx, run_off, records = run
        rec_off = run_off
        while True:
            if rec_off + RECORD_SIZE > len(blob):
                raise FormatError(
                    "run %d: record at 0x%x extends past end of file" % (idx, rec_off))
            script_rel = s32(blob, rec_off + 4)
            if script_rel == 0:
                break
            if not 0 <= script_rel < len(blob):
                raise FormatError(
                    "run %d: record at 0x%x has script offset 0x%x outside the "
                    "file (size 0x%x)" % (idx, rec_off, script_rel, len(blob)))
            if script_rel not in scripts:
                scripts[script_rel] = parse_script(blob, script_rel)
            records.append({
                "offset": rec_off,
                "typeCode": u16(blob, rec_off),
                "threshold": u16(blob, rec_off + 2),
                "script": script_rel,
                "progress": f32(blob, rec_off + 8),
            })
            rec_off += RECORD_SIZE

    return runs, scripts, array_end, problems


def dump(blob, path, out):
    runs, scripts, array_end, problems = parse(blob)

    first = s32(blob, 0)
    out.write("Traffic layout dump: %s\n" % path)
    out.write("File size: %d bytes (0x%x)\n" % (len(blob), len(blob)))
    out.write("Endianness: little-endian (first offset-array entry reads "
              "0x%x LE / 0x%x BE; the file is 0x%x bytes, so only the LE "
              "reading is in range)\n" %
              (first, struct.unpack_from(">I", blob, 0)[0], len(blob)))
    out.write("Offset array: %d entries + terminator, ends at 0x%x\n" %
              (len(runs), array_end))
    out.write("\n")

    unknown_types = collections.Counter()
    type_counter = collections.Counter()
    opcode_counter = collections.Counter()
    bad_scripts = []
    total_records = 0

    for idx, run_off, records in runs:
        out.write("=" * 72 + "\n")
        out.write("Preset %d @ 0x%06x -- %d records\n" %
                  (idx, run_off, len(records)))
        out.write("=" * 72 + "\n")
        for n, rec in enumerate(records):
            total_records += 1
            desc, known, variant = describe_type_code(rec["typeCode"])
            type_counter[rec["typeCode"]] += 1
            if not known:
                unknown_types[rec["typeCode"]] += 1
            out.write("\n[%d.%d] @0x%06x type=0x%04x threshold=%-5d "
                      "progress=%-10g script=@0x%06x\n" %
                      (idx, n, rec["offset"], rec["typeCode"], rec["threshold"],
                       rec["progress"], rec["script"]))
            out.write("      %s\n" % desc)
            script = scripts[rec["script"]]
            out.write("      script kind: %s\n" %
                      ("parked" if script.kind == 10 else "path-following"))
            for word_off, op, operands in script.instructions:
                out.write(format_instruction(word_off, op, operands) + "\n")
            if script.error:
                out.write("    *** %s\n" % script.error)
        out.write("\n")

    for off, script in scripts.items():
        for _, op, _ in script.instructions:
            opcode_counter[op] += 1
        if script.error is not None:
            bad_scripts.append((off, script.error))

    out.write("=" * 72 + "\n")
    out.write("Summary\n")
    out.write("=" * 72 + "\n")
    out.write("Traffic presets:       %d\n" % len(runs))
    out.write("Records:               %d\n" % total_records)
    out.write("Distinct scripts:      %d\n" % len(scripts))
    out.write("\nOpcode histogram (over distinct scripts):\n")
    for op in sorted(opcode_counter):
        out.write("  %2d %-13s %6d\n" %
                  (op, OPCODE_NAMES.get(op, "?"), opcode_counter[op]))

    out.write("\nType-code distribution:\n")
    for code in sorted(type_counter):
        desc, known, variant = describe_type_code(code)
        dims = ""
        if variant < len(VARIANT_DIMS):
            d = VARIANT_DIMS[variant]
            dims = "  dims=%.2f/%.2f/%.2f/%.2f" % d
        out.write("  0x%04x  %6d  %s%s\n" % (code, type_counter[code], desc, dims))

    out.write("\nSanity checks:\n")
    out.write("  offsets in range:    OK (a violation aborts the parse)\n")
    if bad_scripts:
        out.write("  script termination:  %d FAILED\n" % len(bad_scripts))
        for off, err in bad_scripts:
            out.write("    @0x%06x: %s\n" % (off, err))
    else:
        out.write("  script termination:  OK (all %d scripts end on opcode 9)\n"
                  % len(scripts))
    if unknown_types:
        out.write("  type codes known:    %d unmapped codes\n" % len(unknown_types))
        for code in sorted(unknown_types):
            out.write("    0x%04x x%d\n" % (code, unknown_types[code]))
    else:
        out.write("  type codes known:    OK (every code maps to one of the 16 "
                  "variants)\n")
    for problem in problems:
        out.write("  %s\n" % problem)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("dat", help="path to a course *_MAC_CPU*.DAT file")
    parser.add_argument("-o", "--output", help="write the dump here (default stdout)")
    args = parser.parse_args()

    with open(args.dat, "rb") as handle:
        blob = handle.read()

    out = open(args.output, "w") if args.output else sys.stdout
    try:
        dump(blob, args.dat, out)
    except FormatError as exc:
        sys.stderr.write("format error: %s\n" % exc)
        return 1
    finally:
        if args.output:
            out.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
