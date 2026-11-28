# Rev A

What changed in `1ST_READ.BIN` between the original Japan release (the one this
project decompiles) and Rev A.

| | IP.BIN | `1ST_READ.BIN` |
|---|---|---|
| Original | T35402M V1.003, 1999-11-24 | 970,016 bytes |
| Rev A | T35402M V2.000, 2000-01-06 | 970,400 bytes (+0x180) |

The "Tokyo Bus Guide - Bijin Bus Guide Tenjou Disc" is not a build of the game:
it is a separate Sofdec movie player (T35404M "BUSNAVI", 2000-11-22, `BUS_*.SFD`)
and shares no game objects.

## Method

```sh
gdworkbench track extract "<Track 3>.bin" -o revA
dcmatch build-db build/output_matching/src --sdk "TBG matching" -o tbg.json
dcmatch merge ../dcmatch/db.json tbg.json -o all.json
dcmatch scan revA/root/1ST_READ.BIN --db all.json -o revA.json
```

Unplaced objects were then diffed with `sh-elf-objdump`, resolving literal-pool
pointers to our symbols through each section's placement delta.

dcmatch verifies code only. An object's data sections are located through its
relocations, not hashed, so a "placed" C/D section can still differ (see
course_menu below).

## Summary

- `./build.py matching --version reva` matches Rev A byte for byte (since
  `96a0dd31`); the original still matches.
- SDK libraries are identical (5,054 objects placed in the original, 5,045 in
  Rev A; the 9 missing are ours).
- 59 of 69 game objects with code are identical modulo relocations.
- Code changed in 10 units: `0129cc_game`, `013ae8_route`, `014934_unused_load`,
  `018644_file_select`, `01b19c_system_menu`, `01fa78_hud`, `024280_bus_input`,
  `02786c_bus_draw`, `02b464_grading`, `02c884_stop`. `014934_unused_load`
  has since been merged into `013ae8_route`, and `02b464_grading` (with
  `02b2f0_drive_msg`) into `02b2f0_grading` (see `docs/naomi_decisions.md`).

## Code changes

| Function | Flag | Rev A |
|---|---|---|
| `RouteInstallLoad`, `RouteInstallUnusedLoad` | `REV_A_FIX_ROUTE_LOAD_STALE_POINTERS` | Also zero `var_viewParams_8c18ad28` and `var_routeModelIndexes_8c18adb0` |
| `SystemMenuWriteToVmu` | `REV_A_FIX_VMU_RUN_REPORT_GAME_MODE` | Run report / unlock update only when `var_gameMode == 0` |
| `drawMirror` | `REV_A_CHANGE_FAR_MIRROR_NIGHT_LIGHT` | The far (`lod != 0`) mirror model at night draws with the simple light (`njCnkSimpleDrawObject`), as `drawAhead` already did, instead of the easy light |
| `HudSpawnTask` | `REV_A_FIX_HUD_MARK_TIMER_INIT` | Also initializes `var_hudMark_8c2264a8+0x8` |
| `BusInputUpdate` | `REV_A_FIX_MIRROR_ODD_LANE` | The four turn-signal mirror tests also show the mirror when `lane_0x6c & 1` (an odd lane) |
| `gradeLaneUse` | `REV_A_CHANGE_LANE_STRADDLE_RULE` | New lane-straddle rule: graded only while all three road probes have a `0x0f000000` lane-flags nibble and neither road A nor B has the illegal-change `0x40000` bit; the side comes from probe C (A and B agree) or from `var_prevLane` (they differ); the allowance is 270 frames when `signalSide_0x25c` signals that side, else 180 (after a first penalty 120; was 210/60/120 from the road's turn bits); moving frames count only while straddling |
| `onFadeRunFailed` | `REV_A_FIX_FAILED_RUN_DAY_GAME_MODE` | Advances `var_progress.days_0x00` only when `var_gameMode == 0`, as a passed run already did |
| `GameInit` | `REV_A_CHANGE_GAME_INIT_SKIP_UNUSED_VARS` | No longer touches `var_8c226434` / `var_8c226438` |
| `GameStartSelectedCourse` | `REV_A_FIX_START_STOP_INDEX_RESET` | Non-normal play modes also reset `var_startStopIndex_8c228704` to 0 |
| `FileSelectIsSaveValid` | `REV_A_CHANGE_SAVE_DAYS_CLAMP` | A day count above 30 is clamped to 30 instead of failing validation |
| `StopSetup` | `REV_A_FIX_STOP_SETUP_SEGMENT_REREAD` | Fixes the extra-stop pick reading past the segment table: re-reads `segments_0x08` from the course config before the loop |
| `BusDrawPlaceEntity` | `REV_A_CHANGE_TRAFFIC_PITCH_SPEED_LIMIT` | A traffic vehicle's acceleration pitch is stored only below 60 km/h (`speed_0x27c < 5/9`); at or above it the pitch is 0 |

`segmentReloadTask` has no source change: its case blocks move only because
`RouteInstallLoad`'s pool entries share its literal pool. The rest of
`02b464_grading` (`gradeIntersection`, `gradeFrame`, `runPhaseTask`, ...) differs
only in pool placement.

## Data changes

`016d2c_course_menu` code is unchanged, but its C section gains two trial-version
lines after 「さぁ、コースを選んでくれ」:

- 「この体験版では３つのコースの中の一部分を<E>走ることができるぞ」
- 「ここで運転のこつをつかんだら<E>ぜひ製品版に挑戦してみてくれ」

Flag: `REV_A_CHANGE_TRIAL_VERSION_DIALOG`. Its D gains `init_seqTrialVersion_8c044d68` (`{STORY_INTRO_01, 1}`, the two
lines, `{"", 0}`) after `init_seqFreeRunChooseCourse`, and a 67th
`init_instructorDialogs` entry pointing at it (`INSTR_TRIAL_VERSION`, 66).
Nothing requests dialog 66: every code change is ported and the build matches,
the only data-driven request (`init_penaltyMsgSetInstr`) is unchanged, and no
call site produces 66. A trial-version leftover.

No other data changed. The "+3" of `0129cc_game` C and "+1" of
`01b19c_system_menu` C are alignment padding (both sections are the same size
and bytes as the original's); `01fa78_hud` and `024280_bus_input` D are
byte-identical; `02b464_grading` D differs only in its pointers into itself
(+0x184). BSS sizes are unchanged.

## Layout

From a dcmatch scan of Rev A with the matching objects (2026-11-27): every SDK
object sits at the same place relative to its section, and every game object
not listed under Code changes is placed. The changed units' starts come from
their unchanged first bytes, and for `014934_unused_load` and `02c884_stop`
from the delinker (the only legal place, and a REQUIRED one).

Sections (end exclusive; IP, DSGLH and DSGLE are unchanged):

| Section | Original | Rev A |
|---|---|---|
| P | 8C010080-8C03327A | 8C010080-8C033366 |
| C | 8C03327C-8C03BD74 | 8C033368-8C03BEDC |
| D | 8C03BD80-8C04F6AC | 8C03BEE0-8C04F830 |
| PSG | 8C04F6C0-8C0E7F98 | 8C04F840-8C0E8118 |
| CSG | 8C0E7F98-8C0EF8D0 | 8C0E8118-8C0EFA50 |
| DSG, DSG32 | 8C0EF8E0-8C0FCD20 | 8C0EFA60-8C0FCEA0 |
| B | 8C0FCD20-8C235C88 | 8C0FCEA0-8C235E08 |
| B32 | 8C235CA0-8C2F90A0 | 8C235E20-8C2F9220 |
| BSG, BSG32 | 8C2F90A0-8C353160 | 8C2F9220-8C3532E0 |

Changed units in P (Rev A start; every unit up to the next changed one moves
with it):

| Unit | Original | Rev A | Size |
|---|---|---|---|
| `0129cc_game` | 8C0129CC | 8C0129CC | -8 |
| `013ae8_route` | 8C013AE8 | 8C013AE0 | +0x14 |
| `014934_unused_load` | 8C014934 | 8C014940 | +0x14 |
| `018644_file_select` | 8C018644 | 8C018664 | +4 |
| `01b19c_system_menu` | 8C01B19C | 8C01B1C0 | +0xC |
| `01fa78_hud` | 8C01FA78 | 8C01FAA8 | +8 |
| `024280_bus_input` | 8C024280 | 8C0242B8 | +0x1C |
| `02786c_bus_draw` | 8C02786C | 8C0278C0 | +0x40 |
| `02b464_grading` | 8C02B464 | 8C02B4F8 | +0x40 |
| `02c884_stop` | 8C02C884 | 8C02C958 | +0x18 |

Game code ends at 8C02FC3C (original 8C02FB50). C grows by 0x7C in
`016d2c_course_menu` and the changed units, and D by 0x24.

`tbg_reva_ram.bin` (the Ghidra dump) matches `1ST_READ.BIN` loaded at
8C010000, apart from data written at run time.

## Building

`./build.py [regular|matching] --version reva` builds Rev A (outputs in
`build/output_reva`, `build/output_matching_reva`; the matching build compares
against the Rev A SHA-1). Each change is its own flag, defined in `src/version.h` (`REV_A_FIX_` = bug fix,
`REV_A_CHANGE_` = rule or content change); `--version` only picks the defaults
(`VERSION_ORIG`, `VERSION_REVA`). Units test `#if FLAG`, never `VERSION`.
Any single flag can be overridden with `-define=FLAG=0/1` (add it to `build.py`'s
defines). `scripts/check_data_match.sh reva` checks the Rev A objects. The unit
tests cover the original only.

## Reference asm

`asm/reva/<unit>.src` holds Rev A's assembly of each unit whose code differs,
the matching reference for Rev A (the original's is `asm/matched/`). It is
generated, never edited:

```sh
./build.py matching    # the original: names and original addresses
scripts/export_asm.py --version reva path/to/1ST_READ.BIN
```

The script finds every object of the original build in the Rev A binary (the
changed units are the ones it cannot find), maps function starts through an
instruction alignment, disassembles the changed units with our names and
checks that each assembles back to Rev A's bytes, relocations resolved. Re-run
it after a rename. Run on the original binary
(`--version orig -o DIR UNIT...`) it reproduces `asm/matched/` (same bytes
and relocation symbols), which is how it was checked.

## Matching status (start list for the Rev A matching wave)

Both `./build.py matching` and `./build.py matching --version reva` match. Function addresses are Rev A; those marked ~ are
our names carried over by instruction alignment and may be off by a few
bytes. "Matches" means the unit's code equals Rev A with pointers compared by
symbol (scratch diff), not yet confirmed by a full Rev A match.

| Function / data | Rev A | Status | Notes |
|---|---|---|---|
| `GameStartSelectedCourse` | 8C01328C | matches | else arm wraps the demo if/else and stores `var_startStopIndex = 0` first |
| `GameInit` | 8C0134F0~ | matches | `var_8c226434/438` stores under `#if !REV_A_CHANGE_GAME_INIT_SKIP_UNUSED_VARS` |
| `RouteInstallLoad` | 8C0144F4 | matches | `var_routeModelIndexes = NULL; var_viewParams = NULL;` first, in that order |
| `segmentReloadTask` | 8C01455C | matches | no source change |
| `RouteInstallUnusedLoad` | 8C014940 | matches | same two stores as `RouteInstallLoad` |
| `FileSelectIsSaveValid` | 8C018824 | matches | `< 1` returns 0, then `if (days > 30) days = 30;`; the course loop is indexed (`courses_0x44[i]`, matches the original too): the pointer walk ranked 1 above `rec` |
| `SystemMenuWriteToVmu` | 8C01B290 | matches | the four run-report copies inside `if (var_gameMode == 0)`; `ProfileFileUpdateUnlocks` stays unconditional |
| `HudInstall` | 8C0201BC | matches | `var_hudMark.displayTimer_0x08 = 0;` after `laneLatch_0x38` |
| `BusInputUpdate` | 8C0246EA | matches | `(lane & 1) != 0 \|\| lane != X` at all four mirror tests |
| `drawMirror` | 8C027C00 | matches | `drawAhead`'s `TIME_OF_DAY_NIGHT` else-if arm copied verbatim |
| `BusDrawPlaceEntity` | 8C027D04 | matches | `if (speed < 0.5555556f) pitchAngle = delta; else pitchAngle = 0;` after the pitch clamp; the FR14/FR15 swap in the mirror test is a knock-on |
| `BusDrawFadeLights` | 8C0280E0 | matches | no source change (pool placement) |
| `gradeLaneUse` | 8C02BA1A | matches | Rev A block replaces the straddle check; the masked lanes compare signed: `(int)(var_prevLane & 0xf0000000) > (int)(var_laneA & 0xf0000000)` |
| `onFadeRunFailed` | 8C02C836 | matches | `days_0x00++` inside `if (var_gameMode == 0)` |
| `gradeIntersection`, `gradeFrame`, `runPhaseTask` | 8C02BBF2 .. | matches | no source change (pool placement) |
| `StopSetup` | 8C02CB8E | matches | `segments = var_currentCourseConfig->segments_0x08;` before `if (extraStopCount > 0)`; the rest of the unit differed only in pool placement |
| course_menu C | 8C037F24 (+0x7C) | matches | `MSG_SEQ_TRIAL_VERSION_01/02`, first used by the new sequence |
| course_menu D | 8C044D68 (+0x24) | matches | `init_seqTrialVersion_8c044d68` and its `init_instructorDialogs` entry under `#if`; the table is sized `INSTR_COUNT`; dialog 66 is never requested |
| grading D | 8C04C074 | matches | same bytes; the 34 changed words are its pointers into itself, moved +0x184 |
| hud, bus_input D | | matches | byte-identical to the original's |
| 0129cc_game C (+3), system_menu C (+1) | | matches | alignment padding only |

## Pending

- **Rev A unit tests.** For now the Rev A flag blocks are checked only by the
  Rev A matching build: the unit tests run the original's asm. Open question:
  archive Rev A asm for the changed functions and test both, or leave it to the
  matching build.
