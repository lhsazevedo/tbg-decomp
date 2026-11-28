# NAOMI port: decisions for review

Decisions taken in advance during the unattended run, plus the ones still open.
Each one says what was done and how to undo it.

## Taken (review)

1. **Renamed `NAOMI_CHANGE_VIB_CLEAR_IN_GAME` to `NAOMI_CHANGE_GAME_VIB_PLAYER`.**
   The flag also covers `VibStart`/`VibUpdate`, which now go through `game`'s
   pattern player, not just `VibClear`. Undo: a single sed.
2. **Kept `NAOMI_CHANGE_ARCADE_VIEW_BUTTON` and `NAOMI_CHANGE_ARCADE_BUS_CONTROLS`
   as separate flags.** They are different changes in different units: the view
   button is in `bus_camera`, the doors/announce/SFX switches are in `bus`. The
   rule is one flag per change, not one per theme. Merging them is a rename.
3. **Left the anti-tamper reading out of the names.**
   - `NAOMI_CHANGE_TRAFFIC_SPEED_OVERRIDE` and
     `NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS` both fire on flags that `title`
     sets on a failed checksum: 48 and 32 bytes.
   - They are named for what they do. The "anti-tamper" reading is an inference,
     noted in docs/naomi.md.
4. **`scene_objects`: an empty `default: break;` first in `SceneObjectsInstall`'s
   switch, inside `NAOMI_CHANGE_SCENE_OBJECT_START_PHASE`.** Without it case 0's
   `mov #124` takes r2 where NAOMI has r3; every other register matched. It is the
   only placement that matches (swept all eight); in the DC build it breaks the
   match, so it cannot be shared. Same class as the `if (0)` guesses. Undo: delete
   the three lines; the unit then misses by that one register.
5. **Named the new scene-object byte `startPhase`.** NAOMI's `SceneObjectsInstall`
   stores it into `phase_0x54`, where DC stores 0. Undo: a rename.
6. **Named `results`' NAOMI-only code for what it does:** `ResultsShowRunEndScreen`,
   `runEndScreenTask`/`Hold`/`Exit`, `var_runEndScreen`, `init_runEndScreenPhases`
   (flag `NAOMI_CHANGE_ARCADE_RUN_END_SCREEN`). What the sprite shows (game over?
   time up?) is not known; `title`'s `FUN_8c02ad5c` stays unnamed. Undo: a rename.
7. **`input`: one flag, `NAOMI_CHANGE_NO_PAD_VIB_PORT`, for both tail changes** (no
   vibration lookup, no clearing without a controller): NAOMI rewrote the same few
   lines. The auto task keeps an empty `else` (the shape that matches; the manual
   task's has no `else`). Splitting it is two `#if`s.
8. **`input`'s motor code keeps `FUN_` names; its struct is `MotorLink`** (`game`'s
   `var_8c1742d8`) and `game`'s two I/O words are `Uint16[4]` arrays, as
   `game`'s B lays them out. The code stays in `input`: the P cut at 8C023A4E is not
   4-aligned, so `game` cannot start there.
9. **Added `scripts/decode_raw.py`** (batch 6's scratchpad `decode.py`): decodes
   raw `.DATA` code in a `naomi/asm` unit into instructions, pools and labels.
   Its own-data pointer naming is a known caveat, in its docstring. Undo: delete
   the script and its line in docs/naomi.md.

10. **`sound`: `MAX_NFILES` 56.** NAOMI's `var_adxfWork` is 136 bytes, which 56
    and 57 both give. Undo: change the number.
11. **`sound`'s NAOMI-only loader is `loadSoundFile_8c0215d2`**, and the library
    functions it pairs with in `0705c0`/`09b9a4` got their SDK names
    (`ADXT_Init`, `ADXT_EntryErrFunc`, `ADXT_Create`, `ADXT_GetStat`,
    `ADXT_SetOutVol`, `ADXT_Stop`, `ADXT_StartAfs`; NAOMI-address FUN_ names
    before), from the C's relocations at the same offsets. Undo: rename.sh back.
12. **`downloadSoundBank` is `NM_STATIC`** (DC: `STATIC`): NAOMI keeps it as an
    uncalled empty function, which `static` would drop. The DC builds still
    match. Undo: back to `STATIC` (NAOMI then misses by its 4 bytes).
13. **`game`'s `bootTask` skips its `manatee.drv`/`bus.mlt` requests under
    `NAOMI_CHANGE_SOUND_LOADS_OWN_FILES`**, so DC `game` still compiles for the
    NAOMI test build. NAOMI's `game` (still asm) loads neither file.
14. **`scripts/decode_raw.py` ignores loads that pool words seem to make** (a
    pool word decoded as `mov.w` had turned real code into pool). Undo: revert
    its pool loop.

15. **`bus_input`'s cabinet code is under `NAOMI_CHANGE_ARCADE_BUS_CONTROLS`**
    (the flag that already chose `BusInputUpdateCabinet` in `bus`), gear lever
    included; its beep calls are `NAOMI_CHANGE_REVERSE_BEEP`'s and its
    `FUN_8c0242f4(1)` is `NAOMI_CHANGE_GAME_VIB_PLAYER`'s. Splitting the lever
    out is one more `#if`.
16. **Named the copies `<DC name>Cabinet`** (`BusInputUpdateCabinet_8c03bbaa`,
    was `FUN_8c03bbaa`; `applyThrottleCabinet`, `applyBrakingCabinet`,
    `applyBrakingSfxCabinet`), and `game`'s axis record `AxisRange`
    (`max_0x00`/`min_0x01`, as `FUN_8c024c26` uses them). `game`'s three axis
    functions keep `FUN_` names. The copies carry Rev A's mirror fix without
    the `REV_A_` `#if`, being NAOMI's. Undo: a rename.
17. **Lib unit `04af84`'s function is `asinf`** (was `FUN_8c04af84`; it calls
    `__in_asins`, and `applyThrottle`'s `asinf` pairs with it). Undo: rename.sh.
18. **Added `scripts/naomi_cover.py`** (batch 7's scratchpad `cover.py`, with
    `fdiff.py`'s parser folded in; same output): the per-function triage
    alignment across a whole unit. Undo: delete the script and its sentence in
    docs/naomi.md (NAOMI changes).

## Open (yours)

- **sh4objtest struct returns.** The `SpriteGetQuadSize` test passes dummy
  arguments to reach @(0,R15). Functions that would need another such
  workaround are left untested and listed below.
  - `BusInputUpdateCabinet` (`bus_input`): mocking `game`'s `FUN_8c0249e4`,
    which returns a 4-byte struct through a pointer at @(0,R15), would need the
    same dummy arguments.
- **Suite-level setup in sh4objtest.** Data that moves out of a unit forces a
  NAOMI counterpart of every test reading it; there were 10 for "DATA EMPTY".
  A suite-wide `rellocate`/string setup would remove them.
- **Rev A test suite.** None exists, so a DC test can fail under Rev A behaviour
  that NAOMI inherits (as `FileSelectIsSaveValid` did).
- **Dead-code `if (0)` guesses** in `render`, `traffic` and `bus_camera`, each
  inside its flag.
- **Inferred names to confirm:**
  - `var_relineMode` and "reverse beep";
  - the parameters of `FUN_8c0242f4`/`FUN_8c024c7e`;
  - `var_8c173cac` (checksum-fail flag) and `const_dataEmpty_8c04ef04`;
  - `njSetPvmTextureList`/`njLoadTexturePvmMemory` in lib unit 078cb8;
  - `pdGetPeripheral` for lib unit 073374's `FUN_8c073870` (`input` calls it as
    DC calls the SDK's).
- **`stop` blocked:** one R10/R11 swap in `StopSetup` (`&var_currentCourseConfig`
  ranks above `totalSegments`: priori 7 each, profit 2 vs 1). Batch 6 also tried
  loop forms (`for`, increment and init order, `while (n)`), a schedule pointer
  local and a split clock store; none moves it. WIP patch:
  scratchpad `stop_wip.patch` (not in the repo).
- **`passenger` blocked:** everything matches but `stopSceneTask`'s callee-saved
  registers. Its four changes are clear (no clock catch-up after a stop, the
  stop BGM tracks, `skipStopTask` playing the BGM, practice always skipping the
  stop scene). NAOMI ranks `&var_runState` 5th where ours ranks it 1st: only
  `runClock_0x18++` in place of `= runClock_0x18 + 1` (three statements) gets
  that, and the DC build needs the `+ 1` form, so it would be a shape shim. Even
  then the constant 5 and `&RenderQueueDraw` tie (priori 5, profit -1) and the
  sort puts 5 first. Not committed; WIP in scratchpad `passenger_wip.patch`.
- **`drive_msg` blocked: NAOMI built `drive_msg` and `grading` as one object.**
  Its `DriveMsgDraw` `bsr`s and tail-calls (`bra`) NAOMI-only functions that sit
  after `grading`'s first function, `adjustPoints`, so the two DC sources were
  one translation unit (an `#include`, or merged). The content itself looks
  flaggable (by `scripts/fdiff`-style alignment, raw `.DATA` left undecoded):
  - same: `drawMsgGlyphRow`, `armCooldowns`, `GradeRunComplete`,
    `enterDriveEnd`, `GradeOnFadePracticeEnd`; within a few instructions:
    `knockBackPlayer`, `handleBump`, `gradeWallHit`, `gradeOffCourseSevere`,
    `gradeOffCourse`, `gradeSignals`, `gradeLaneUse`, `onFadeStopEnded`,
    `driveEndFadeTask`;
  - changed: `DriveMsgDraw` (+10 insns: a blinking message), `adjustPoints`
    (114 -> 133), `gradeIntersection` (128 of 186 aligned), `gradeFrame` (298 of
    387), `runPhaseTask` (320 of 397), `GradeInstall` (62 of 110);
    `onFadeRunFailed` not found (raw?);
  - NAOMI-only: 8C042C86/C94/CF4/CFC (a blink timer and flag: reset to 60,
    draw a quad for 15 of 27 frames, set, get), 8C044042, 8C044058, 8C044114.
  How should one NAOMI object build from two shared sources: a NAOMI-only C
  file that `#include`s both (naomi/src, or build.py units made of several
  sources)? Then the port is ordinary flag work.

- **`hud` triaged, not ported (size): flaggable.** `showMark`, `drawTimeDigits`,
  `drawHud` and `HudInstall` are unchanged; `updateTask` gains a call to the
  NAOMI-only 8C036AEE after each `showMark` and, before its draw, stores
  `(Uint8)markAudioCue_0x3b8` (when nonzero) to `var_relinePoint` and passes it
  to another new function. `var_relinePoint` is `hud`'s, the B word between
  `var_hudState` and `var_tachoNeedleVerts` (so `HudMark` moves to 8C242E14),
  plus four new B words after. New: 22 functions (8C036578-8C036DC0, about
  950 instructions: sprite/polygon overlays run from two phase tables,
  `init_8c063488`/`init_8c0634a0`, and five vertex tables in D, `const_8c0565a8`
  in C), calling NAOMI-only code in `game`, `route` and `drive_msg`. No decision
  needed; it is the next batch's first unit.

## Log

- Batch 5 (asset_queues, vm_select, file_select, bus): done, commits
  88059d57..3ffa1d5f. stop deferred.
- Batch 6: scene_objects built from C (`NAOMI_CHANGE_SCENE_OBJECT_START_PHASE`).
- Batch 6: results built from C (`NAOMI_CHANGE_ARCADE_RUN_END_SCREEN`, reused `NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT`).
- Batch 6: input built from C (five flags; see table).
- Batch 6: passenger and stop blocked on register allocation, sound not attempted (see Open).
- Batch 7: sound built from C (four flags; batch 6's "rewrite" was a new loader and two stubbed functions).
- Batch 7: bus_input built from C (`NAOMI_CHANGE_ARCADE_BUS_CONTROLS`, reused `NAOMI_CHANGE_REVERSE_BEEP` and `NAOMI_CHANGE_GAME_VIB_PLAYER`); `BusInputUpdateCabinet` untested (struct return).
- Batch 7: drive_msg blocked: one object for `drive_msg` and `grading` (see Open).
- Batch 7: hud triaged (flaggable, see Open), not ported for size.
