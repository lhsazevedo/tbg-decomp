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
19. **`var_relinePoint` is `HudState.relinePoint_0x3c`.** NAOMI's `updateTask`
    stores it off `var_hudState`'s base register, which SHC does only within one
    object. `bus_init`'s C, archive and NAOMI test, and the `naomi/asm` users
    (`025bb4`, `drive_msg`, as `var_hudState+H'3C`) follow. The store is
    `NAOMI_CHANGE_RELINE_BUS`'s. Undo: a separate `int` after `var_hudState`
    in `hud.h` (B order keeps it there) and the renames back.
20. **`hud`: three new flags.** `NAOMI_FIX_HUD_PANEL_SCREEN_EDGE` (data),
    `NAOMI_CHANGE_SEGMENT_START_CARDS` (`025bb4`'s entry points, their two
    tasks) and `NAOMI_CHANGE_HUD_OVERLAY` (the first-segment task and its
    helpers, with `updateTask`'s two calls into it). The late-points drain and
    the on-time sign run inside the overlay task, so they share its flag.
    Splitting them is more `#if`s. Names for what the code does
    (`HudInstallOverlay_8c036d0e`, `phaseDoors`/`Announce`/`Lane`,
    `phaseSprite<N>`, `drawArrows`, `drawOnTime`, `drainLatePoints`, `blinkLamp`,
    `HudOverlayState`); the cards and `globals`' sprite sheet `var_8c1d8d8c`
    keep `FUN_`/`var_` names, as do `game`'s lamp/drain functions. Undo: rename.
21. **`updateTask`: `if ((cue = ...) != 0)`, `signalMarkId = 0` first (shared
    code).** Both DC builds compile to the same object either way (checked
    against orig and Rev A); NAOMI's extra calls make `cue` and `sig` tie for
    R8, and only this form gives NAOMI's ranking and schedule (found with the
    matching study's forcing oracle). One source for all three builds, no
    `#if`, so I read it as the better reconstruction, not a shim; it is at the
    edge of the rule, so check it. Undo: the old two statements; `hud` then
    misses by that block's registers (back to `naomi/asm`).
22. **`hud`'s render callbacks take `int arg`** (`DrawFn`), copying it to a
    local `overlay` whose address the prompt helper takes. With a pointer
    parameter three phases (`phaseAnnounce`, `phaseLane`, `drawArrows`) pick
    other scratch registers; in `phaseLane` the copy follows the two flag
    locals. `drawArrows` keeps `SpriteDraw` in a local function pointer, a guess
    at the shape (it orders the prologue's loads), inside the flag. Undo:
    pointer parameters; those three then miss.
23. **Renamed `naomi/asm` symbols for `hud`'s C:** `route`'s `var_8c1a7578` ->
    `var_currentCourseConfig_8c18ad18` (its place before `var_route`, and
    `hud` reads `timeOfDay_0x04` and `ukn_0x0c` through it), `globals`'
    `var_8c1d8c88` -> `var_markTexlist_8c1bc418`, and folded `busState`'s
    and `runState`'s field labels (`var_8c1d84a8` etc., `var_8c244f94`,
    `var_8c244fa0`) into `alias+H'n` in their importers. Undo: rename.sh back.

24. **`passenger`: `runClock_0x18++` and a dead draw in `stopSceneTask` (shared
    code).** NAOMI ranks `&var_runState` 5th, which needs `++` in place of
    `= runClock_0x18 + 1` (three statements). With `++` alone the DC builds
    and NAOMI each miss by one tie (constant 5 over `&RenderQueueDraw` in r8);
    the forcing oracle's single flips that fix all three are the same two
    (`&RenderQueueDraw` +1, constant 5 -1). `if (0) { RenderQueueDraw(..); }`
    after the frame's three draws gives the +1: orig, Rev A and NAOMI all
    match from one source, no `#if`. It is a dead-code guess outside a flag
    (the call is a guess), the edge of the rule: check it. Undo: the `+ 1`
    form, drop the `if (0)`; `passenger` then goes back to `naomi/asm`.
25. **`PassengerStopSceneInit`'s skip is `NAOMI_CHANGE_RELINE_BUS`'s.** NAOMI
    tests `var_relineMode != 1` where DC tests practice mode and its rules
    (batch 6's WIP had read it as practice mode: the build missed by that
    one pointer). The skip belongs to reline mode 1, so it shares the reline
    flag. A flag of its own is one more `#if` name.
26. **`passenger`'s flag names** (batch 6's WIP): `NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP`
    (`setCountUpStep` and case 5's catch-up arm gone), `NAOMI_CHANGE_STOP_BGM_ADX`,
    `NAOMI_CHANGE_SKIP_STOP_PLAYS_BGM`. Undo: a rename.

## Open (yours)

- **sh4objtest struct returns.** The `SpriteGetQuadSize` test passes dummy
  arguments to reach @(0,R15). Functions that would need another such
  workaround are left untested and listed below.
  - `BusInputUpdateCabinet` (`bus_input`): mocking `game`'s `FUN_8c0249e4`,
    which returns a 4-byte struct through a pointer at @(0,R15), would need the
    same dummy arguments.
- **Left untested: `passenger`'s Ome BGM case** (`stopSceneTask`'s end and
  `skipStopTask`): NAOMI's Ome arm sets no track, so the call passes whatever
  r5 holds; nothing real to assert.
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
- **`stop` blocked:** one R10/R11 swap in `StopSetup` (NAOMI keeps
  `totalSegments` in R11, `&var_currentCourseConfig` in R10; ours the other
  way: priori 7 each, profit 2 vs 1). Batch 9 ran the forcing oracle on it
  (NAOMI reference): the single changes that match are `totalSegments` +1,
  `extraStopCount`, `activeStopCount` or the `segmentHasStop[pick]` CSE temp
  -1, or constant 44 -1. Forcing the same items on DC: every one breaks Rev A
  but the 44 one, and 44 counts only as weight-4 loop occurrences, so no
  source gives it -1. So no shared form keeps both DC objects; NAOMI may have
  respelled a shared line (unknowable), which would need an `#if` around
  shared code. Tried and negative: chained `activeStopCount = totalSegments = 0`
  (both orders), initialisers in the declarations, `while (extraStopCount)`,
  `extraStopCount = extraStopCount - 1`, merged pick `if`s, plus batch 6's
  loop forms. WIP: scratchpad `stop_wip_b9.patch` (not in the repo).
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

- **`attract` triaged, not ported (size): flaggable.** Both DC functions are
  kept with changes:
  - `demoLoadTask` also calls `AsqFreeQueues` after `syFree`;
  - `AttractStart` cycles 2 demos (DC 10), calls `njGarbageTexture(var_tex,
    0xc00)` before the queues, and inits them with `AsqInitQueues(3, 0, 0, 1)`
    (DC `(1, 0, 0, 0)`).
  New: 22 functions (8C02817C-8C028CE4, about 1230 instructions) with 16 C and
  11 D objects and two B words (`var_8c1d9094`, the demo bus camera flag of
  `NAOMI_CHANGE_DEMO_BUS_CAMERA`, and `var_8c1d9098`). They call `title`'s
  `TitleStart` and `FUN_8c02bcdc`, `cinematic`'s `CinematicStartTour`,
  `message_box`'s scrolling textbox (`NAOMI_CHANGE_SCROLLING_MESSAGE_BOX`),
  `replay_menu`, and NAOMI-only code in `game`, `stop` (8C04471A) and
  `049b60` (8C0499C4). `AttractStart`'s demo table is NAOMI's own
  (`init_8c061f2c`). The last raw
  block (8 bytes at 8C028BC8, an unreachable epilogue after a tail jump) is
  decoded. No decision needed; port it whole next batch.
- **`title` triaged: rewrite.** NAOMI's `title` is the arcade front end: 99
  functions, about 6430 instructions (DC: 2, about 650), with the export
  warning text, "FreePlay", name entry (`name_entry.bin`/`.pvr`), the course
  map (`all_map_*`), `course.bin`/`.pvr`, and the title, menu and practice
  assets in C.
  - `titleTask` (555 instructions): 36 align, all in `FUN_8c028e04` (281);
    replaced.
  - `TitleStart` (97): spread over five functions, at most 27 in
    `FUN_8c02ad5c` (57, the one `results` calls with 1); replaced.
  So it goes to `naomi/src/`, which is not set up. Its 26-byte raw block
  (8C0297DA, an unreferenced function) is decoded.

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
- Batch 8: hud built from C (`NAOMI_CHANGE_HUD_OVERLAY`, `NAOMI_CHANGE_SEGMENT_START_CARDS`, `NAOMI_FIX_HUD_PANEL_SCREEN_EDGE`, reused `NAOMI_CHANGE_RELINE_BUS`).
- Batch 8: attract triaged (flaggable, see Open), not ported for size.
- Batch 8: title triaged: a rewrite (see Open).
- Batch 9: passenger built from C (three flags, reused `NAOMI_CHANGE_RELINE_BUS`; see Taken 24 for its shared-code form).
- Batch 9: stop still blocked (oracle result under Open).
