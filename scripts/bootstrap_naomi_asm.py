#!/usr/bin/env python3
"""One-time bootstrap of naomi/asm/ and build/lnk_naomi.sub: every part of
the NAOMI main program that is not built from the shared sources or linked
from the Katana R10.1 libraries, disassembled from the ROM. Kept for the
record; from here on naomi/asm/ is edited by hand, not regenerated.

  scripts/bootstrap_naomi_asm.py NAOMI_BIN --scan SCAN --dcmatch DCMATCH --names NAMES [UNIT ...]

NAOMI_BIN is epr-23468a.ic22 0x0..0xF9B00; SCAN is `dcmatch scan` of it
against the R10.1 libraries (JSON); NAMES lists the game functions found
identical to Rev A at their NAOMI address (`F address name`). Needs a
fresh `./build.py matching --version reva` (the shared units are read from
its objects) and $DC_SDK_R10_1.

Placement: the shared game units sit at their P address (UNITS below); their
other sections, and the address of every symbol they import, come from their
relocations. An R10.1 library object is taken where the scan found it if its
relocations agree with every address known so far; of identical objects, the
one whose exports the code calls. Each section is then walked in link order:
what lies between the placed objects belongs to the NAOMI units in between
(game units split it where each one's code points), or, among the library
objects, becomes a unit of its own.

Names: our names where a shared unit or library object defines or imports
one, Ghidra-style generated ones (FUN_/const_/init_/var_ + NAOMI address)
for the rest. Each unit is assembled and compared with the ROM.
"""
import argparse
import bisect
import collections
import hashlib
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asm_emitter import (ROOT, Code, Image, branch_target, build, covered,  # noqa: E402
                         inspect, is_ptr, kind, u32, verify, write_unit)
from export_asm import Unit  # noqa: E402

BASE = 0x8C020000
REVA = ROOT / "build" / "output_matching_reva"
OUT = ROOT / "naomi" / "asm"
TEMPLATE = ROOT / "build" / "lnk_naomi.sub"

# Link order of the game objects: (unit, P start or None, shared). A shared
# unit is built from src/ or asm/decompiled/; the others are NAOMI units,
# named <NAOMI address>_<the DC unit they replace>. Each NAOMI unit's P runs
# to the next start.
UNITS = [
    ("core/010080_main", 0x8C02117C, True),
    ("0211b8_sound", 0x8C0211B8, False),
    ("core/010e90_vibration", 0x8C021F0C, True),
    ("core/010fe8_heap", 0x8C022064, True),
    ("02219c_asset_queues", 0x8C02219C, False),
    ("023468_input", 0x8C023468, False),
    ("023be8_game", 0x8C023BE8, False),
    ("024eec_route", 0x8C024EEC, False),
    ("025bb4", 0x8C025BB4, False),
    ("026ef8_sbinit", 0x8C026EF8, False),
    ("026fe4_globals", None, False),
    ("core/014a9c_tasks", 0x8C026FE4, True),
    ("core/014b8c_backup", 0x8C0270D4, True),
    ("02749c_sprite", 0x8C02749C, False),
    ("0275ac", 0x8C0275AC, False),
    ("core/015034_text", 0x8C0276D8, True),
    ("027ff0_attract", 0x8C027FF0, False),
    ("028ce4_title", 0x8C028CE4, False),
    ("02c87c_resgrp_free", 0x8C02C87C, False),
    ("02c8b4_replay_menu", 0x8C02C8B4, False),
    ("ui/01b19c_system_menu", 0x8C02D3D0, True),
    ("ui/01bb48_vm_game", 0x8C02DD88, True),
    ("02ebc0_profile_file", 0x8C02EBC0, False),
    ("02f4c8_album", 0x8C02F4C8, False),
    ("ui/016c58_prompt", 0x8C02FA28, True),
    ("02fafc_course_menu", 0x8C02FAFC, False),
    ("031410_file_select", 0x8C031410, False),
    ("031db0_vm_select", 0x8C031DB0, False),
    ("ui/019e98_main_menu", 0x8C032768, True),
    ("ui/01a148_option", 0x8C032A18, True),
    ("033a6c_results", 0x8C033A6C, False),
    ("0345c4_practice_menu", 0x8C0345C4, False),
    ("0356fc_ending", 0x8C0356FC, False),
    ("035dac_hud", 0x8C035DAC, False),
    ("036dc0_drive_cue", 0x8C036DC0, False),
    ("020594_vehicle_model", 0x8C03712C, True),
    ("0206f0_intersect", 0x8C037288, True),
    ("0207d4_vec_xz", 0x8C03736C, True),
    ("02081c_geom", 0x8C0373B4, True),
    ("020914_ground_query", 0x8C0374AC, True),
    ("020b6c_ground_probe", 0x8C037704, True),
    ("02171c_tile_stream", 0x8C0382B4, True),
    ("021b9c_tile_draw", 0x8C038734, True),
    ("038f34_render_queue", 0x8C038F34, False),
    ("039030_render", 0x8C039030, False),
    ("0397b8_bus", 0x8C0397B8, False),
    ("039f4c_bus_init", 0x8C039F4C, False),
    ("023938_bus_drive", 0x8C03A5B0, True),
    ("02412c_bus_line", 0x8C03ADA4, True),
    ("03aef8_bus_input", 0x8C03AEF8, False),
    ("03c0a4_bus_camera", 0x8C03C0A4, False),
    ("03cdd4_cinematic", 0x8C03CDD4, False),
    ("025b98_traffic_drive", 0x8C03D0FC, True),
    ("03dc74_traffic", 0x8C03DC74, False),
    ("02786c_bus_draw", 0x8C03EE18, True),
    ("0281ac_signal_draw", 0x8C03F798, True),
    ("028258_signal", 0x8C03F844, True),
    ("0289ac_pedestrians", 0x8C03FF98, True),
    ("029868_route_arrows", 0x8C040E54, True),
    ("0410b8_scene_objects", 0x8C0410B8, False),
    ("041ff4_message_box", 0x8C041FF4, False),
    ("02af78_event", 0x8C042648, True),
    ("0429c0_drive_msg", 0x8C0429C0, False),
    ("044174_stop", 0x8C044174, False),
    ("02d06c_stop_draw", 0x8C044A00, True),
    ("044b30_passenger", 0x8C044B30, False),
    ("02df3c_traffic_lookahead", 0x8C04589C, True),
    ("02e2dc_bus_collision", 0x8C045C3C, True),
    ("02e400_collision", 0x8C045D60, True),
    ("02e51c_attr_query", 0x8C045E7C, True),
    ("02f0c8_traffic_path_scan", 0x8C046A28, True),
    ("02f320_replay_codec", 0x8C046C80, True),
    ("04ce10_line_nodes", None, True),
    ("235ca0_nj_buffers", None, True),
    ("0474b0", 0x8C0474B0, False),
    ("0475c4", 0x8C0475C4, False),
    ("049b60", 0x8C049B60, False),
    ("049d8c", 0x8C049D8C, False),
]

# Before the game: the cart header and the startup code (section IP: CODE,
# though the header holds no code), and R10.1's strt1 (the DSGLH entry,
# DSGLE, and the section tables in C and CSG).
FRONT = [
    ("020000_header", {"IP": (0x8C020000, 0x1000)}, False),
    ("021000_startup", {"IP": (0x8C021000, 0xDC)}, True),
]
STRT1 = {"DSGLH": 0x8C0210DC, "DSGLE": 0x8C02115C, "C": 0x8C04EC20, "CSG": 0x8C10B4C8}

# Each section's extent, from strt1's section table and the startup's.
REGIONS = {
    "DSGLH": (0x8C0210DC, 0x8C02115C),
    "DSGLE": (0x8C02115C, 0x8C02117C),
    "P": (0x8C02117C, 0x8C04EC20),
    "C": (0x8C04EC20, 0x8C058400),
    "D": (0x8C058400, 0x8C0705C0),
    "PSG": (0x8C0705C0, 0x8C10B4C8),
    "CSG": (0x8C10B4C8, 0x8C112CC0),
    "DSG": (0x8C112CC0, 0x8C119980),
    "DSG32": (0x8C119980, 0x8C119A00),
    "B": (0x8C119A00, 0x8C26211C),
    "B32": (0x8C262120, 0x8C325520),
    "BSG": (0x8C325520, 0x8C37E078),
    "BSG32": (0x8C37E080, 0x8C380240),
}
CODE = {"P", "PSG"}
GAME = {"P", "C", "D", "B", "B32"}  # the sections game units share out
BSS = {"B", "B32", "BSG", "BSG32"}
PREFIX = {"P": "FUN", "PSG": "FUN", "IP": "const", "C": "const", "CSG": "const",
          "DSGLH": "const", "DSGLE": "const", "D": "init", "DSG": "init", "DSG32": "init",
          "B": "var", "B32": "var", "BSG": "var", "BSG32": "var"}

# The libraries the scan found, and which to link an object from when
# several hold the same one (bytes and names agree, so the choice is free).
LIBS = ["cri_adxs", "sg_mw", "sofdecfx", "sofdec", "sg_mwa64", "sg_mwk2", "sg_mwk2a",
        "sg_sd", "shinobi", "ninja", "kamui2", "kmutil", "sh4nlfzn"]


def gen(prefix, a):
    return f"_{prefix}_{a:08x}".replace("_8C", "_8c")


def sym(name):
    return name if name.startswith("_") else "_" + name


# ---------------------------------------------------------------- objects

class Misfit(Exception):
    """A library object whose section has no place: not the R10.1 one."""


class Obj:
    """An object linked as is: a shared game unit or an R10.1 library member.
    secs: name -> {length, align, data, exports [(name, off)], ext [(off, name,
    addend)], int [(off, section, addend)]}."""

    def __init__(self, key, secs, syms, line):
        self.key, self.secs, self.syms, self.line = key, secs, syms, line
        self.base = {}
        self.placed_here = set()  # sections walk() placed

    def harvest(self, img, known, sec):
        """The addresses its relocations in sec point at: imported names and
        its own other sections. Returns the disagreements."""
        s, b, bad = self.secs[sec], self.base[sec], []
        for off, name, add in s["ext"]:
            v = img.u32(b + off) - add - u32(s["data"], off)
            if known.setdefault(name, v) != v:
                bad.append(name)
        for off, tsec, add in s["int"]:
            v = img.u32(b + off) - add - u32(s["data"], off)
            if tsec in self.secs and self.base.setdefault(tsec, v) != v:
                bad.append(tsec)
        return bad

    def agrees(self, img, known, bases):
        """(names confirmed, names contradicted) if placed at bases."""
        ok = bad = 0
        for sec, b in bases.items():
            s = self.secs[sec]
            for n, off in s["exports"]:
                if n in known:
                    ok, bad = (ok + 1, bad) if known[n] == b + off else (ok, bad + 1)
            for off, n, add in s["ext"]:
                if n in known:
                    v = img.u32(b + off) - add - u32(s["data"], off)
                    ok, bad = (ok + 1, bad) if known[n] == v else (ok, bad + 1)
        return ok, bad

    def points(self, img, known, sec, b):
        """(1, 0) if its pointers at b all agree with the known addresses and
        some are known, (0, 1) if one disagrees, (0, 0) if none is known."""
        s, ok = self.secs[sec], 0
        for off, name, add in s["ext"]:
            if name in known:
                if img.u32(b + off) != known[name] + add + u32(s["data"], off):
                    return 0, 1
                ok = 1
        for off, tsec, add in s["int"]:
            if tsec in self.base:
                if img.u32(b + off) != self.base[tsec] + add + u32(s["data"], off):
                    return 0, 1
                ok = 1
        return ok, 0

    def same(self, img, sec, b):
        """Its bytes are at b, pointers aside."""
        s = self.secs[sec]
        if not s["data"]:
            return True
        rel = {off & ~3 for off, *_ in s["ext"] + s["int"]}
        theirs = img.slice(b, b + s["length"])
        return all(s["data"][i] == theirs[i] for i in range(min(len(s["data"]), s["length"])) if i & ~3 not in rel)


def game_obj(unit):
    u = next(x for x in build.UNITS if Path(x).name == Path(unit).name)
    path = REVA / (build.DECOMPILED_ASM_DIR / f"{Path(u).name}.obj"
                   if build.matching_source(u, "reva") else build.c_source(u).with_suffix(".obj"))
    d = inspect(path)
    idx = {s["index"]: s["name"] for s in d["sections"]}
    secs = {}
    for s in d["sections"]:
        if not s["length"]:
            continue
        data = bytes.fromhex(s["objectDataHex"] or "")
        secs[s["name"]] = dict(
            length=s["length"], align=4, data=data,
            exports=[(e["name"], e["offset"]) for e in s["exports"]],
            ext=[(r["address"], r["name"], r["addend"] or 0) for r in s["externalRelocations"]],
            int=[(r["address"], idx[r["sectionIndex"]], r["addend"] or 0)
                 for r in s["internalRelocations"]])
    return Obj(unit, secs, Unit(Path(u).name, path).syms, None)


def dcmatch_members(dcmatch, path):
    """dcmatch inspect of every member: {name: secs}. A member dcmatch
    cannot read is skipped (none of them is linked)."""
    if path.suffix == ".obj":
        return parse_dcmatch(subprocess.run([dcmatch, "inspect", "-x", str(path)],
                                            capture_output=True, text=True, check=True).stdout)
    text, i = "", 0
    while True:
        r = subprocess.run([dcmatch, "inspect", "-x", str(path), "--member", str(i)],
                           capture_output=True, text=True)
        if "out of range" in r.stdout + r.stderr or (i == 0 and r.returncode and "Member" not in r.stdout):
            break
        if r.returncode == 0:
            text += r.stdout
        i += 1
    return parse_dcmatch(text)


def parse_dcmatch(text):
    out, cur, sec, mode = {}, None, None, None
    for line in text.splitlines():
        m = re.match(r"^Unit: (\S+)", line)
        if m:
            cur, sec = out.setdefault(m.group(1), {"list": []}), None
            continue
        m = re.match(r"^Section (\d+): (\S+)\s+\[\w+ [^\]]*\]\s+addr=\S+\s+len=0x([0-9a-f]+)"
                     r"\s+align=0x([0-9a-f]+)", line)
        if m and cur is not None:
            sec = dict(name=m.group(2), length=int(m.group(3), 16), align=int(m.group(4), 16),
                       exports=[], ext=[], int=[], data=bytearray())
            cur["list"].append(sec)
            mode = None
            continue
        if sec is None:
            continue
        s = line.strip()
        for head, md in (("Exports:", "exp"), ("External relocations", "ext"),
                         ("Internal relocations", "int"), ("Object data:", "data")):
            if s.startswith(head):
                mode = md
                break
        else:
            if s.startswith("Imports"):
                sec = None
            elif mode == "exp":
                m = re.match(r"(\S+)\s+section=\d+\s+offset=0x([0-9a-f]+)", s)
                if m:
                    sec["exports"].append((m.group(1), int(m.group(2), 16)))
            elif mode == "ext":
                m = re.match(r"addr=0x([0-9a-f]+)\s+(\S+)\s+addend=(\S+)\s+width=4", s)
                if m:
                    add = int(m.group(3), 16) if m.group(3).startswith("0x") else 0
                    sec["ext"].append((int(m.group(1), 16), m.group(2), add))
            elif mode == "int":
                m = re.match(r"addr=0x([0-9a-f]+)\s+-> section (\d+)\s+addend=(\S+)(.*)", s)
                if m:
                    add = int(m.group(3), 16) if m.group(3).startswith("0x") else 0
                    end = "ref=end" in m.group(4)
                    sec["int"].append((int(m.group(1), 16), None if end else int(m.group(2)), add))
            elif mode == "data":
                m = re.match(r"^[0-9a-f]{8}  (.{48})", line)
                if m:
                    sec["data"] += bytes.fromhex(m.group(1).replace(" ", ""))
    members = {}
    for name, u in out.items():
        secs = {}
        names = [s["name"] for s in u["list"]]
        for s in u["list"]:
            if s["length"]:
                s["data"] = bytes(s["data"])
                s["int"] = [(o, names[t] if t is not None else None, a) for o, t, a in s["int"]]
                secs[s["name"]] = s
        members[name] = secs
    return members


def sdk_obj(lib, member, secs):
    syms = {n: (sec, off) for sec, s in secs.items() for n, off in s["exports"]}
    return Obj(f"{lib}({member})", secs, syms, f"input @DC_SDK@\\Libraries\\{lib}.lib({member})")


def place_sdk(img, scan, members, known):
    """The scan's placements whose relocations agree with known, learning
    from each; of several candidates for a place, the one whose exports
    known confirms, else the first by LIBS (the same object)."""
    cands = collections.defaultdict(list)
    for lib in scan["sdks"][0]["libraries"]:
        name = lib["name"][:-4]
        if name not in LIBS:
            continue
        for o in lib["objects"]:
            if o["file"] not in members[name]:
                continue
            for pl in o["placements"]:
                at = tuple(sorted((s["name"], int(s["addr"], 16)) for s in pl["sections"] if s["addr"]))
                if all(REGIONS[x][0] <= v < REGIONS[x][1] for x, v in at):
                    cands[at].append((name, o["file"]))
    objs, used = {}, set()
    pending = dict(cands)
    while True:
        progress = False
        for at, keys in list(pending.items()):
            bases = dict(at)
            obj = {k: sdk_obj(*k, members[k[0]][k[1]]) for k in keys if k not in used}
            score = {k: o.agrees(img, known, bases) for k, o in obj.items()}
            good = [k for k in obj if score[k][1] == 0 and all(o.same(img, s, b)
                                                                for o in [obj[k]] for s, b in bases.items())]
            confirmed = [k for k in good if any(known.get(n) == bases[s] + off for s, b in bases.items()
                                                for n, off in obj[k].secs[s]["exports"])]
            same_obj = len({k[1] for k in good}) == 1
            pick = (confirmed[0] if len(confirmed) == 1 else
                    good[0] if len(good) == 1 else None)
            if not good:
                del pending[at]
                progress = True
                continue
            if pick is None:
                continue
            o = obj[pick]
            o.base = dict(bases)
            for s in bases:
                o.harvest(img, known, s)
            for n, (s, off) in o.syms.items():
                if s in bases:
                    known.setdefault(n, bases[s] + off)
            objs[pick] = o
            used.add(pick)
            del pending[at]
            progress = True
        if not progress:
            break
    # Copies of one object in several libraries: any will do.
    for at, keys in list(pending.items()):
        bases = dict(at)
        keys = sorted((k for k in keys if k not in used), key=lambda k: LIBS.index(k[0]))
        obj = {k: sdk_obj(*k, members[k[0]][k[1]]) for k in keys}
        good = [k for k in keys if obj[k].agrees(img, known, bases)[1] == 0]
        if good and len({k[1] for k in good}) == 1:
            o = obj[good[0]]
            o.base = dict(bases)
            for s in bases:
                o.harvest(img, known, s)
            objs[good[0]] = o
            used.add(good[0])
            del pending[at]
    # Of overlapping objects, the one whose exports the code calls, else the
    # bigger: the other is a coincidence.
    def weight(o):
        hits = sum(known.get(n) == o.base[s] + off for n, (s, off) in o.syms.items() if s in o.base)
        return hits, max(s["length"] for s in o.secs.values())
    taken, keep = collections.defaultdict(list), {}
    for k, o in sorted(objs.items(), key=lambda x: weight(x[1]), reverse=True):
        spans = [(sec, b, b + o.secs[sec]["length"]) for sec, b in o.base.items()]
        if any(s0 < e and b < e0 for sec, b, e in spans for s0, e0 in taken[sec]):
            print(f"note: {o.key} at {o.base} overlaps a bigger object, left to the ROM", file=sys.stderr)
            continue
        for sec, b, e in spans:
            taken[sec].append((b, e))
        keep[k] = o
    objs = keep
    # A name something imports that falls inside an object which does not
    # define it: the object is a coincidence (the real one holds the same code).
    defined = {n for o in objs.values() for n in o.syms}
    for n, v in known.items():
        if n in defined:
            continue
        for k, o in list(objs.items()):
            if any(b <= v < b + o.secs[s]["length"] for s, b in o.base.items()):
                print(f"note: {o.key} holds {n}, which it does not define: left to the ROM",
                      file=sys.stderr)
                del objs[k]
    for at in pending:
        print(f"note: {' '.join(f'{s} {a:08X}' for s, a in at)}: "
              f"{', '.join(f'{k[0]}({k[1]})' for k in cands[at])} undecided, left to the ROM",
              file=sys.stderr)
    return list(objs.values())


def sdk_order(objs):
    """A link order agreeing with every section's addresses."""
    after = collections.defaultdict(set)
    deg = collections.Counter()
    for sec in {s for o in objs for s in o.base}:
        seq = sorted((o.base[sec], i) for i, o in enumerate(objs) if sec in o.base)
        for (_, a), (_, b) in zip(seq, seq[1:]):
            if b not in after[a]:
                after[a].add(b)
                deg[b] += 1
    rank = ["P", "C", "B", "PSG", "CSG", "DSG", "DSG32", "BSG", "BSG32"]
    key = {i: min((rank.index(s), a) for s, a in o.base.items() if s in rank) for i, o in enumerate(objs)}
    ready = sorted((key[i], i) for i in range(len(objs)) if not deg[i])
    out = []
    while ready:
        _, i = ready.pop(0)
        out.append(objs[i])
        for j in after[i]:
            deg[j] -= 1
            if not deg[j]:
                bisect.insort(ready, (key[j], j))
    if len(out) != len(objs):
        sys.exit("the library objects' sections disagree on their order")
    return out


# ---------------------------------------------------------------- NAOMI units

class Naomi:
    """A unit disassembled into naomi/asm. A game unit takes its share of
    every section between the shared ones; a library gap unit holds one gap."""

    def __init__(self, name, ranges=None, game=True, code=None):
        self.name, self.game = name, game
        self.ranges = dict(ranges or {})
        self.code = code  # its code section
        self.refs = set()
        self.starts = {}


def looks_like_start(img, a):
    """Opens with a register push or a stack frame, and is not the low half
    of a pointer."""
    w = img.u16(a)
    if a % 4 == 0 and img.u16(a + 2) >> 8 == 0x8C:
        return False
    return w == 0x4F22 or (w & 0xF00F == 0x2006 and w & 0x0F00 == 0x0F00) \
        or (w & 0xFF00 == 0x7F00 and w & 0x80)


def find_starts(img, lo, hi, known):
    """Function starts in [lo, hi): the known ones, every address a word of the
    image or a bsr points at, and code nothing reaches that opens like a
    function."""
    ptrs = PTRS(img)
    starts = {lo} | {k for k in known if lo <= k < hi} | {p for p in ptrs if lo <= p < hi and p % 2 == 0}
    while True:
        code = Code(img, sorted(starts), hi)
        new = {branch_target(a, img.u16(a), "bsr") for a in code.code
               if kind(img.u16(a)) == "bsr"}
        new = {t for t in new if lo <= t < hi}
        seen, prev = covered(code), True
        for a in range(lo, hi, 2):
            if a in seen:
                prev = True
            elif img.u16(a) not in (0x0009, 0x0000):
                if prev and looks_like_start(img, a):
                    new.add(a)
                prev = False
        new -= starts
        if not new:
            return starts
        starts |= new


_ptrs = None


def PTRS(img):
    global _ptrs
    if _ptrs is None:
        _ptrs = {img.u32(a) for a in range(img.base, img.base + len(img.data) - 3, 4)}
    return _ptrs


def split(units, lo, hi):
    """Cut [lo, hi) into consecutive ranges, one per unit in order (some
    empty), so that as many of the addresses each unit's code points at as
    can be fall in its own range."""
    cuts = sorted({lo, hi} | {a & ~3 for u in units for a in u.refs if lo < a < hi})
    n = len(cuts)
    inside = []
    for u in units:
        mine = sorted(a for a in u.refs if lo <= a < hi)
        inside.append([bisect.bisect_left(mine, c) for c in cuts])
    best = [[-1] * n for _ in units]
    back = [[0] * n for _ in units]
    for i in range(n):
        best[0][i] = inside[0][i]
    for j in range(1, len(units)):
        for i in range(n):
            for k in range(i + 1):
                v = best[j - 1][k] + inside[j][i] - inside[j][k]
                if v > best[j][i]:
                    best[j][i], back[j][i] = v, k
    out, i = {}, n - 1
    for j in range(len(units) - 1, -1, -1):
        k = back[j][i] if j else 0
        if cuts[k] < cuts[i]:
            out[units[j]] = (cuts[k], cuts[i])
        i = k
    return out


def walk(order, sec, img, known):
    """Lay sec out along the link order: the placed objects where they are,
    an unplaced one where it fits, the gaps to the NAOMI units in between.
    Returns new gap units to insert, as (index in order, unit)."""
    lo, hi = REGIONS[sec]
    pending, cur, new, last = [], lo, [], -1

    def flush(end, at, nxt=None):
        nonlocal cur
        cur = min((cur + 3) & ~3, max(cur, end))  # sections are 4-aligned
        if end - cur >= 4 or (end > cur and any(img.slice(cur, end))):
            if pending:
                for u, (a, b) in split(pending, cur, end).items():
                    u.ranges[sec] = (a, b - a)
            else:
                u = Naomi(f"{cur & 0xFFFFFF:06x}", {sec: (cur, end - cur)}, game=False,
                          code=sec if sec in CODE else None)
                if u.code and nxt and reaches_past(img, cur, end):
                    raise Misfit(nxt, sec)  # its code runs on: a coincidence
                new.append((at, u))
        pending.clear()
        cur = max(cur, end)

    for i, e in enumerate(order):
        if isinstance(e, Naomi):
            if sec in e.ranges:  # fixed: a game unit's P
                b, ln = e.ranges[sec]
                flush(b, i)
                cur, last = b + ln, i
            elif e.game and sec in GAME:
                pending.append(e)
            continue
        if sec not in e.secs:
            continue
        s = e.secs[sec]
        if sec not in e.base:
            # Where its bytes are before the next placed object; a BSS one
            # right here.
            # Where an export the code uses says, else right here: if its
            # bytes are, or (BSS) if it fills the room to the next placed
            # object exactly.
            nxt = min([x.base[sec] for x in order[i + 1:] if isinstance(x, Obj) and sec in x.base]
                      + [hi])
            a = (cur + s["align"] - 1) & -s["align"]
            by_name = {known[n] - off for n, off in s["exports"] if n in known}
            room = [x for x in order[i + 1:] if isinstance(x, Obj) and sec in x.secs
                    and x.base.get(sec, nxt) < nxt]
            # Data whose bytes are mostly pointers matches anywhere masked: its
            # pointers must also agree with the known addresses, and one must.
            fits = [b for b in range(a, nxt - s["length"] + 1, 4)
                    if e.same(img, sec, b) and e.points(img, known, sec, b) != (0, 1)]
            sure = [b for b in fits if e.points(img, known, sec, b)[0]]
            if len(by_name) == 1:
                at = by_name.pop()
            elif s["data"] and fits and (fits[0] == a and not s["ext"] + s["int"] or len(sure) == 1):
                at = fits[0] if not s["ext"] + s["int"] else sure[0]
            elif not s["data"] and not room and ((a + s["length"] + 3) & ~3) >= nxt:
                at = a
            else:
                raise Misfit(e, sec)
            if pending or not a <= at <= nxt - s["length"] or not e.same(img, sec, at):
                raise Misfit(e, sec)
            e.base[sec] = at
            e.placed_here.add(sec)
            e.harvest(img, known, sec)
        b = e.base[sec]
        if b < cur:
            sys.exit(f"{e.key} {sec} at {b:08X} overlaps {cur:08X}")
        flush(b, last + 1 if not pending and last >= 0 else i, e)
        cur = b + s["length"]
        last = i
    flush(hi, last + 1 if last >= 0 else len(order))
    return new


def reaches_past(img, lo, hi):
    """Code in [lo, hi) loads from or branches to beyond hi."""
    code = Code(img, sorted(find_starts(img, lo, hi, set())), hi)
    bsr = [branch_target(a, img.u16(a), "bsr") for a in code.code if kind(img.u16(a)) == "bsr"]
    return any(t > hi for t in list(code.slots) + list(code.targets) + bsr if t >= lo)


# ---------------------------------------------------------------- symbols

class Symbols:
    """Every name of the NAOMI image: address -> names, and the sections they
    sit in, to reach an unnamed address from the name before it."""

    def __init__(self):
        self.addr = {}
        self.at = collections.defaultdict(set)
        self.sections = []

    def add(self, name, a):
        if self.addr.get(name, a) != a:
            sys.exit(f"{name} at both {self.addr[name]:08X} and {a:08X}")
        self.addr[name] = a
        self.at[a].add(name)

    def name_at(self, a):
        return min(self.at[a]) if self.at.get(a) else None

    def freeze(self):
        self.sections.sort()
        self.starts = [s[0] for s in self.sections]
        self.sorted = sorted(self.at)

    def section_of(self, v):
        i = bisect.bisect_right(self.starts, v) - 1
        hit = None
        while i >= 0:
            s, e, owner = self.sections[i]
            if s <= v < e:
                return s, e, owner
            if v == e and e > s and not hit:
                hit = (s, e, owner)
            if e < v and s < v - 0x100000:
                break
            i -= 1
        return hit

    def symbolize(self, v, unit):
        hit = self.section_of(v)
        if not hit:
            return None
        s, e, _ = hit
        i = bisect.bisect_right(self.sorted, v) - 1
        if i < 0 or self.sorted[i] < s:
            return None
        a = self.sorted[i]
        n = self.name_at(a)
        return n if a == v else f"{n}+H'{v - a:X}"


# ---------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", type=Path)
    ap.add_argument("--scan", type=Path, required=True)
    ap.add_argument("--dcmatch", required=True)
    ap.add_argument("--names", type=Path, required=True,
                    help="`F address name` lines: game functions identical to Rev A")
    ap.add_argument("units", nargs="*", help="write only these")
    a = ap.parse_intermixed_args()

    import json
    data = a.binary.read_bytes()
    if hashlib.sha1(data).hexdigest() != build.VERSIONS["naomi"].sha1:
        sys.exit(f"{a.binary} is not the NAOMI main program")
    img = Image(data, BASE)
    sdk = Path(os.environ["DC_SDK_R10_1"]) / "Libraries"
    known = {}

    # Shared game units: P from the table, the rest from relocations.
    order, game = [], []
    strt1 = dcmatch_members(a.dcmatch, sdk / "strt1.obj")["strt1"]
    strt1 = Obj("strt1", strt1, {n: (s, o) for s, x in strt1.items() for n, o in x["exports"]},
                "input @DC_SDK@\\Libraries\\strt1.obj")
    strt1.base = dict(STRT1)
    for sec in STRT1:
        strt1.harvest(img, known, sec)
    order.append(strt1)
    for name, secs, has_code in FRONT:
        u = Naomi(name, secs, game=False, code="IP")
        u.data_only = not has_code
        order.append(u)
        game.append(u)
    for name, p, shared in UNITS:
        if shared:
            o = game_obj(name)
            if p:
                o.base["P"] = p
                o.harvest(img, known, "P")
            order.append(o)
        else:
            u = Naomi(name, {"P": (p, 0)} if p else {}, code="P" if p else None)
            order.append(u)
        game.append(order[-1])
    for o in game:
        if isinstance(o, Obj):
            for sec, s in o.secs.items():
                for n, off in s["exports"]:
                    if n in known and o.base.setdefault(sec, known[n] - off) != known[n] - off:
                        sys.exit(f"{o.key} {sec}: two places")

    # The library objects.
    members = {lib: dcmatch_members(a.dcmatch, sdk / f"{lib}.lib") for lib in LIBS}
    libobjs = sdk_order(place_sdk(img, json.loads(a.scan.read_text()), members, known))
    order += libobjs

    # Game units: P extents from the table, function starts, code pointers.
    pstarts = sorted(o.base["P"] if isinstance(o, Obj) else o.ranges["P"][0]
                     for o in game if (isinstance(o, Obj) and "P" in o.base)
                     or (isinstance(o, Naomi) and "P" in o.ranges))
    runtime = min(o.base["P"] for o in libobjs if "P" in o.base)
    pstarts.append(runtime)
    for u in game:
        if isinstance(u, Naomi) and u.code == "P":
            s = u.ranges["P"][0]
            e = pstarts[pstarts.index(s) + 1]
            u.ranges["P"] = (s, e - s)
    for u in game:
        if isinstance(u, Naomi) and u.code and not getattr(u, "data_only", False):
            s, ln = u.ranges[u.code]
            u.starts = find_starts(img, s, s + ln, set(known.values()))
            code = Code(img, list(u.starts), s + ln)
            u.refs = {img.u32(t) for t, k in code.slots.items() if k == 4 and is_ptr(img.u32(t))}
            dc = dc_unit(u.name)
            if dc:
                u.refs |= {known[x] for x in game_obj(dc).syms if x in known}
    pointed = set().union(*(u.refs for u in game if isinstance(u, Naomi)))

    # Shared sections no relocation placed: where their bytes are; of
    # several such places, one code points at.
    for o in game:
        if isinstance(o, Obj):
            for sec, s in o.secs.items():
                if sec not in o.base:
                    lo, hi = REGIONS[sec]
                    hits = [b for b in range(lo, hi - s["length"] + 1, 4) if o.same(img, sec, b)]
                    if len(hits) > 1:
                        hits = [b for b in hits if any(b + off in pointed for _, off in s["exports"])]
                    if len(hits) != 1:
                        sys.exit(f"{o.key} {sec}: {len(hits)} places")
                    o.base[sec] = hits[0]
                if not o.same(img, sec, o.base[sec]):
                    sys.exit(f"{o.key} {sec} differs from NAOMI's at {o.base[sec]:08X}")

    # Lay every section out; gaps among the library objects become units.
    # An object a section does not fit is dropped and the layout redone.
    plain = list(order)
    while True:
        order = list(plain)
        for o in order:
            if isinstance(o, Obj):
                for sec in o.placed_here:
                    del o.base[sec]
                o.placed_here = set()
            elif o.game:
                o.ranges = {k: v for k, v in o.ranges.items() if k not in GAME or k == "P"}
        try:
            for sec in REGIONS:
                for at, u in sorted(walk(order, sec, img, known), key=lambda x: -x[0]):
                    order.insert(at, u)
            break
        except Misfit as m:
            print(f"note: {m.args[0].key} {m.args[1]} does not fit, left to the ROM", file=sys.stderr)
            plain.remove(m.args[0])
    units = [u for u in order if isinstance(u, Naomi)]
    for u in units:
        if u.code and not u.game and not u.starts and not getattr(u, "data_only", False):
            s, ln = u.ranges[u.code]
            u.starts = find_starts(img, s, s + ln, set(known.values()))
            code = Code(img, list(u.starts), s + ln)
            u.refs = {img.u32(t) for t, k in code.slots.items() if k == 4 and is_ptr(img.u32(t))}

    # Names.
    revA = {int(x[1], 16): sym(x[2]) for x in map(str.split, a.names.read_text().splitlines())
            if x and x[0] == "F"}
    syms = Symbols()
    for o in order:
        if isinstance(o, Obj):
            for n, (sec, off) in o.syms.items():
                if sec in o.base:
                    syms.add(n, o.base[sec] + off)
            for sec, b in o.base.items():
                syms.sections.append((b, b + o.secs[sec]["length"], o.key))
    for n, v in known.items():
        if n not in syms.addr:
            syms.add(n, v)
    for u in units:
        for sec, (s, ln) in u.ranges.items():
            syms.sections.append((s, s + ln, u.name))
        u.starts = {f: syms.name_at(f) or revA.get(f) or gen("FUN", f) for f in u.starts}
        for f, n in u.starts.items():
            syms.add(n, f)
    syms.freeze()
    owner = {u.name: u for u in units}
    pointers = set()
    for u in units:
        pointers |= u.refs
        for sec, (s, ln) in u.ranges.items():
            if sec != u.code and sec not in BSS:
                pointers |= {img.u32(x) for x in range(s, s + ln - 3, 4) if is_ptr(img.u32(x))}
    pointers |= set(known.values())
    labels = {u.name: collections.defaultdict(dict) for u in units}
    code_labels = {u.name: {} for u in units}
    for v in sorted(pointers):
        hit = syms.section_of(v)
        if not hit or hit[2] not in owner or v == hit[1]:
            continue
        u = owner[hit[2]]
        sec = next(k for k, (s, ln) in u.ranges.items() if s <= v < s + ln)
        names = sorted(syms.at.get(v, ())) or [gen(PREFIX[sec] if sec != u.code else "code", v)]
        if sec == u.code:
            if v not in u.starts:
                code_labels[u.name][v] = names[0]
        else:
            labels[u.name][sec].setdefault(v - u.ranges[sec][0], names)
    for u in units:
        for sec in BSS & set(u.ranges):
            if 0 not in labels[u.name][sec]:
                s = u.ranges[sec][0]
                labels[u.name][sec][0] = sorted(syms.at.get(s, ())) or [gen("var", s)]
        for sec, offs in labels[u.name].items():
            for off, ns in offs.items():
                for x in ns:
                    syms.add(x, u.ranges[sec][0] + off)
        for v, x in code_labels[u.name].items():
            syms.add(x, v)
    syms.freeze()

    # Emit and check.
    OUT.mkdir(parents=True, exist_ok=True)
    failed = False
    for u in units:
        if a.units and u.name not in a.units:
            continue
        r = dict(sorted(u.ranges.items(), key=lambda x: x[1][0]))
        bss = [k for k in r if k in BSS]
        if len(bss) > 1:
            sys.exit(f"{u.name}: {bss}")
        emit = {k: v for k, v in r.items() if k not in BSS}
        lab = {k: v for k, v in labels[u.name].items() if k not in BSS}
        if bss:
            lab["B"] = labels[u.name][bss[0]]
        names = {x for v in labels[u.name].values() for ns in v.values() for x in ns} \
            | set(u.starts.values()) | set(code_labels[u.name].values())
        path = OUT / f"{u.name}.src"
        write_unit(path, f"; {u.name}: bootstrapped from epr-23468a.ic22 by scripts/bootstrap_naomi_asm.py",
                   img, syms, u.name, emit, sorted(((x, f) for f, x in u.starts.items()), key=lambda t: t[1]),
                   lab, names, r[bss[0]][1] if bss else None, code_labels=code_labels[u.name],
                   bss_section=bss[0] if bss else "B", code_sections=(u.code,) if u.code else ())
        bad = verify(path, syms, img, r, "R10.1")
        sizes = " ".join(f"{k} {v[0]:08X}+{v[1]:#x}" for k, v in r.items())
        print(f"{u.name:24} {sizes}: {'OK' if not bad else '; '.join(bad)}")
        failed |= bool(bad)

    # The link order: strt1, the game (build.py's units), the libraries.
    lines, inputs = [], False
    for o in order:
        if o in game:
            if not inputs:
                lines.append("@INPUTS@")
                inputs = True
        elif isinstance(o, Obj):
            lines.append(o.line)
        else:
            lines.append(f"input @OUTPUT@\\naomi\\asm\\{o.name}.obj")
    TEMPLATE.write_text(TEMPLATE_TEXT.replace("@ORDER@", "\n".join(lines)))
    print("units: " + " ".join(u.name for u in game if isinstance(u, Naomi)))
    sys.exit(1 if failed else 0)


def dc_unit(unit):
    """The DC unit a NAOMI one replaces, from its name, if any."""
    tail = unit.partition("_")[2]
    return next((Path(u).name for u in build.UNITS
                 if tail and Path(u).name.partition("_")[2] == tail), None)


TEMPLATE_TEXT = """align_section
udfcheck
elf
output @OUTPUT@\\tbg.elf

; generated once by scripts/bootstrap_naomi_asm.py: the NAOMI link order
@ORDER@

print @OUTPUT@\\tbg.map
form a
start IP(8C020000),DSGLH(8C0210DC)
exit
"""


if __name__ == "__main__":
    main()
