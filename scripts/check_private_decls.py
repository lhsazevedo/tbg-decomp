#!/usr/bin/env python3
"""Check that headers declare only a unit's *public* interface.

Complements check_naming.py, which enforces the forward half of the invariant
(every public function/extern is declared in its owning header; no `.c`
re-declares another unit's symbol). This enforces the reverse half: a header
must not declare a symbol that is *private* -- defined by a unit's own `.c` and
referenced by nothing outside that unit. Such a symbol belongs in the `.c`
(marked STATIC), not in any header.

Ground truth comes from the regular `./build.py` build objects
(build/output/src/**/*.obj -- the C units' <unit>.obj and the undecompiled
asm units' asm/<name>.obj, i.e. exactly the link inputs minus the SDK libs).
For each linker symbol `sh4objtest inspect --format=json` gives the defining
object (sections[].exports[]) and every cross-object reference
(sections[].externalRelocations[]). A symbol is private iff no object other
than its definer references it.

The plain build's call graph is necessarily incomplete mid-project: a symbol
whose only C-side caller lives in a not-yet-decompiled function looks private
there even though the shipped game calls it cross-unit. So a symbol is also
considered referenced if some OTHER unit's archived original `.src`
(build/output_matching/asm/decompiled/*.obj -- same source check_naming.py
trusts for original symbol names) still holds a live `.IMPORT` of it; that
`.IMPORT` is ground truth that the real game links it across units, whether or
not our decompilation has reached the call site yet.

NAOMI's naomi/src units are checked against the NAOMI matching build
(build/output_matching_naomi), its only build: the owners are the naomi/src
objects it compiled from C, the referrers every object it links. That link is
complete (the asm units are full link inputs), so no archive is needed. It
defines MATCHING, so an NM_STATIC symbol there reads as exported; whether it is
private is still decided by its references, as here.

A private symbol owned by a unit's `.c` is flagged only when its name is also
declared in some `src/*.h` or `naomi/src/*.h` -- that header declaration is
the thing to remove.
Types/enums/macros/typedefs are never linker symbols, so they are inherently
ignored; data owned by an undecompiled asm unit is ignored too (no `.c` to
move it into).

Usage: scripts/check_private_decls.py
Env:   SH4OBJTEST=path/to/sh4objtest   (default: sh4objtest)
"""
import json
import os
import re
import subprocess
import sys
from pathlib import Path

from check_naming import NO_ADDR_ALLOWLIST

SH4OBJTEST = os.environ.get("SH4OBJTEST", "sh4objtest")

TRAILING_COMMENT = re.compile(r"\s*//.*$")
BLOCK_COMMENT = re.compile(r"/\*.*?\*/", re.DOTALL)


def strip_comments(text):
    """Blank out /* ... */ and // comments (keeping newlines, so line-based
    scans and match positions elsewhere in the file are unaffected). A header
    prototype and a doc comment that happens to name that same function ahead
    of a "(" must not be conflated -- see header_declares."""
    text = BLOCK_COMMENT.sub(lambda m: "\n" * m.group().count("\n"), text)
    return "\n".join(TRAILING_COMMENT.sub("", line) for line in text.splitlines())


# Symbols we deliberately keep public even though nothing currently references
# them across units (so the object-level check would call them private):
#   - heap* :
#   - RouteInstallUnusedLoad_8c014934 : unused
#   - ReplayMenuOpen_8c01673a : unused debug-menu entry point
KEEP_PUBLIC = {
    # unused general-purpose heap API
    "HeapInit_8c010fe8", "HeapAlloc_8c01102a", "HeapFree_8c0110c4",
    # unused
    "RouteInstallUnusedLoad_8c014934",
    # unused debug-menu entry point
    "ReplayMenuOpen_8c01673a",
    # only NAOMI's attract calls it
    "StopDrawMarker_8c02cd92",
    # only caller is 01614c_replay_menu's unreferenced startReplaySave_8c016924,
    # which the plain build drops
    "ReplayCodecPack_8c02f934",
    # unreferenced global the original placed by declaring it in its header: SHC
    # lays B out by first declaration, so only a header declaration puts it
    # between var_cabinCamera_8c1bb984 and var_busState_8c1bb9d0
    "var_8c1bb9c4",
    # same: only a header declaration puts it ahead of 024b4c_bus_camera's
    # public vars
    "var_fixedCameraTarget_8c227d90",
    # same: only a header declaration puts it between 0289ac_pedestrians' public
    # var_activePedPreset_8c22822c and var_pedGroupCount_8c228234
    "var_pedGroups_8c228230",
    # SHC changes the data layout otherwise
    "var_adxtHandles_8c0fcd20",
    # SHC changes the data layout otherwise
    "var_texlistQueueDoneCount_8c157a68",
    # SHC changes the data layout otherwise
    "var_datDir_8c18ad2c",
    # SHC changes the data layout otherwise
    "var_loadLatch_8c18adac",
    # SHC changes the data layout otherwise
    "var_routeModelIndexes_8c18adb0",
    # SHC changes the data layout otherwise
    "var_segmentHasStop_8c2286a4",
    # SHC changes the data layout otherwise: 02d19c_passenger's B ahead of
    # its public var_passengerFadeColor_8c228960
    "var_boardSpot2_8c228910", "var_boardSpot3_8c22891c",
    "var_boardSpot1_8c228928", "var_exitSpot1_8c228934",
    "var_exitSpot2_8c228940", "var_exitSpot3_8c22894c",
    "var_passengerActed_8c228958", "var_passengersFadedOut_8c22895c",
    # SHC changes the data layout otherwise: ahead of 02b2f0_grading's public
    # var_runState_8c2285c4
    "var_driveMsgQueue_8c228564",
    # SHC changes the data layout otherwise: ahead of the cabinet's public B
    # (NAOMI_CHANGE_CABINET_IO)
    "var_keyRepeat_8c157ad4", "var_stickLatchX_8c157ae4",
    "var_stickLatchY_8c157ae8", "var_bootSentinel_8c157aec",
    # unreferenced tail after var_peripherals_8c1ba35c; SHC changes the data
    # layout otherwise
    "var_8c1ba390",
    # NAOMI jvs (libjamma): uncalled library functions, which SHC drops when
    # static
    "nlaJAMMAKeepCommandTail", "nlaJAMMAReadDoubleNoWait",
    # NAOMI jvs: B only it uses; SHC changes the data layout otherwise
    "nlaJAMMAErrorAcknowledge", "nlaJAMMAErrorReport",
    "nlaJAMMAStatusError", "nlaJAMMAAutoCommandBytes",
    "nlaJAMMAAutoCommand", "nlaJAMMARecentAutoCommand",
    "nlaJAMMACoinOld", "nlaJAMMACoinFlg",
    "nlaJAMMAAckBytes", "addcmd",
    # NAOMI nlasec (cart): an SDK function the game never calls, which SHC
    # drops when static
    "nlaPFSBAccessBank",
    # NAOMI nlam (libam): SDK functions the game never calls, which SHC drops
    # when static
    "FUN_8c0489e2", "nlaBackupClear", "nlaBackupSystemDataClear",
    "nlaChangeCreditSequence", "nlaCheckReleaseBootROM",
    "nlaCheckUserEEPROMArea", "nlaCheckWaitROMDMA",
    "nlaCredirServiceModeChange", "nlaCreditConfForce", "nlaCreditProcess",
    "nlaExitTestMode", "nlaGetBackupData", "nlaGetBootFuncitonAddress",
    "nlaGetCreditConf", "nlaGetCreditDataP", "nlaGetROMCRC", "nlaInTestMode",
    "nlaInitCreditData", "nlaInitSystemBoot", "nlaInitSystemNoBoot",
    "nlaInitUserEEPROM", "nlaJumpGameMode", "nlaJumpGameTestMode",
    "nlaJumpMultiGame", "nlaLoadBootService", "nlaLoadBootServiceDebug",
    "nlaLoadProgramMultiSlave", "nlaPutLED", "nlaROMTypeSet",
    "nlaROMWaitInit", "nlaReadROMDMA", "nlaSetSystemFlagForce",
    "nlaSetTestModeCount", "nlaUpdateUserBackupPart", "nlaUpdateUserEEPROM",
    "nlaVersionInfo",
    # Shinobi's MPAPI_ (KAEDE): uncalled SDK functions, which SHC drops when
    # static
    "mpdrv_get_lastsendaddr", "mpdrv_get_version",
    # Shinobi's GDFSIF_ (SG_GD): uncalled functions no SDK header declares,
    # which SHC drops when static
    "gdFsReadW", "gdFsSetGlobalErr", "gdFsGetGlobalErr", "gdFsCreateHn",
    "gdFsLoadDirFast", "gdFsOpenFast",
    # Shinobi's GDFS_ (SG_GD): called only by shinobi.lib's gdfsdir_, a
    # library member this check doesn't read
    "gdFsGetLE4", "gdFsReadWG",
    # Shinobi's KDAPI_: called only by shinobi.lib's pdvib_, a library
    # member this check doesn't read
    "kdDevGetVibrationInfo",
    # sg_sd's sdPstmGet*: called only by sg_sd.lib's sd_pstm_get_stat_, a
    # library member this check doesn't read
    "sdPstmGetDrctLev", "sdPstmGetErr", "sdPstmGetFlg", "sdPstmGetFxLev",
    "sdPstmGetPan", "sdPstmGetPitch", "sdPstmGetVol",
    # NAOMI's gdRmc: uncalled, which SHC drops when static
    "FUN_8c0a678c", "FUN_8c0a6794", "FUN_8c0a6b44",
    # NAOMI's GD default handler: reached only by a raw offset in 04bca4's table
    "FUN_8c0fb420",
}

# SDK-mirrored / infra names (scif_*, BupExit, main, serialprintf, ...) whose
# visibility is a contract, not usage-derived: they can look private in one build
# config yet be referenced by the SDK, boot code, or a serial-debug build. Reuse
# check_naming.py's set so the two checks agree. njUserInit/Main/Exit are not here
# -- they carry address suffixes and are already public via 010080_main.obj.
EXEMPT = NO_ADDR_ALLOWLIST | KEEP_PUBLIC


def inspect(obj):
    txt = subprocess.run([SH4OBJTEST, "inspect", obj, "--format=json"],
                         capture_output=True, text=True, check=True).stdout
    # sh4objtest sometimes prints a "WARN: ..." diagnostic on stdout ahead
    # of the JSON doc itself (e.g. a debug-symbol chunk parse quirk) --
    # echo it so it stays visible, then skip straight to the object so it
    # doesn't break json.loads.
    brace = txt.index("{")
    if brace:
        print(txt[:brace], end="", file=sys.stderr)
    return json.loads(txt[brace:])


def header_declares(header_text, name, kind):
    """A function is declared by a prototype `... name(`; data by a bare
    word-boundary match on a non-comment line (mirrors check_naming.py). Both
    kinds are matched against comment-stripped text: a doc comment that merely
    *names* a function ahead of a following "(" (e.g. an unrelated call
    example) must not false-match as a declaration."""
    stripped = strip_comments(header_text)
    if kind == "func":
        return re.search(r"\b" + re.escape(name) + r"\s*\(", stripped) is not None
    word = re.compile(r"\b" + re.escape(name) + r"\b")
    for line in stripped.splitlines():
        if word.search(line):
            return True
    return False


def references(objs, root, owner=None):
    """Returns {symbol: {obj_id}} of the objects referencing each symbol, and
    fills `owner`, if given, with {symbol: (obj_id, kind)} of their exports.
    obj_id is the object's path relative to `root`."""
    importers = {}
    for obj in objs:
        obj_id = str(obj.relative_to(root))
        doc = inspect(str(obj))
        for sec in doc.get("sections", []):
            skind = "func" if sec.get("contents") == "code" else "data"
            if owner is not None:
                for e in sec.get("exports", []):
                    owner.setdefault(e["name"].lstrip("_"), (obj_id, skind))
            for r in sec.get("externalRelocations", []):
                importers.setdefault(r["name"].lstrip("_"), set()).add(obj_id)
    return importers


def private_decls(owner, importers, headers, repo_root):
    violations = []
    for sym, (obj_id, skind) in sorted(owner.items()):
        if sym in EXEMPT:
            continue
        if importers.get(sym, set()) - {obj_id}:
            continue  # referenced elsewhere -> public
        for hp, text in headers.items():
            if header_declares(text, sym, skind):
                unit = obj_id[:-len(".obj")]
                violations.append(f"[{unit}] {skind} '{sym}' is private; make it "
                                  f"STATIC (NM_STATIC if the unit is in a matching "
                                  f"build) and remove from {hp.relative_to(repo_root)}")
                break
    return violations


def main():
    repo_root = Path(__file__).resolve().parent.parent
    obj_root = repo_root / "build" / "output" / "src"
    objs = sorted(obj_root.rglob("*.obj")) if obj_root.is_dir() else []
    if not objs:
        sys.exit(f"No objects found under {obj_root} -- run `./build.py` first")

    # owner[symbol] = (obj_id, symbol_kind); importers[symbol] = {obj_id}
    owner = {}
    importers = references(objs, obj_root, owner)

    # A symbol's only C-side caller may live in a not-yet-decompiled function,
    # making it look private even though the shipped game links it cross-unit.
    # The archived original `.src` of every already-decompiled unit (same
    # source check_naming.py trusts) still holds the real `.IMPORT`s, so treat
    # a live one there as evidence the symbol is public. `.IMPORT` syntax can
    # only name a symbol the importing unit does NOT itself define, so these
    # entries are inherently cross-unit -- no self-reference to guard against.
    archived_root = repo_root / "build" / "output_matching" / "asm" / "decompiled"
    for obj in sorted(archived_root.glob("*.obj")) if archived_root.is_dir() else []:
        importer_id = f"archived:{obj.stem}"
        doc = inspect(str(obj))
        for sec in doc.get("sections", []):
            for r in sec.get("externalRelocations", []):
                importers.setdefault(r["name"].lstrip("_"), set()).add(importer_id)

    header_paths = sorted((repo_root / "src").rglob("*.h")) + sorted((repo_root / "naomi" / "src").rglob("*.h"))
    headers = {p: p.read_text(encoding="shift_jis") for p in header_paths}

    violations = private_decls(owner, importers, headers, repo_root)

    naomi_root = repo_root / "build" / "output_matching_naomi"
    naomi_c = sorted((naomi_root / "naomi" / "src").rglob("*.obj"))
    if naomi_c:
        naomi_owner = {}
        references(naomi_c, naomi_root, naomi_owner)
        naomi_importers = references(sorted(naomi_root.rglob("*.obj")), naomi_root)
        violations += private_decls(naomi_owner, naomi_importers, headers, repo_root)
        objs += naomi_c

    if violations:
        print(f"{len(violations)} private-declaration violation(s):\n")
        for v in violations:
            print(f"  {v}")
        sys.exit(1)

    print(f"OK: {len(objs)} object(s) checked, no private declarations in headers")


if __name__ == "__main__":
    main()
