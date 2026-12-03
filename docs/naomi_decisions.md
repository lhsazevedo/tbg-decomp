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
   time up?) is not known; `title`'s `FUN_8c02ad5c` stayed unnamed (now `TitleShowStopMap`, Taken 73). Undo: a rename.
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
    NAOMI test build. NAOMI's `game` loads neither file.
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

27. **`attract`: three flags.** `NAOMI_CHANGE_ATTRACT_DEMOS` (the table and
    the count of 2), `NAOMI_CHANGE_DEMO_QUEUES` (`njGarbageTexture`, the
    queue sizes, `AsqFreeQueues` in the load task: one loading change), and
    `NAOMI_CHANGE_ATTRACT_GUIDE` (the overlay and its asset requests). Merging
    or splitting them is a rename or more `#if`s.
28. **`var_8c1d9094` is one 16-byte object, `AttractOverlay`**
    (`busCamera_0x00`, `res_0x04`). NAOMI's code reaches the resource group
    as `var_8c1d9094+4` off the same base register; the bootstrap's
    `var_8c1d9098` was a label inside it, folded into `var_8c1d9094+H'4` in
    `025bb4`. `bus` reads `.busCamera_0x00`. Undo: two variables; the asset
    request and phase functions then miss.
29. **`attract`'s guide texts are one array, `init_guideTexts_8c061fdc[6]`**
    (the bootstrap labelled each element); the array index is what puts each
    text's load before the call's. Strings: `MSG_ATTRACT_GUIDE_01..06` in
    `strings_ja_jp.sjis.h` (placeholders in `strings_en_us.h`).
30. **`game`'s `FUN_8c024294` takes `Uint32`.** With `int`, `guideMode`'s
    constant 1 is not kept in R12 (the call argument heads its chain); an
    unsigned parameter, or an unsigned `var_gameStarted_8c1d9128`, both match. The
    parameter was picked. Undo: `int`; `guideMode` then misses.
31. **`tourMode`: a dead `if (0) { state->exit_0x28 = 1; }` after the call**
    (inside the flag, a guess at `guideMode`'s checks). The oracle gives
    `state` +1 priori as the whole difference. Undo: delete it; `tourMode`
    then keeps `state` in the frame.
32. **`FUN_8c0280f8`: an empty `NM_STATIC` function** after `AttractStart`,
    unreferenced (`rts; nop`, raw data in the bootstrap). Undo: delete it;
    the build then shifts by 4 bytes.
33. **Names:** `AttractRequestAssets_8c02817c`, `AttractClearBusCamera_8c0281ba`,
    `AttractInstallGuide_8c028bd0`, `guideTask`, `tourMode`/`guideMode`,
    `tourWaitPhase`/`tourFadePhase`, `guidePhase0`..`11`, `startExit`,
    `nextPhase`, `AttractGuideState` (its `frozen_0x08` stops the demo's
    tasks); `init_demoModes_8c06202c` (1 guide, 0 tour). `game`'s, `title`'s
    and `049b60`'s callees keep `FUN_`/`var_` names; `stop`'s `FUN_8c04471a`
    became `StopDrawMarker_8c02cd92` with `stop`'s port (Taken 49).
    `var_8c1d8d60` is declared `int` (only its first word is read; the object
    is 44 bytes in `globals`). Undo: rename.sh.
34. **Added `src/049b60.h`** for the NAOMI-only asm unit's `FUN_8c0499c4`
    (no DC header exists; the no-local-extern rule needs one). Undo: move the
    declaration elsewhere.
35. **`attract`'s archive ends its C one byte earlier** (the bootstrap gave
    the last string's 4-byte pad to `attract`; the C object is 0x15F, and
    `title`'s C is 4-aligned either way).

36. **DC `globals`' matching build compiles its C** (`asm/decompiled/1ba1c8_globals.src`
    moved to `asm/matched/`). The C already matched the asm (dcdiff: B identical;
    orig and Rev A still match). NAOMI needs it: a unit's matching build takes
    `asm/decompiled` while it exists, for every version. Undo: `git mv` it back
    (NAOMI's `globals` then goes back to `naomi/asm`).
37. **`NAOMI_CHANGE_ARCADE_LOADING_SCREEN`**: NAOMI's `globals` has no
    `var_loadingResourceGroup` (12 bytes missing between `var_trafficModels` and
    `var_messageTextBoxes`), and nothing in `naomi/asm` reads it; `route`'s NAOMI-only
    code draws `load_arcade.pvr`/`.bin` instead. `globals`' definition and
    declaration, `game`'s three requests and `route`'s nine uses are under the flag
    (`game` and `route` are still asm in NAOMI, so the test build needs the guards;
    their replacements come with the ports). Undo: drop the `#if`s; then
    `globals` misses by 12 bytes of B.
38. **`var_8c1d8d60` is `ArcadeSettings`** (`freePlay_0x00`, `field_0x04[10]`): the
    object is 44 bytes and only its first word is read. `int [11]` changes
    `attract`'s register choice in `tourWaitPhase`; the struct does not. The name
    is a guess. Undo: rename (or back to `int` with a 40-byte neighbour).
    Superseded: both objects are one `CreditInfo` (Taken 80).
39. **`globals.h`: `var_relineMode` moved before `attract`'s two variables**, the
    order of NAOMI's B (SHC lays B out in first-declaration order). No DC effect.

40. **The three `naomi/asm` units after `input` renamed to what they are.**
    `023be8_game` -> `023be8` (NAOMI's own: the arcade I/O; no DC function in it
    but a 37-instruction fragment of `pauseUpdate`'s), `024eec_route` ->
    `024eec_game` (DC `game`: `GameSoftResetTask`..`GameExit` by name, its
    strings), `025bb4` -> `025bb4_route` (DC `route`: `s_reline_bus.dat`, the
    course tables, and `unused_load`'s function). Their D and B were recut
    (`route`'s D from `init_8c058ae4` and its B from `var_currentCourseConfig`
    moved out of `024eec`; C was already cut right). Undo: `git mv` back and
    `scripts/move_data.py` the blocks back.
41. **Added `src/023be8.h`** with `023be8`'s declarations, moved from
    `0129cc_game.h` (its NAOMI blocks); the nine C files that call them include
    it. The flags keep their names (`NAOMI_CHANGE_GAME_VIB_PLAYER`,
    `NAOMI_CHANGE_DATA_EMPTY_IN_GAME`, `NAOMI_CHANGE_FORTY_FIVE_IN_GAME`), though
    the code is `023be8`'s, not `game`'s (see Open). Undo: move them back.
42. **`hud`'s `FUN_8c02507c` is `GameEnterDrive_8c01306e`** (NAOMI's copy: 178
    of 209 instructions align): renamed in `naomi/asm`, `hud`'s C, archive and
    NAOMI tests; `route.h`'s declaration is gone. Undo: rename back.
43. **One flag, `NAOMI_CHANGE_ARCADE_COURSES`, for `route`'s course data and
    the schedule choice** in `requestCourseAssets`: the `schedules_0x68` it
    indexes lives in that data. Undo: split it in two.
44. **For review, shared data retyped:** DC's type-2 scene rows `init_8c040eb8`
    and `init_8c040f18` are `Rec_ssib` (DC: `Rec_ssii`), the type NAOMI's rows
    take (`NAOMI_CHANGE_SCENE_OBJECT_START_PHASE` adds their fifth byte). The DC
    bytes are identical, and NAOMI shares the rows. Undo: retype them back and
    give NAOMI its own arms.
45. **Shape guesses inside the flags** (each matches; none is proven):
    `segmentReloadTask`'s no-op `(int)` in
    `[(int)(var_prevStopSegment_8c22870c + 1)]` (without it SHC folds the `+ 1`
    into the load); `drawLoadingDots`/`drawLoadingTimer` use the global
    directly, no local pointer; `drawLoadingDemo` reads `var_8c1d8d20` through
    a local `ArcadeStatus *` cast (retyping the global breaks `attract`'s
    `guideMode`; now a `CreditData *`, Taken 80). Undo: rewrite them.
46. **For review: `drawLoadingScreen` has no prototype**, so `unusedLoadTask`
    calls it without the argument, as NAOMI does (r4 is whatever it held; its
    test does not assert it). Undo: give it a prototype and pass an argument
    (NAOMI passes none).
47. **Inferred names:** `OperatorSettings` (`023be8`'s settings, returned by
    copy from `FUN_8c0249be`), `LoadingScreen`, `QuadSheet`;
    `RouteFreeQuadSheet`, `RouteRequestQuadSheet`, `RouteRequestLoadingScreen`,
    `loadingHoldDone`, `drawLoadingTimer`, `drawLoadingDots`, `drawLoadingDemo`,
    `drawLoadingRoute`, `endLoadingScreen`, `startLoadingScreen`,
    `drawLoadingScreen`; and `FUN_8c024012`'s comment ("unpacks the entries
    registered with it", an inference). Added `src/0275ac.h` for the NAOMI-only
    asm unit's `FUN_8c027660`. Undo: rename.

48. **SHIM, accepted by the owner as an interim step: `StopSetup`'s dead
    `if (0) { totalSegments = 1; }`** after the `extraStopCount` statement,
    inside `NAOMI_CHANGE_NO_EVENT_STOPS`. It stands in for an unknown NAOMI
    edit. The extra reference to `totalSegments` breaks a priority tie (7 vs
    7) between `totalSegments` and `&var_currentCourseConfig` for R10/R11, so
    NAOMI's assignment wins (`totalSegments` in R11). The alternative was a
    duplicate `StopSetup` under the flag. Tracked under Open. Undo: delete the
    four lines; `stop` then misses by that one register swap (back to
    `naomi/asm`, or the duplicate).
49. **`StopDrawMarker_8c02cd92` is public in every build** (was `drawStopMarker`,
    and `FUN_8c04471a` in NAOMI): NAOMI's `attract` calls it. On DC nothing else
    does, so it is in `check_private_decls.py`'s `KEEP_PUBLIC`. Superseded the
    first form, public only under `NAOMI_CHANGE_ATTRACT_GUIDE`, which switched
    linkage per target. Undo: rename back and make it `STATIC` with a NAOMI
    `#if` on the definition.

50. **`game`'s catch-all `NAOMI_CHANGE_ARCADE_SYSTEM` split by what each call
    does** (names marked * are inferred from the asm):
    - `GameInit`'s first and last `023be8` calls, and `GameMain`'s per-frame
      `049b60`/`023be8` calls -> `NAOMI_CHANGE_ARCADE_IO`* (JVS I/O: board
      check, switches, outputs; TEST jumps to a BIOS vector);
    - `GameMain`'s `FUN_8c024ba0` while `var_midiHandles[0]` is set ->
      `NAOMI_CHANGE_COIN_CREDITS`* (copies the credit state into
      `var_8c1d8d20`, chimes on a coin or a service credit);
    - `GameMain`'s `FUN_8c0249b2() < 3` -> `FUN_8c023d34()` after the tasks ->
      `NAOMI_CHANGE_MOTOR_STATUS`, reused: it steps the motor link whose status
      checks that flag added to `input`;
    - `GameInit`'s `njRandomSeed(FUN_8c048f4c())` ->
      `NAOMI_CHANGE_BOOT_RANDOM_SEED` (the seed's source is unidentified);
    - `GameInit`'s `title` `FUN_8c02a2ce` -> `NAOMI_CHANGE_COURSE_VARIANTS`*;
    - `bootTask`'s `title` `TitleLoadPromptTexture_8c02b8a4` -> `NAOMI_CHANGE_TITLE_ROM_TEXTURE`
      (cartridge ROM entry 15 into a 256x256 texture).
    The declarations moved under the same flags. Undo: one flag again.
51. **`var_8c173cb4` is `void *`** (NAOMI-only, under
    `NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS`; it is `title`'s 36-byte
    checksum buffer), and `GameInit` stores `NULL` into it. A zero stored to a
    pointer gets its own register copy: the dead `mov r12,r2` that blocked
    `game` (Decided). The DC builds do not see it. Undo: back to `int`;
    `GameInit` then misses by that instruction.
52. **Dead-code guess: `GameMain`'s unused `char[0xe0]`**, inside
    `NAOMI_CHANGE_ARCADE_IO`. NAOMI's `GameMain` reserves 0xE0 bytes of frame
    that nothing touches; removed debug code is the likely source. Undo: delete
    it; the frame then shrinks by 0xE0.
53. **`game`'s archive ends its C 3 bytes earlier** (the last string's pad, as
    `attract`'s Taken 35), and gained labels the bootstrap had folded into its
    neighbours: `init_pauseDimQuad` inside `init_renderTexlist`'s block and the
    four pause words inside `var_renderTexname`'s. NAOMI keeps `pauseUpdate`'s
    data though `NAOMI_CHANGE_NO_PAUSE` drops the function. Undo: `git mv` it
    back.
54. **Names from `game`'s calls:** library members `njSetFogColor` (8C09647C)
    and `njSetFogTable` (8C096498; the "identical stubs" under Status listed
    both addresses), `njSetCheapShadowMode`, `njSetTextureMemorySize`,
    `njInitVertexBuffer`, `njSetBorderColor`, `syCblCheckCable`,
    `gdFsGetSysHn`, `gdFsGetDrvStat`, `gdFsReqDrvStat`, `gdFsEntryErrFuncAll`;
    `grading`'s `FUN_8c043cba` is `GradeInstall_8c02c46a`. The WIP's
    `FUN_8c026b54` declaration in `route.h` was dropped: it is
    `RouteRequestLoadingScreen`. Undo: rename.sh back.

55. **SHIM, accepted as an interim step (as the owner accepted Taken 48 for
    `StopSetup`): `runPhaseTask`'s dead `if (0) { var_laneB_8c228678 = i; }`**
    in case 2's equal-lane branch, after the `laneFlags_0x70` store, inside
    `NAOMI_CHANGE_ARCADE_RUN_END_SCREEN`. It stands in for an unknown NAOMI
    reference to `&var_laneB`: laneA's and laneB's address constants tie
    (priority 2, profit -5) in SHC's unstable sort, and NAOMI has laneB first.
    Tracked under Open. Undo: delete the four lines; `grading` then misses by
    that register swap.
56. **For review: `gradeIntersection`'s two `junctionLatch_0x50` tests are
    written `if (x & 0xf000000)` / `if (!(x & 0xf000000))`** (were `!= 0` /
    `== 0`), in shared code. DC's output is the same either way; NAOMI's code
    needs the truth-value form, so it is taken as the original spelling (a
    reconstruction). Undo: back to the comparisons; NAOMI then misses there.
57. **`grading`'s flags, one per behaviour:** `NAOMI_CHANGE_ARCADE_PENALTIES`
    (the deltas and the glyph rows that print them), `NAOMI_CHANGE_LATE_DRAIN`
    (the drain and the late blink), `NAOMI_CHANGE_FIRST_SEGMENT_FREE` and
    `NAOMI_CHANGE_LOST_POINTS_TALLY` (`adjustPoints`' two changes, split),
    `NAOMI_CHANGE_BUMP_COOLDOWN`, `NAOMI_CHANGE_NO_BLOCKING_PENALTIES` (both
    `INSTR_BLOCK_INTERSECTION` sources), `NAOMI_CHANGE_ANNOUNCE_RULE_ALWAYS`,
    and `driveMsgDraw`'s two, `NAOMI_CHANGE_RUN_PASSED_SPRITE` and
    `NAOMI_CHANGE_DRIVE_MSG_QUAD_ATTR`. Undo: merge or rename (one sed each).
58. **Reused flags in `grading`:** `NAOMI_CHANGE_GAME_VIB_PLAYER` (the
    vibration patterns), `NAOMI_CHANGE_ARCADE_BUS_CONTROLS` (full throttle on
    the pedal axis), `NAOMI_CHANGE_SEGMENT_REFUND_SETTING` (the instruction
    bonus is the same setting), `NAOMI_CHANGE_ARCADE_RUN_END_SCREEN` (the run
    end and `runPhaseTask` taking its `Task`), `NAOMI_CHANGE_RELINE_BUS` (the
    off-course reline) and `NAOMI_CHANGE_NO_PAD_VIB_PORT` (the unconditional
    vibration stop). `023be8.h`'s `FUN_8c0246ea`/`FUN_8c0249ac` are declared
    under every flag that calls them. Undo: give each its own flag.
59. **`FADE_NO_CALLBACK` moved from `022464_render.c` to `022464_render.h`**,
    next to `var_fadeCompleteCallback`: `runPhaseTask` stores and tests it.
    Undo: move it back and spell `-1` in `grading`.
60. **For review: `ResultsShowRunEndScreen` has no prototype** (`()`):
    `runPhaseTask` passes it a 0 that it ignores, and `driveEndFadeTask` calls
    it without one; NAOMI's code does both. Undo: `(void)` and drop the
    argument; `runPhaseTask` then misses by the `mov #0,r4`.
61. **`grading`'s macros:** `PENALTY(dc, arcade)` picks a delta by
    `NAOMI_CHANGE_ARCADE_PENALTIES`, so each call site keeps one line;
    `FULL_THROTTLE()` is the pad's R or the pedal axis. Undo: an `#if` at each
    site.
62. **Shape choices inside the flags** (each matches; for review):
    - `runPhaseTask`'s vibration stop is `if (port != -1) { } pdVibMxStop(port);`
      (cases 4 and 7): NAOMI keeps the compare without a branch, and an
      if/else with the call in both arms tail-merges and moves `runState`'s
      load out of the loop's registers;
    - case 3's out-of-points arm repeats case 2's block, as NAOMI's code
      repeats its stores; its `runPhase_0x00 = 4` is written twice: the
      second store is folded away but needed for the register choice.
    Undo: delete; `runPhaseTask` then misses.
63. **Names in `grading` (inferred from the code):** `GradeDrawLateBlink_8c042c94`
    (was `FUN_8c042c94`; `hud` calls it), `resetLateBlink_8c042c86`,
    `setLateBlink_8c042cf4`, `isLateBlinkOn_8c042cfc`, `clearLateBlink_8c042d02`
    (a label inside the raw block), `var_lateBlinkOn_8c245028`,
    `var_lateBlinkTimer_8c24502c`; `GradeRestoreReline_8c044042` (was
    `FUN_8c044042`; `game` calls it), `saveReline_8c044058`,
    `onFadeReline_8c044114`, `RelineSave`, `var_relineSave_8c245070`; and the
    comments on `023be8`'s `FUN_8c0246ea` (a tally of its own) and
    `FUN_8c0249ac` (the points a late drain takes). Undo: rename.
64. **`naomi/src` C is name-checked from the NAOMI matching build.**
    `check_naming.py` and `check_private_decls.py` give a `naomi/src` unit the
    `src/` rules (`@unit` tag, public/private names, header `naomi/src/<name>.h`,
    no local externs, no private declarations in headers) from its object in
    `build/output_matching_naomi`, NAOMI's only non-test build. Gaps: a unit
    is checked only once that build compiles it from C (its in-progress C is
    in the test build alone, where `UNIT_TESTING` exports every `STATIC`);
    `MATCHING` exports an `NM_STATIC` function, so one would be named as
    public (none needs it yet); and the C and its archive are never in one
    build, so they are not name-cross-checked (the tests run both under the
    same names). Undo: revert the two scripts.
65. **`0275ac` is `quad_sprite`** (`QuadSprite`): `QuadSpriteDraw_8c027660`
    (was `FUN_8c027660`), `QuadSpriteDrawPadded_8c0275ac` (was `FUN_8c0275ac`;
    only `title` calls it, with a padding of -10), the types
    `QuadSpriteEntry` (an entry of the sheet's `.bin`) and `QuadSpritePadded`
    (its argument), all inferred from the code. The header is under
    `NAOMI_CHANGE_QUAD_SPRITE_SHEETS` (was `NAOMI_CHANGE_ARCADE_LOADING_SCREEN`)
    and the sheet is `Uint32 *` (was `void *`), as `SpriteGetQuadSize` has it.
    Two shapes the match needs (measured): the UV sets through a local
    `Float (*)[4]`, and the quad filled x1, x2, y1, y2, u1, u2, v1, v2.
    Undo: rename.
66. **`0474b0` is `cart`** (`Cart`): `CartSetOffsetFlag_8c0474b0`,
    `CartWriteRam_8c0474c4`, `CartReadDecrypted_8c047508` (were `FUN_`),
    `var_offsetFlag_8c252658` (STATIC: only the unit reads it). "Protection
    chip", "RAM" and "decrypted" are inferences (MAME's 315-5881 model; `title`
    writes a block and reads its checksum buffer back). `CartSetOffsetFlag` is
    public: nothing calls it, and SHC drops it when `static` (measured); once
    the unit builds from C it needs `KEEP_PUBLIC`. The unit stays in
    `naomi/asm` (Open). Undo: rename.
67. **`049b60` is `coin`** (`Coin`): `CoinInit_8c049b60`,
    `pulseCounters_8c049b7e` (STATIC: only `CoinUpdate` calls it, by `bsr`),
    `CoinUpdate_8c049bf0`, `CoinSave_8c049cec` (were `FUN_`), and the STATIC
    B `var_counterPulses_8c2535e4`, `var_coinBits_8c2535f4`,
    `var_coinBits2_8c2535f8`, `var_clockFrame_8c2535fc`; all inferred from the
    code. `FUN_8c0499c4` was declared in `049b60.h` but is `0475c4`'s: moved to
    `0475c4.h` (`route` and `attract` include it instead). New minimal headers
    `naomi/src/049d8c.h` and `naomi/src/04b1ac.h` (a library-side unit) for
    the symbols `coin` calls. Undo: rename, move back.
68. **`049d8c` is `jvs`** (`Jvs`), the JVS I/O boards; game code, no library
    member: one object (`bsr`s connect all 17 functions), calling `0475c4`'s
    link functions, with a D table of `04b1ac`'s reply handlers (which read
    its B). Functions (were `FUN_`): `parseReplies_8c049d8c`,
    `JvsRecordSentPollFirst_8c049e02`, `recordSent_8c049e52`,
    `acceptReply_8c049eb8`, `checkReply_8c049f98`, `readCoins_8c04a034`,
    `readServiceBits_8c04a188`, `JvsPoll_8c04a200`, `JvsPollSync_8c04a27a`,
    `buildDualRequest_8c04a2ee`, `JvsPollDual_8c04a3b0`,
    `JvsPollDualSync_8c04a45c`, `JvsSetPollBoard_8c04a504`,
    `waitTwoVSyncs_8c04a50a`, `assignAddresses_8c04a534`,
    `identifyBoard_8c04a608`, `JvsInit_8c04a960`
    (`JvsRecordSentPollFirst` and `JvsPollDual` are uncalled, so public);
    D `init_replyHandlers_8c0701b8`; B `var_boardCount_8c253600`,
    `var_pollBoard_8c253604`, `var_boards_8c253608`, `var_replies_8c254adc`,
    `var_replyOffsets_8c2588dc`, `var_badReplies_8c2604dc`,
    `var_parseErrors_8c2604e0`, `var_statusErrors_8c2604e4`,
    `var_reportErrors_8c2608c4`, `var_pollCmdsLen_8c260ca4`,
    `var_pollCmds_8c260d20`, `var_queuedLen_8c261100`, `var_queued_8c26117c`,
    `var_sentCmds_8c26155c`, `var_coinCounts_8c261d1c`,
    `var_coinResetting_8c261f0c`, `var_newCoins_8c2620fc`,
    `var_replyLen_8c262100`, `var_dualRequest_8c262104`; types `JvsBoard`,
    `JvsFrame`, `JvsCursor`. The commands and features are the JVS
    protocol's; the frame header's fields are inferred. The B aliases
    `var_8c25895c` and `var_8c258960` are `var_replyOffsets_8c2588dc[0][32]`
    and `[0][33]` (folded, `023be8.src` too). The B layout needs every B
    symbol declared in the header in address order (dcdiff: B matches); the
    10 only `jvs` uses will need `KEEP_PUBLIC` once it builds from C.
    `0475c4.h` and `04b1ac.h` declare what it calls; `023be8.h`'s
    `FUN_8c0246ea` comment named `var_8c253600` for its tally, which is
    `var_8c174350`. Undo: rename.
69. **`023be8` is `cabinet`** (`Cabinet`), the arcade cabinet: 57 functions
    (were `FUN_`), named from what they do; `CabinetMarkWarningShown_8c024996` and
    `CabinetShouldShowWarning_8c0249a0` (set and test `CabinetSettings.field_0x04`, which a
    failed `0475c4` check at boot clears) stay partly named. Public: what
    other units call, `title`'s asm included (`CabinetMotorSend`,
    `CabinetClearMacFiles`, the texture pair, the rankings, ...). Data:
    `var_8c173d56`, `var_8c174162`, `var_8c174168`..`var_8c1742d6` and
    `var_8c1742dc`/`var_8c1742e0` were addresses inside
    `var_switches_8c173d4e[2]` (`CabinetSwitches`), `var_outputs_8c174160`
    (`CabinetOutputs`), `var_settings_8c174164` (`CabinetSettings`, the 0x174
    bytes the backup holds) and `var_motorLink_8c1742d8`: folded, in `input`
    and its archive too. Types: `OperatorSettings`' bytes are
    `segmentRefund_0x04`, `motorType_0x05`, `lateDrain_0x06`; `AxisRange`'s
    third byte is `center_0x02`; `MotorLink`'s `ready_0x00`, `sent_0x09`; new
    `CabinetVolumes`, `CabinetPlayCounts`, `CabinetPlayTimes`,
    `CabinetRankEntry`, `CabinetTexture`, `SystemSettings` (`0475c4`'s
    `FUN_8c048f02`). `input`'s `FUN_8c023b84` takes the status the phase table
    passes. Header: `023be8.h` -> `023be8_cabinet.h`, ungated (the flags stay
    on the callers); every B symbol before `var_motorLink` is declared in it
    in address order (dcdiff: B matches), and the five only `cabinet` uses
    will need `KEEP_PUBLIC` once it builds from C. `CabinetGetSwitches` takes
    `int mask` and compares it unsigned (callers built with a `Uint32`
    parameter differ: `attract`'s `0x80` becomes `1 + 127`);
    `CabinetApplyVolume` takes `Uint32` (with `int`, `attract`'s `guideMode`
    differs). Shapes the match needs (measured): a `Uint8 *` to
    `JvsBoard.players_0x94` for the switch feature bytes (`checkBoard`,
    `readReplies`; as `jvs`' `readServiceBits`), a local `Uint8 *` to
    `var_8c252661` in `showIoError`, `void *` task states copied to a typed
    local, `continue` in `CabinetLoadMacFiles`' loop, named `AxisRange` and
    `CabinetVolumes` members, an `if` for `CabinetShouldShowWarning_8c0249a0`'s result.
    `0475c4.h` and the new `028ce4_title.h` declare what it calls;
    `init_8c058a04` (24 unreferenced bytes before `title`'s `init_8c058a1c`)
    gets a label. Undo: rename.
70. **`028ce4` is `title`** (`Title`, the same ShortUnit as DC's `title`:
    the names it keeps from DC, `TitleStart_8c015fd6` and the resource
    groups, are `Title` names, and `check_naming.py` checks a ShortUnit per
    unit, so the two cannot collide). Library check (`cmp_lib.py` against
    every R10.1 NAOMI library member): no function scores above 0.70 except
    `rowShown` (`rts; mov #1,r0`, 1.00 against any such stub), against 0.91+
    for the library members found in `jvs`/`coin`/`04b1ac`: game code.
    Functions so far (were `FUN_`): `rowSlideOut_8c028ce4`,
    `rowSlideIn_8c028d60`, `rowShown_8c028e00`, `drawRows_8c028e04`,
    `scrollBackground_8c029080`, `drawLabels_8c0290b8`,
    `drawBackground_8c029148`, `rankingSlideOut_8c02920c`,
    `rankingShown_8c0292d0`, `rankingSlideIn_8c029334`,
    `rankingFadeIn_8c029398`, `rankingTask_8c0293dc`, `initRanking_8c029448`,
    `showRanking_8c0294e4`, `filterName_8c02951e`, `finishNameEntry_8c02959c`,
    `drawName_8c0295f0`, `drawTimer_8c0296fc`, `wheelStop_8c0297da` (the
    bootstrap's raw block: `wheelStep` reaches it by `bra`),
    `stepFrames_8c0297f4`, `wheelStart_8c029818`, `wheelStep_8c029868`,
    `setupLetter_8c029920`, `wheelScrollLeft_8c029966`,
    `wheelScrollRight_8c0299de`, `wheelIdle_8c029a56`,
    `wheelSettle_8c029b72`, `drawWheel_8c029c02`, `drawFrame_8c029c1a`,
    `nameEntryFadeOut_8c029caa` (all `STATIC`: only the unit calls them); D
    `init_rowFilters_8c062034`, `init_rankingModes_8c062044`,
    `init_letterX_8c062054`, `init_wheelModes_8c062078`; B
    `var_rankingSheet_8c1d912c` (a `QuadSheet`; `var_8c1d9134` was its
    `data_0x08`, folded). Types `RankingScreen`, `NameEntry`, `NameInput`,
    `WheelThresholds` and `ScreenMotion` (a 0x20-byte block the screens
    embed: `RankingScreen` at 0x14 and 0x34, `NameEntry` at 0x18, 0x38 and
    0x58; the code addresses it through its own base; `Motion` is taken by
    the SDK). The name entry: a wheel of 31 letters turned by the steering
    past `WheelThresholds`, 8 or 16 frames a letter, a blinking slot and a
    seconds timer. All inferred from the code. `CabinetRankEntry.name_0x01` is read as `Sint8` (NAOMI
    sign-extends the letters; -1 ends a name). Shapes the match needs
    (measured): an `int` row x converted at each use, `NJS_POINT2` label
    positions, `if ((v += d) > max)` in `scrollBackground`, an `else if`
    chain in `filterName`, a typed local for the task state in
    `showRanking`, `break` out of `drawName`'s loop, the `blink` pointer
    declared before `input` and `digits` before the positions (stack
    order), `if`/`else if` in `stepFrames`, `WheelThresholds` as a struct
    (`[1]` of a `Uint8 *` makes a pointer), a `switch` and a `dx` local in
    the scrolls, `NJS_POINT2I` frame positions, separate pad stores in
    `setupLetter`. `TitleStart_8c015fd6` has an empty stub at the end of the
    C until it is decompiled (the tests mock it in both objects). Undo:
    rename.
71. **`title`'s name entry modes and course layouts** (were `FUN_`):
    `nameEntryConfirm_8c029d40`, `nameEntryInput_8c029e5c`,
    `nameEntryFadeIn_8c02a02a`, `nameEntryLoading_8c02a070`,
    `nameEntryTask_8c02a0cc`, `initNameEntry_8c02a138`,
    `showNameEntry_8c02a260`, `queueCourseMacFiles_8c02a2da` (`STATIC`),
    and `TitleResetCourseVariants_8c02a2ce` (`GameInit` calls it; declared in
    `028ce4_title.h`, no longer in `015ab8_title.h`). D
    `init_nameEntryModes_8c06208c`, `init_nameEntryTextures_8c0620a0`; B
    `var_courseVariants_8c1d9138` (a `CourseVariants`: the layout word, then
    the last course; `var_8c1d913c` was its `course_0x04`, folded).
    `NameInput` is 12 bytes (`count_0x00`, three letters, `accelHeld_0x07`,
    `brakeHeld_0x08`; `NameEntry` is 0xc4), `WheelThresholds`' last two
    bytes are the pedals' (80% of their range; the steering's are the centre
    plus and minus 5%). `nameEntryInput` passes the right threshold to
    `stepFrames` for both directions (NAOMI's). The layout bytes are
    hand-packed in one `Uint32` (masks and `+= 0x100`; 8-bit bitfields
    compile to byte accesses, measured), low to high courses 1, 0, 2, 3.
    Shapes the match needs (measured): a `Uint32 next` and a `Uint32 *`
    to the word in `queueCourseMacFiles` (the last course stored through the
    global), a typed local in `showNameEntry`, an `if`/`else` under an
    `if (!RouteGetLatch())` in `nameEntryLoading`, the pointer locals'
    order in `initNameEntry` (wheel, timer, input, thresholds), and
    `filterName(&entry->input_0xb8)` rather than the `input` local. The
    flag `NAOMI_CHANGE_COURSE_VARIANTS` keeps its name (see Open).
    Undo: rename.
72. **`title`'s course intro, first part** (were `FUN_`, all `STATIC`):
    `freeGroup_8c02a490`, `requestMap_8c02a4a8`, `drawMap_8c02a4e6`,
    `introLoading_8c02a588`, `drawIntro0_8c02a678`, `intro0_8c02a732`.
    Type `CourseIntro` (a `ResourceGroup`, then `kind_0x0c`, `mode_0x10`,
    `blink_0x14`, `timer_0x18`, `mapY_0x20`); "intro" is inferred from the
    timers, the prompt and the map (the sprites are not seen). Shapes the
    match needs (measured): `course >= 2 ? 1 : 0` in `drawMap` (the bare
    comparison picks r0 for `MOVT`; `drawIntro0` matches with it), a float
    negation `-(float) mapY + 144.0f`. Undo: rename.
73. **`title`'s stop map** (were `FUN_`; Taken 72's intro names renamed):
    `CourseIntro` is `StopMap`, `introLoading`/`drawIntro0`/`intro0` are
    `stopMapLoading`/`drawStopMapStart`/`stopMapStart`; new:
    `drawStopMapReached_8c02a7a4`, `stopMapReached_8c02a934`,
    `drawStopMapCleared_8c02a984`, `stopMapCleared_8c02aad4`,
    `stopMapFadeOut_8c02ab1e`, `stopMapTask_8c02ab44`,
    `initStopMap_8c02ad18` (all `STATIC`) and the public
    `TitleShowStopMap_8c02ad5c` (was `FUN_8c02ad5c`, declared in
    `015ab8_title.h`; now in `028ce4_title.h`, which `results` and
    `grading` include). D: `init_stopMapOverlays_8c0620a8`,
    `init_stopMap{Start,Reached,Cleared}Modes_8c0620{b0,bc,c8}`,
    `init_stopMapModes_8c0620d4`. Why "stops": kinds 1 and 2 draw sprite
    pairs counted up per stop (Shinjuku's names from 47 and marks from 24,
    23 stops; Wangan's from 33 and 17, 16 stops) linked by sprites from 1,
    and the count is `var_prevStopSegment`'s; kind 0 draws stop 0's pair.
    Kind 1 follows `results`' run-end screen and ranks
    `var_prevStopSegment - 1` stops, kind 2 follows an arcade run's last
    stop (`grading`) and ranks `var_prevStopSegment`; both then
    `showNameEntry`. Kind 0 starts the course
    (`GameStartCourse(base + layout)`, bases 12/9/0/3 for courses 0-3).
    While `var_tampered_8c173ca8` is 1, kinds 1 and 2 `syMalloc(0x1400)` and drop
    it, one time in seven (`rand`). Shapes the match needs (measured):
    `if (!var_isFading) return 1; return 0;` in `stopMapFadeOut` (`return
    !var_isFading` moves `MOVT` out of the delay slot), a `StopMap *` local
    in `TitleShowStopMap`. Undo: rename.
74. **`title`'s course select, first part** (were `FUN_`, all `STATIC`):
    `freeCourseSheet_8c02adce`, `requestCourseSheet_8c02ae10`,
    `confirmCourse_8c02aeb0`, `scaleQuadUvs_8c02aeec`,
    `drawHeader_8c02af1e`, `drawCourseSelect_8c02af8c`; types `CourseSheet`
    (`course.pvr` and its `course.bin`, the shape of `route`'s
    `LoadingScreen`) and `CourseSelect` (0x7c, the state `TitleStart`'s
    task frees with `freeCourseSheet`). Why "course select": its task ends
    by queueing `course_0x14`'s cart files and `TitleShowStopMap(0)`, and
    `confirmCourse` ends it on a 480-frame timer, the accelerator past 80%
    of its range or start. `drawHeader` draws the cart's file 12
    (`CabinetTexture` at 0x38) in two halves across the top; what it shows
    is not known. The shape the match needs (measured): in
    `drawCourseSelect`, a `sheet` local for the first two draws and the
    first two loops, `select->sheet_0x00.data_0x00` for the rest (the
    original reuses the register). Undo: rename.
75. **`title`'s course select cursor** (were `FUN_`, `STATIC`):
    `moveCursor_8c02b0e8` and `drawCursor_8c02b2ec`; type `CourseCursor`
    (`CourseSelect`'s 0x14-0x2b: course, sprite 8's frame, direction,
    frame count, mode, blink). `moveCursor` slides sprite 8 a twelfth of
    the way to the next (direction 0) or previous (1) panel each frame,
    then steps the course and sets mode 3; both shade the panels with
    half-black polygons (192x128), `drawCursor` all but the course's.
    Shapes the match needs (measured): in `moveCursor`, the
    `SpriteGetQuadSize(sheet, 1)` result goes to an unused
    `QuadSpriteSize` declared first (the original keeps its return slot;
    a bare call drops it), and the previous panel's step is multiplied by
    `1.0f` (the original's `FMUL`s by 1.0); in `drawCursor`, `continue`
    for the course's own panel (the loop then tests first).
    `#include "014f54_sprite.h"` for `QuadSpriteSize`. Undo: rename.
76. **`title`'s course select modes** (were `FUN_`/`init_`, `STATIC`):
    `steerCursor_8c02b404`, `drawTimer_8c02b480`,
    `courseSelectFadeOut_8c02b510`, `courseSelectInput_8c02b5c8`,
    `courseSelectFadeIn_8c02b61c`, `courseSelectLoading_8c02b674`; D
    `init_cursorOverlays_8c0620e0` (by `moving_0x04`: `drawCursor`,
    `moveCursor`) and `init_courseSelectModes_8c0620e8`; types
    `CourseSelectMode`, `CursorOverlay`. `CourseCursor`'s fields renamed
    from what `steerCursor` shows: `anim_0x04` is `moving_0x04` (also sprite
    8's frame), `mode_0x10` is `cooldown_0x10` (3 frames after each move,
    counted down before the steering is read). The steering past
    `steerRight_0x30`/`steerLeft_0x2c` moves the cursor with MIDI 22.
    `drawTimer_8c02b480` shares a name stem with the name entry's
    `drawTimer_8c0296fc`; the address tells them apart. Undo: rename.
77. **`title`'s course select task and the coin prompts** (were `FUN_`/
    `init_`/`var_`): `courseSelectTask_8c02b6a4`,
    `initCourseSelect_8c02b720`, `drawFreePlay_8c02bbfc`,
    `drawCoinPlay_8c02bcce` (`STATIC`); public, moved from
    `015ab8_title.h`'s NAOMI blocks to `028ce4_title.h` (`route` and
    `attract` now include it): `TitleShowCourseSelect_8c02b7ba` (after
    `cabinet`'s motor setup), `TitleLoadPromptTexture_8c02b8a4` (cart file
    15), `TitleDrawPrompt_8c02b8d4` (sprite 3 with no credit, the cart
    texture on coin status 1, PRESS START (sprites 17 and 18) and the start
    lamp on status 2 or after `var_gameStarted_8c1d9128`), `TitleDrawCredits_8c02baec`
    (sprite 4, the count, and the coins toward the next as "a/b", sprite
    15 the slash) and `TitleDrawCoinStatus_8c02bcdc`; D
    `init_digitSprites_8c0620f8`, `init_coinStatusDraws_8c062160` (by free
    play); B `var_promptTexture_8c1d9140` (a `CabinetTexture`; its
    `list_0x38` alias `var_8c1d9178` folded) and `var_promptTexData_8c1d9180`.
    `var_loadingStarted_8c1d90a4` and `var_gameStarted_8c1d9128` are now defined in C (still
    unnamed, declared in `015ab8_title.h`). `initCourseSelect` sets the
    steering thresholds at 5% of the range around the centre and the
    accelerator's at 80%, the timer to 480 frames and the course to 1.
    Shapes the match needs (measured): an `NJS_TEXLIST *` then an
    `NJS_TEXNAME *` local in `TitleLoadPromptTexture`; in `drawFreePlay`,
    `menu` assigned after the prints and the timer read into a local for
    the lamp; an `if` setting a local 0/1 for the table index. Undo:
    rename.

78. **`title`'s state machine and `TitleStart`** (were `FUN_`/`init_`/
    `var_`): `setStateByCredit_8c02bcf4`, the 19 handlers of
    `init_titleStates_8c062168` (`titleLoading_8c02bd74`,
    `exportWarning_8c02bdf4`, `first`/`second`/`thirdLogoFadeIn`/`Shown`/
    `FadeOut` (8C02BEAC-8C02C06C; sprites 1, 5, 0, unidentified),
    `titleFadeIn_8c02c0b8`, `busSlide_8c02c134`, `flagReveal_8c02c1ac`,
    `titleFadeInDirect_8c02c220`, `pressStart_8c02c320`,
    `startPressed_8c02c450`, `startPressedFadeOut_8c02c4ce`,
    `timeOut_8c02c580`), `acceptStart_8c02c290`, `freePlayStart_8c02c668`,
    `titleTask_8c02c690` (`STATIC`). The state names follow DC's
    `TITLE_STATE`s where NAOMI kept them. B: `var_menuState_8c1bc7a8` is
    defined in C, DC's `MenuState` (NAOMI's 0x80 bytes are DC's with
    `NAOMI_CHANGE_MENU_STATE_WORD_0X78`, and every field `title` touches
    sits where DC has it); its aliases `var_8c1d90b4`..`var_8c1d9108` are
    folded (`+H'n` in the `.src`). `acceptStart` sets `naomiField_0x78` to 1
    and `TitleStart` clears it. Renamed and moved to `028ce4_title.h`:
    `var_loadingStarted_8c1d90a4` (the start switch on the demo's loading
    screen), `var_gameStarted_8c1d9128` (start took a game, at the title or
    in the attract). Shapes the match needs (measured): `else` around the
    `state = 2` in `titleLoading`; nested `if`s in `freePlayStart`; a float
    then an int local for `pressStart`'s random roll; the global rather
    than a `menu` pointer in `startPressedFadeOut`/`timeOut`. Undo: rename.
79. **`coin` and `jvs` build from C**, their statement shapes taken from a
    reconstruction of the SDK sources (`nlacred.c`, `nlajamma.c`) that
    compiles to the ROM's bytes; names kept (the `nla*` rename is still
    yours). Types: the chute counts are `Uint32` (`CoinUpdate`'s arrays,
    `JvsPoll*`'s and `FUN_8c04b554`'s `coins`, `0475c4`'s `FUN_8c049ad4`/
    `FUN_8c049ada`); the SDK passes `unsigned int` arrays to `int *`
    parameters, and a cast at the call breaks the match. `JvsBoard`'s
    `players_0x94`/`switches_0x95`/`switchBytes_0x96` are one array,
    `switchInfo_0x94[3]` (as the SDK's; `cabinet` follows). Shapes:
    `CoinSave` reads the DMA status into a local; `readServiceBits` nests its
    tests and reads the bytes before the players; `JvsPoll` repeats the send
    in its early return; `identifyBoard` stores the revisions in `else`
    arms; `JvsInit` keeps the SDK's unused `char[256]` (its 276-byte frame)
    and points at `&var_replies_8c254adc[i][0]`. `JvsRecordSentPollFirst`,
    `JvsPollDual` and the ten B symbols only `jvs` uses are `KEEP_PUBLIC`.
    Undo: move the archives back.
80. **`var_8c1d8d20` and `var_8c1d8d60` are one `var_creditInfo_8c1d8d20`**,
    `CreditInfo` (108 bytes, in `0475c4.h`): libam's `NLA_CREDIT_INFO`, which
    `nlaGetCreditData` (`FUN_8c04988c`) fills and `CabinetStart` clears.
    `player_0x00[4]` of `CreditData` (`credit`, `remain`: coins toward the
    next credit, `baseRate`, `status`: 2 enough to start), `coinFlag_0x40`
    (1 free play), `chuteType_0x44`, `chute_0x48`, `sequence_0x4c[8]`. The
    fields are `int`, not the SDK's `unsigned int`: `attract` compares the
    counts signed (`CMP/GT`). `title`'s words 0/1 are player 0's credit and
    remain (`RankingScreen`'s `credit_0x80`/`remain_0x7c`). `drawLoadingDemo`
    keeps a local `CreditData *` (direct access is 12 bytes shorter). The
    `.src` archives read free play as `_var_creditInfo_8c1d8d20+H'40`. Undo:
    split the struct back into the two globals.
    Superseded: the counts are the SDK's `Uint32` (Taken 101).
81. **`04b1ac` split along its source files** (Decided 2026-11-30):
    `04b1ac` keeps `FUN_8c04b1ac` alone (not libjamma); `04b1e4` is
    `nlajfunc.c` (8C04B1E4-8C04B554: its 16 reply handlers, `jammaResetFunc`
    first, then the 2-byte pad); `04b554` is `nlajmold.c` (`FUN_8c04b554`,
    `FUN_8c04b798`). `init_replyHandlers_8c0701b8` (`nlaJAMMAAckFunctionTable`)
    moved from `jvs`' C (and its archived `.src`) into `04b1e4.src`; `jvs`
    reaches it through `naomi/src/04b1e4.h`. `04b1ac.h` became `04b554.h`
    (what `coin`/`jvs` call); the handlers' declarations are gone (only the
    table uses them). `build/lnk_naomi.sub`: `_rnext`/`_errno` moved from
    right after the game to after `04b554` (data-only, so their place was
    only pinned by D/B; `_rnext` must follow the table in D, nothing between
    has D or B). `parseReplies`' test seeds the table entries it uses. Undo:
    concatenate the three `.src` back, the table back into `jvs.c` as
    `STATIC`, and the two library inputs back after `@INPUTS@`.
82. **The SDK library units are `@library`, with the SDK's names** (Decided
    2026-11-30, option (a)). `coin`, `jvs`, `cart` (`.c`; `cart`'s `.src`
    too), `0475c4`, `04b1e4` and `04b554` (`.src`) carry `@library` in place
    of `@unit`; `check_naming.py` exempts such a unit's symbols from every
    naming rule (the header and extern checks still apply); AGENTS.md says
    so. 103 symbols renamed, visibility unchanged: `coin` 8 (`nlacred.c`:
    `nlaVblankFunction`, `meterCount`, ...), `jvs` 36 (`nlajamma.c`, the
    ROM-only ones as the reconstruction names them: `nlaJAMMAReadNoWait`,
    `nlaJAMMAReadDoubleNoWait`, `nlaJAMMAAckBytes`, `addcmd`), `04b1e4` 16
    (`nlajfunc.c`'s handlers by their table slots, and
    `nlaJAMMAAckFunctionTable`), `04b554` 2, `cart` 4 (`nlasec.h`'s
    `nlaPFSBAccessBank`/`DecodeRequest`/`DecodeRead`, same signatures;
    `nlaPFSBBank` from `nlasec.lib`), `0475c4` 37: the c04c1537 table, the
    `nlajmold.c` names (`nlaOldJAMMAAccess`, `nlaInput6149`, the 6149 ports,
    `nlaOldJAMMAIOID`), 12 functions whose code is `libam.lib` `nlam.obj`'s
    (`nlaGetTestModeCount`, `nlaJumpTestMode` by its boot-table slot 68,
    `nlaGetSerialID`, `nlaReadROM`, the user backup/EEPROM four, ...), and
    three close to it with the header's signature and neighbours
    (`nlaInitSystem`, `nlaGetCreditSound`, `nlaCheckCreditEnough`). The other
    `0475c4` symbols keep their placeholders (no SDK evidence), among them
    `FUN_8c048f4c`, `FUN_8c048f02`, `FUN_8c0487f8`, `FUN_8c049870` (one of
    the three one-`JMP` user-backup functions) and `var_8c252661`
    (`nlaInput6149[5]`, left unfolded). Types (`JvsBoard`, `CreditInfo`,
    ...) keep our names. 23 test files renamed. Undo: reverse the rename
    table (this commit's diff) and restore the `@unit` tags.

83. **`0475c4` is one object, libam's `nlam`; started in C** (8C0475C4-8C047F20,
    37 functions, 31 match). Map: `libam.lib` (a later build) has `nla422`,
    `nlaintt`, `nlam`, `nlamv` and `nlasrvdt`; its `nlam` is one 14 KB object
    whose P ends with the same four functions as the ROM's
    (`nlaGetCoinMeterCount`..`nlaUpdateCreditData`). The ROM's 0475c4 calls
    itself by `bsr` across its range (`FUN_8c047bb8` to `FUN_8c048b1c`,
    `FUN_8c0495be` to `FUN_8c048c74`..`FUN_8c049568`) and its B is one
    block: one object. Its D starts with `nlamv`'s data (0x3c0 bytes, the
    later member's layout: `nlamVersionInfo`, then `nlamVersions`, 25
    `{float, char[32]}` entries naming `nlam`'s source files); not split
    off: nothing in the ROM reads it (the later `nlaVersionInfo` does), so a
    library pull would have dropped it. Kept in `0475c4.c` under the SDK's
    names. Data moved: `init_8c06fbac` (0x60c bytes of SH4 code,
    `FUN_8c04b1ac` copies and runs it; its only referrer, nothing between
    has D) to `04b1ac.src`; `var_8c252661` folded into `nlaInput6149[16]`
    (`cabinet`'s C, archive and two tests read `nlaInput6149[5]`);
    `var_8c252708`/`70c`/`710` folded into `var_8c2526e4[0x200]` (+0x24,
    +0x28, +0x2c). Four raw blocks decoded to functions, each reached by a
    tail `bra`: `FUN_8c0476f8`, `FUN_8c0478ec`, `FUN_8c047926`,
    `FUN_8c047d40`. No new names: these are static in the later build too
    (its `nlaUpdateUserBackup`/`nlaUpdateUserBackupPart` jump to them).
    `0475c4.h` declares the unit's first B symbols in address order. Types:
    `SystemBackup`, `UserBackupHeader`, `EepromRecord`, `UserEepromHeader`.
    Shapes: the CRC's polynomial in a local; the byte copies take `void *`
    or a struct pointer and copy through a local; the EEPROM functions keep
    the two records in pointer locals; the image clear is `for (i = 0; i <
    0x80; i++)`; the checks read each CRC into a `Uint16` local.
    `FUN_8c048a20` and `FUN_8c048b1c` are empty in C until decompiled (the
    tests mock them). Tests: 25 files; the 10 functions that touch the
    backup RAM (`FUN_8c04761a`, `FUN_8c047678`, `FUN_8c04778c`,
    `FUN_8c04785a`, `FUN_8c047890`, `FUN_8c0478be`, `FUN_8c0478ec`,
    `FUN_8c047926`, `FUN_8c0479e2`, `FUN_8c0479f8`) are untested (0xa0200000,
    see the sh4objtest entry under Open). Undo: drop the `.c`, the tests and
    the group; move `init_8c06fbac` back; unfold the two aliases.
84. **`0475c4` up to 8C048C32 in C** (37 functions, 31 match). Six raw
    blocks decoded to eleven functions (`decode.py`, labels added); the ROM
    calls none of them from outside the blocks (`FUN_8c0489e2` not at all),
    but the exported ones are `libam.lib` `nlam.obj`'s exports at the same
    place in the same order, so they take its names:
    `nlaLoadBootServiceDebug` (after `nlaLoadBootService`),
    `nlaGetBootFuncitonAddress` (sic), `nlaJumpMultiGame`,
    `nlaLoadProgramMultiSlave` (after `nlaJumpGameTestMode`), `nlaROMTypeSet`
    (before `nlaReadROM`), `nlaCheckWaitROMDMA` and `nlaGetROMCRC` (the CRC's
    two statics between them, as in the library), `nlaVersionInfo`
    (8C048C2C: returns `nlamVersions[0].version`, so Taken 83's "nothing in
    the ROM reads it" is wrong; `.src` labels `_nlamVersionInfo`/
    `_nlamVersions` in D, its pool entry is now `_nlamVersions`). Renamed by
    the same evidence: `FUN_8c047f20` `nlaLoadBootService`, `FUN_8c047fa2`
    `nlaCredirServiceModeChange` (sic), `FUN_8c047fe0` `nlaCreditProcess`,
    `FUN_8c048114` `nlaROMWaitInit`, `FUN_8c0482c8` `nlaReadROMDMA`
    (`nlaGetROMCRC` calls it as the library's does). The library's statics
    at the same boot-table slots (0x10, 0x14, 0x1c, 0x20, 0x28, 0x2c) keep
    `FUN_`. Types: `var_8c2528fc` is `Uint32 *` (the boot table),
    `var_8c252900` `Uint32` (the ROM type bits), the Maple DMA pointers
    `Uint32 *`, `var_8c253354` `Uint32[63]` (one word used, the 252 bytes
    kept), `var_8c253458` `char` (sign-extended). New `naomi/src/0a75f4.h`
    declares the Maple driver's `kdGetDevice`, `kdGetStatus` and
    `mpdrv_setcmd` (six arguments, two on the stack). Shapes that matched:
    the `+ 0xa0000000` thunks keep the address in a `Uint32` local and the
    function pointer in another; `nlaGetTestModeCount` has no `return` (the
    boot ROM's r0 is the count); the plain thunks returning a value
    `return func()`; the hardware registers through `volatile` pointers;
    a `#pragma inline` copy helper (`copyBoot`) for the boot service copy;
    the frame's pointer writes `*p++` from `&frame[0]`; `i <<= 2` in
    `nlaGetBootFuncitonAddress`; `&var_8c253459[0]`; the Maple frame code
    as macros (`MAPLE_BEGIN`/`MAPLE_PUT`/`MAPLE_SEND`, `& 0xff` before the
    `<< 24`). Tests: 27 files; untested (hardware: 0xac018000, 0xa0060000,
    0x0c01f200, 0xa05f7xxx, 0xa05f6cxx, 0xffa000xx): `nlaLoadBootService`,
    `nlaLoadBootServiceDebug`, `nlaGetSerialID`, `nlaROMWaitInit`,
    `nlaGetROMDMAStatus`, `nlaReadROM`, `nlaReadROMDMA`,
    `nlaCheckWaitROMDMA`, `FUN_8c048492`, `FUN_8c0487f8`; `nlaROMTypeSet`
    only its refusals. Undo: revert the commit.

85. **`0475c4`'s code all in C** (8C048C32 to the end: 53 functions, 49
    match). Raw blocks decoded (`decode.py`) to twelve functions, labelled
    and exported; their pool words and three older ones relocated
    (`_var_8c252678`, `_FUN_8c04761a`, `_FUN_8c047678`, `_FUN_8c04799c`,
    `_FUN_8c047dda`, `_nlaTestMode`). Batch 1's `LAB_8c047708`/`LAB_8c047710`
    were 4 and 6 bytes off: now `LAB_8c047704`/`LAB_8c04770a`. Names, all
    `libam.lib` `nlam.obj` exports with the same code (or the same callees)
    next to the same neighbours: `nlaCreditConfForce` (`FUN_8c048de6`),
    `nlaSetSystemFlagForce` (`FUN_8c048eb6`), `nlaGetSystemFlag`
    (`FUN_8c048f02`), `nlaCheckReleaseBootROM` (decoded, after
    `nlaGetSystemFlag` as in the library), `nlaGetTotalTime`
    (`FUN_8c048f4c`: `**`, what `GameInit` and `title` seed `rand` with),
    `nlaInitSystemBoot` (`FUN_8c0495be`, what `nlaInitSystem` and
    `nlaInitSystemNoBoot` tail-call with `(flag.Country, 1)`),
    `nlaInitSystemNoBoot` (`FUN_8c0496ea`), `nlaGetBootFlag`
    (`FUN_8c049706`), `nlaGetBackupData`, `nlaBackupSystemDataClear`,
    `nlaBackupClear`, `nlaUpdateUserBackupPart`, `nlaCheckUserBackupArea`
    (`FUN_8c049870`), `nlaCheckUserEEPROMArea`, `nlaPutLED` (the library's
    calls a static with the same body), `nlaGetCreditConf`,
    `nlaGetCreditDataP`, `nlaChangeCreditSequence`, `nlaInTestMode`,
    `nlaExitTestMode`. The statics between them keep `FUN_`. B: two aliases
    folded (`var_8c2529c8` = `var_8c252964` + 0x64, the coin meters;
    `var_8c252a98` = `var_8c252a58` + 0x40, the sequence counts). Types:
    `SystemSettings` gets NLA_SYSTEM_FLAG's last three fields; `CreditConf`
    (NLA_CREDIT_CONF), `CreditWork` (the boot ROM credit service's 0xdc
    bytes: per-player sequence and credit, the coin meters, a 16-entry sound
    ring), `BackupCredit` (NLA_BACKUP_CREDIT), `PlayerCredit`
    (`var_8c252a40`, five 4-byte records); `var_8c252908` is `Uint8` (the
    DIP switches), `var_8c252684` `Uint32 *`. The boot ROM thunks take the
    arguments their callers pass (`nlaInitCreditData(conf, work, backup,
    status)`, `nlaCreditProcess`'s six, ...). New in `0a75f4.h`:
    `kdSetHandler`. Shapes that matched: a constant-bound index loop where
    the ROM walks pointers with an end pointer and no guard
    (`nlaOldJAMMAIOID`, `nlaInput6149`, the credit packing); `int i` against
    a `sizeof` bound for the unsigned `cmp/hs` counters (`FUN_8c04954c`,
    `FUN_8c049568`); the frame builders as `p = top = frame`, the length in
    a local `n = (p - top) / 4 + 1` and `frame` passed to `mpdrv_setcmd`;
    `ret = f(); return ret;` against a tail call; the max-credit table as an
    initialized local (`const_8c057fac` is its template, the C global
    dropped); `src = data; src += 4` before the copies. Tests: 42 files;
    untested (hardware: 0xa05f7418, 0xa01ffd00, 0x0c01f130, 0xa0200000,
    0xa05f7068, 0xa0710000): `FUN_8c048f08`, `nlaInitSystemBoot`,
    `nlaInitSystem`, `nlaGetBackupData`, `nlaBackupSystemDataClear`,
    `nlaBackupClear`, `nlaInitUserBackup`, `nlaUpdateUserBackup`,
    `nlaCheckCreditEnough`, `nlaPutLED`, `nlaUpdateTotalTime`. Undo: revert
    the commit.
86. **`0475c4`'s misses, a pass with the tools** (112 of 127 match; still
    built from asm). `FUN_8c0489e2` matches: the wait loop reads
    `var_8c253450` plainly, not through a `volatile` cast (SHC holds a
    plain global's address in a register and still reloads the value each
    pass, as the ROM does; a `volatile` access is no allocator candidate),
    and copies through a `src` local; `NM_STATIC`, since nothing calls it
    and the matching build dropped the `static` one. Closer:
    `nlaLoadBootService` 16 -> 8 (`v &= 0x0fff0000;` on its own line),
    `nlaCheckCreditEnough` 55 -> 18 (a `coin` pointer set in each arm, the
    common chute's two zeros chained). The rest are under Open with what was
    measured. Tools: the permuter and the forcing oracle run on NAOMI units
    (`naomi_wip/matching`, `fleet2/oracle/m`: `paths.py` maps a NAOMI-only
    unit to its own `naomi/asm` file, `fndiff.py` takes an exported label
    without `_8c` as a function start, the permuter links `naomi/`);
    `DC_SDK` must be `fleet2/oracle/fk` (R10.1's compiler in 1.55J's
    layout). Undo: revert the commit.
87. **`cabinet`'s misses, a pass with the tools** (49 of 57 match; still
    built from asm). Now matching: `CabinetClearMacFiles` (the `file`
    pointer set before the count's store), `CabinetVibStart` (nested `if`s),
    `CabinetVibStep` (the `pattern == 6` early return as a wrapping `if`),
    `motorSetupStep` (a `Uint8` model letter, not `char`, and an
    `AxisRange *steering` local in cases 3 and 4: NAOMI's shared stack
    slot), `CabinetRecordPlay` (one `Uint32 next` for the three overflow
    tests; the play count stores `next`, the others re-add), and
    `compareStage`/`compareScore` (the comparators are one table,
    `init_compares_8c0588b8[3]`, called as `[1]`/`[2]`, which loads the
    address into r0; `compareScore` reads the run's score first). The
    comparators and `CabinetRankInsert` now take the keys as an `int *`,
    `RankKeys` is gone, and `CabinetRankInsert`'s keys are an `int[10]`
    whose last four are unused (marked): NAOMI's frame. Closer:
    `CabinetRankInsert` 182 -> 151, `readReplies` 83 -> 55, `CabinetGetAxis`
    21 -> 9 (see Open). fndiff still lists `compareStage`/`compareScore` at 2
    lines: the archive has their dead tail `rts; nop` as `.DATA.L
    H'0009000B`, the same bytes. Undo: revert the commit.

88. **`title`'s misses, a pass with the tools** (92 of 100 match; still
    built from asm). Now matching: `drawCursor` (an unused `QuadSpriteSize
    size`, marked, as `moveCursor` declares: NAOMI's extra frame word),
    `rankingShown` (`rows` set inside the timer's `if`), `wheelSettle`
    (`if (first != 26) {..; return;} break;` for the guard), `freeGroup` and
    `requestMap` (they take the `StopMap *`, whose first member is the
    group: the parameter's frame slot), `setStateByCredit` (no `menu`
    local), `wheelIdle` (the dimmed arm first, ending in its draw and
    `continue`: the `bra` loop entry, nothing hoisted; `alpha - 127`
    inline, no `dim`). Closer: `stopMapLoading` 7 -> 2 (`TitleStart`'s
    `int *stored` and `for (i = 0, sum = 0;`), `TitleDrawCredits` 103 -> 77
    (no `menu` local). The `drawCursor`/`wheelIdle` tests lost their
    per-object stack addresses. The data layout switch waits for the
    last eight (see Open).
89. **Flags named for `game` renamed for `cabinet` (023be8), whose code they
    use:** `NAOMI_CHANGE_GAME_VIB_PLAYER` -> `NAOMI_CHANGE_CABINET_VIB_PLAYER`,
    `NAOMI_CHANGE_DATA_EMPTY_IN_GAME` -> `NAOMI_CHANGE_DATA_EMPTY_IN_CABINET`,
    `NAOMI_CHANGE_FORTY_FIVE_IN_GAME` -> `NAOMI_CHANGE_FORTY_FIVE_IN_CABINET`;
    docs/naomi.md and version.h's comments say `cabinet`'s where they meant
    023be8 (earlier entries here keep the old wording). Undo: reverse sed.
90. **`078cb8` and `073374` are `@library`, with the SDK's names where the
    code is R10.1's byte for byte** (relocations masked, at the member's
    position). `078cb8` (`ninja.lib` `njLoadTexturePvmFile_`, another
    revision): `njMemOpen` 8C078CB8, `njMemRead` 8C078CC4, `njMemFseek`
    8C078CE6, `get_w` 8C078D0A, `get_l` 8C078D16, `njCalcPvmStatusSize`
    8C078D2E, `njSearchEntryCount` 8C078F7C, `njSearchPvrChunkM` 8C079EA4,
    `njSetInfo` 8C079FDC, `njCheckFileInfoPVMM` 8C07A048. Not identical,
    left `FUN_`: `njSetTexListToPvm` (8C078D56, 0xE8 vs 0x102 bytes),
    `njSearchPvrChunk` (8C078E3E), `njCheckFileInfoPVM` (8C078FD4, 0x6A vs
    0x84), `njLoadTexturePvmFile` (8C07903E), `njSetTexListToPvmM`
    (8C079DB0, 0xF4 vs 0xF8). `073374` (`shinobi.lib` `pdmain_`, all 0x6C4
    bytes identical): `pdInitPeripheralEx` 8C07344C,
    `pdExecPeripheralServer` 8C07376A. Its labels at 8C0734F2, 8C073530,
    8C0736C4, 8C0736E6 and 8C073736 are `pdmain_` statics, which the
    object leaves unnamed; its other 17 exports (`pdExecPeripheralServerUser`,
    `pdGetPeripheralError`, ..., `pdGunSetCallback`) have no label in the
    unit (nothing calls them). The rest of `073374` (from 8C073A38) is a
    `syMalloc_` other than R10.1's and is unchanged. Undo: reverse the
    rename and drop the two tags.
91. **Library-side SDK-name sweep, batch 1: 130 labels in nine `naomi/asm`
    units take the SDK's names where the code is a member's byte for byte**
    (relocations masked, at the member's position and in its order; every
    SDK in `~/dc_sdk` and NAOMI's `libwin/lib` searched, members split with
    `dcmatch extract`: `splitlib.py` misses most CRI/sofdec members). The
    nine get `@library`.
    - `073374` from 8C073A38: NAOMI `shinobi.lib`'s whole `syMalloc_`
      (0x434 bytes): `syMallocChangeIF`, `syMallocStat`, `malloc`, `free`,
      `syMalloc_default_malloc`/`_free`/`_realloc`/`_calloc`.
    - `076fe4`: R10.1 (and R11b) `ninja.lib`'s whole `njSystem_` (0x1B78):
      24 `FUN_`s, `njSetEORflag` 8C07701A to `njGetSystemInfo` 8C0789F4.
    - `09ff98`: whole NAOMI `syCache_` (`syCachePREF_s`, `syCacheInit_P2_`,
      `syCacheICI_P2_`, `syCacheOCBI`, `syCacheOCBP`, `syCachePREF`,
      `syCachePurgeAll`), 1.42J `syChain_`, 1.55J `syIntCtrl_` and NAOMI
      `sySq_` (the last three already named).
    - `09cc00`: 2.00J `adx_sofdec_mwk2.lib`'s whole `sj_mem`, `sj_rbf` and
      `sj_uni` (from 8C09E334: `SJMEM_*` 15, `SJRBF_*` 14, `SJUNI_*` 15),
      and 19 `mw_rna` functions identical to R10.1 `sofdecfx.lib`'s in its
      order (`mwlRnaSetInitMember` 8C09CD38 to `mwRnaGetFilter` 8C09E1DC);
      the rest of that object is another revision.
    - `09b9a4`: R10.1 `sofdecfx` `adx_stms` in order (`ADXSTM_Init`,
      `ADXSTM_Finish`, `ADXSTMF_Create`, `ADXSTM_OpenFname`,
      `ADXSTM_OpenFileRange`, `ADXSTM_Tell`, `ADXSTM_Seek`,
      `ADXSTM_EntryEosFunc`, `ADXSTM_SetEos`, `adxstm_sj_internal_error`,
      `ADXSTM_SetBufSize`), R10.1 `adx_tsvr`'s first two (`adxt_trap_entry`,
      `adxt_eos_entry`) and 1.55J's whole `adx_fcch` (`adxf_purge_all`).
    - `0756d8`, a `gdfs_` between 1.30J's and R11b's: `gdFsLoadDirG`,
      `gdFsLoadDirFastG`, `gdFsSetDirG` (1.30J's), `gdFsGetDirInfoG`,
      `gdFsCreateHnG`, `gdFsOpenFastG`, `gdFsEntryErrFuncAllG` (R11b's).
      `02113c` is its DSGLH, 1.42J `gdfs_`'s `_gdg_fs_libhdl` byte for byte
      (`LDSGLH_8c02113c` -> `_gdg_fs_libhdl`, exported); the handle points
      at `const_8c10c084`, whose function table has 1.42J's
      `_gdg_fs_lif_tbl` order and confirms all seven.
    - `0705c0`: R10.1 `sofdecfx`'s whole `adx_tlk2` (`ADXT_StartFname`),
      `adx_inis`' `adxini_rnaerr_cbfn`, `adx_tlk`'s `ADXT_GetNumSmpl`,
      `ADXT_GetSfreq`, `ADXT_GetNumChan`.
    - `04cd50`: 1.20J-1.55J `_i_fmds` (`__in_fmods`).

    Nothing new: `0a160c` (1.30J's whole `sh4tmr_`, already all named, so
    no tag), `04af84`/`072c18`/`09647c` (identical stubs: `asinf` = `acos`,
    `asin`, `atan`, ...; `sdMidiSet*` = `sdShotSet*`; `njSetFogColor` =
    `njSetFadeColor`), `04b1ac`, `04bca4`, `04c9ec` (already `__in_atans`;
    its first C word is 0x3E7ADBB1, the SDKs' 0x3E7ADBB0), `0583f8`,
    `076b5c`, `09f230`, `09f434`, `09f600`, `09f7d4`. Rejected as
    coincidences: `FUN_8c09f56e` has R9/R11b `LSC_FsGetFileSctSize`'s bytes
    with no neighbour matching; `FUN_8c09e176` has 2.00J
    `mwRecExitSystem`'s but other relocation targets (it is
    `mwRnaEntryErrFunc`). Near-misses, left as they are (length, bytes
    off): `gdfs_` `gdFsSetGlobalErrG` 8C075720 (0xA, 1), `gdFsFinishG`
    8C075E40 (0x7C vs 0x7E, 4), `gdFsExecServerG` 8C076166 (0x24, 3),
    `gdFsGetGlobalErrG`/`GetWorkHnG`/`GetSysHnG` 8C07618A/92/9A (0x8, 1
    each), `gdFsGetDrvStatG` 8C0761A2 (0x28, 1), `gdFsOpenG` 8C07607A
    (0x78, 6), `gdFsOpenRangeG` 8C076108 (0x5E, 6); `mw_rna`
    `mwlRnaStartTrans` 8C09D480 (0x18A, 1), `mwlRnaInsrtSlntDat` 8C09D60A
    (0xD6, 1), `mwRnaAdjustBuf` 8C09D974 (0xD0, 2), `mwlRnaExecSvrHndl`
    8C09D6E0 (0x140, 7); `adx_stms` `adxstmf_stat_exec` 8C09BD04 (0x15E,
    4); `adx_tsvr` `adxt_set_outpan` 8C09C110 (0x70, 2); `adx_tlk`
    `ADXT_GetTimeReal` 8C070EE0 (0x2A, 1); `sg_sd` `sdSndMemAllocateBank`
    (R10.1/R11b, 0x19C, 1), `sdSndMemGetBankStat` (1.55J, 0x15C, 8).
    Undo: reverse the rename table (this commit's diff), drop the eight
    new tags and `02113c`'s export.
92. **Library-side SDK-name sweep, batch 2: 128 labels in seven `naomi/asm`
    units take the SDK's names where the code is a member's byte for byte**
    (Taken 91's method: relocations masked, at the member's position and in
    its order; every member placed here matches as a whole object). The
    seven get `@library`.
    - `0a6344`: NAOMI (and 1.42J) `shinobi.lib`'s whole `pdvib_`:
      `pdVibSetStopTime`, `pdVibGetInfo`, `pdVibSetUnitInfo`,
      `pdVibGetUnitInfoCallback`, `pdVibEnumUnitCallback`,
      `pdVibEnumerateUnit`, `pdVibGetDirection`. The rest of the unit (from
      8C0A678C) matches nothing.
    - `0a75f4` from 8C0A76B0: 1.55J (and R10.1, R11b) `shinobi.lib`'s whole
      `kdapi_` (0x1458 bytes, to the unit's end): 46 `FUN_`s,
      `kdVbInHandler` to `kdSetSetConditionEx`. Its first 0xBC bytes match
      nothing.
    - `0b387c`: 1.55J `Ninja.lib`'s whole `njCnkShapeS_`
      (`njCnkInitSimpleShapeData`, `njCnkSimpleShapeSplinePoint`,
      `njCnkSimpleShapeLinearPoint`).
    - `0b7238`: NAOMI `libkamui.lib`'s whole `internal_` (from 8C0B7240;
      `kmiInitializeDriver` to `kmSetPALEXTCallback`, 7), `kmcalbac_`
      (`kmiInitCallback` to `kmfSetFatalErrorCallback`, 11), `kmdevice_`
      (`kmInitDevice` to `kmAdjustDisplayCenter`, 6), `kmglobal_` (also
      R9/R10.1 `ninja.lib`'s; `kmSetAlphaThreshold` to
      `kmGetGunTriggerPos`, 13) and `kmsrvice_` (8C0B8B40, no new label).
    - `0b8ea0`: NAOMI `libkamui.lib`'s whole `kmsurfac_` (8:
      `kmiSetOpaqueDummy` to `kmRenderTextureDirect`) and `kmtex_` (7:
      `kmCreateCombinedTextureSurface` to `kmLoadVQCodebook`).
    - `0bd2e0`: NAOMI (and R9/R10.1) `kmvtxbuf_`, 19 (`kmiGetDstVertexBuffer`
      to `kmiDiscardRenderPipeline`).
    - `0bee00`: R9/R10.1 `ninja.lib`'s whole `kmutil_`
      (`kmuCreateTwiddledTexture`).

    The `FUN_` labels left inside these objects (`FUN_8c0b7710`,
    `FUN_8c0b7bf8`-`FUN_8c0b7c50`, `FUN_8c0b7cc0`, `FUN_8c0b9688`,
    `FUN_8c0bb0a8`-`FUN_8c0bbb00`, `FUN_8c0bf8b8`-`FUN_8c0c02da`, kdapi's
    `FUN_8c0a780c`, `FUN_8c0a784e`, `FUN_8c0a7bf6`) are statics, which the
    objects leave unnamed. Nothing new: `0b5080` (1.42J/1.55J
    `njCnkEasyPolygon_`, already named), `0c3510` (NAOMI `syMmu_`, already
    named), `0c2f6c` (no member), `0ab094`, `0c1fbc` (no member, nearest
    hundreds of bytes off), `0c0bc4` (two `rts; nop` stubs), `0c264c`
    (identical stubs, under Open), `0a6e14` (under Open). Rejected as a
    coincidence: `FUN_8c0b7c04` has `tactrl_`'s `kmiVertexTransferTADirect`
    bytes (0x3C) but lies inside `kmcalbac_`'s `kmfSetFatalErrorCallback`
    chunk, as one of its statics. No near-misses: every member placed is
    exact; the unmatched spans' nearest candidates are hundreds of bytes
    off. Undo: reverse the rename table (this commit's diff) and drop the
    seven tags.
93. **Library-side SDK-name sweep, batch 3: 78 labels in four `naomi/asm`
    units take the SDK's names where the code is a member's byte for byte**
    (Taken 91's method). The four get `@library`.
    - `0f0320`: NAOMI `libkamui.lib`'s whole `fballoc_` (`kmiFBreset` to
      `kmiFBGarbageCollect`, 15 new), `hwinit_` (`kmiResetBoard`,
      `kmiInitializeDevice`, `kmiInitializeFog`, `kmiUnloadDevice`),
      `inifile_` (`kmiGetProfileInt`), `interupt_` (`kmiInitInterrupt`,
      `kmiFinalizeRender`, `kmiMasterISR`, `kmiInterruptHandlerSH`), and from
      8C0F3F40 `kmasm_`'s `kmiMemCopy4` (was `_memcpy4`, `memcpy8_`'s name
      for the same bytes) and `kmiPurgeCache`.
    - `0f6004` from 8C0F6020: NAOMI `libkamui.lib`'s whole `kmframe_`
      (`kmCreateFrameBufferSurface`, `kmiGetDisplayData`), `kmimem_` (also
      R9/R10.1 `ninja.lib`'s; 7 new, `kmiModuleInitialize` to
      `kmiRegisterPhIntHandler`), `tactrl_` (also R10.1's; 6,
      `kmiCreateDummyTranslucentObject` to `kmiResetTA`) and `video_` (6,
      `kmiFBControl` to `kmiEnableHSyncInterrupt`), to the unit's end.
    - `0c3f50` from 8C0C4BE2: 1.42J, 1.55J and R9-R11b `shinobi.lib`
      `mpapi_`'s last 33 exports, 30 new (`mpdrv_frame_recv_pre` to `mpdrv_get_autoflash`; the
      0xA-byte setters and getters differ by their PC-relative
      displacements). `kdapi_` (`0a75f4`) imports them. Its head differs
      from every revision (under Open).
    - `0c4fa4`: `mpsmp_` (every revision since 1.00J): `FUN_8c0c4fa8` ->
      `__mp_Semaphore`, which `__mp_SemaphoreAddress` points at.

    The `FUN_` labels left inside these objects (`FUN_8c0f1100`-`FUN_8c0f2a40`,
    `FUN_8c0f2f90`-`FUN_8c0f35e0`, `FUN_8c0f3a54`-`FUN_8c0f3c12`,
    `FUN_8c0f65c0`, `FUN_8c0f65fc`, `FUN_8c0f7200`, `FUN_8c0f7880`) are
    statics. Exports with no label of their own (`kmiCheckRenderer`,
    `kmiExCallBackFunc`, `kmiWriteRegisters`, `kmiCopyTextureToTexture`,
    `kmiFastTA`, `kmiFastTADirect`, `kmiVertexTransferTADirect`,
    `kmiDACControl`, `mpdrv_get_lastsendaddr`) stay unlabelled. Nothing
    new: `0f9f74` (1.55J `sd_drv_midi_set_speed_`, already named),
    `0fa0b8` (2.00J `sd_drv_pstm_set_pitch_`, already named), `1099f0`
    (only `sdPstmGetStat` and `sdPstmSetUseSlotNum` exact, already named),
    `0c525c`, `0f9d20`, `0fa268`, `0fb420`, `10a94c` (no exact member).
    Rejected as coincidences: `0ede50` and the padding at 8C0F2F2C,
    8C0F3F28, 8C0F6004, 8C0F71E4 (zeros, libnaomi's `nl_inv_camera_vec`).
    Near-misses, left as they are (length, bytes off): `mpapi_`
    `mpdrv_init` at `FUN_8c0c45e4` (0x11C, 1: pool word 0x615540FF, the
    SDKs' 0x6155404F), `mpdrv_frame_send` at `FUN_8c0c4a12` (0x1D0, 44);
    1.55J `sg_sd`'s `sdPstm*` (2 each, the pool halfword 0x02A0, 1.55J's
    0x0350): `sdPstmGetCurAdr` (0xFC), `sdPstmGetFlg` (0x120),
    `sdPstmSetBasePrm` (0x114), `sdPstmSetDrctLev`, `sdPstmSetFxLev` (0xC0),
    `sdPstmSetPan`, `sdPstmSetVol` (0x158), `sdPstmSetPitch` (0x15C), and
    `10a94c`'s seven (under Open); R10.1 `njTexLow_` over `0c525c` (0x1C0
    vs 0x1A8, 92). Undo: reverse the rename table (this commit's diff) and
    drop the four tags.
94. **Library-side SDK-name sweep, batch 4 (data-only units): 40 labels in
    eleven CSG/DSG units take the SDK's names** where the data is a
    member's: byte for byte (relocations masked, at the member's position),
    or placed by the code relocations of an object batches 1-3 matched,
    sizes and order agreeing with the member's data symbols (build strings
    and the noted word aside). The eleven get `@library`. A section-start `LCSG_`
    label that is the member's export is renamed and exported, as
    `02113c`'s was (Taken 91).
    - `10beec`: 1.55J `pdmain_`'s CSG (exact): `LCSG_8c10beec` ->
      `_pdgBuild`, `const_8c10bf1c` -> `_pdgAutoServer`; NAOMI
      `syMalloc_`'s CSG from 8C10BF3C (exact): `const_8c10bf44` ->
      `_sygMallocIF`.
    - `10c080`: `gdfs_`'s CSG (every revision's layout; `0756d8` refers to
      it, `_gdg_fs_libhdl` points at it): `LCSG_8c10c080` -> `_gdgFsBuild`,
      `const_8c10c084` -> `_gdg_fs_lif_tbl`, `const_8c10c100` ->
      `_gdg_fs_pvd`, `const_8c10c104` -> `_gdg_fs_def_tmode`.
    - `10cdd4`: NAOMI `pdvib_`'s CSG (exact): `LCSG_8c10cdd4` ->
      `_pdgVibBuild`.
    - `10d0ac` from 8C10D0E0: `kdapi_`'s CSG (`0a75f4`'s; its build string
      reads `1.48KUNOICHI2`): `const_8c10d0e0` -> `_kdgChLevel`,
      `const_8c10d0f0` -> `_kdgGunModeTimeout` (`mpapi_` imports it, as
      `0c3f50` does).
    - `10d1d0`: NAOMI kamui `internal_`'s CSG (build string differs):
      `LCSG_8c10d1d0` -> `_kmiBtBuild`.
    - `10dba4`: NAOMI `syMmu_`'s CSG (exact): `LCSG_8c10dba4` ->
      `_sygMmuBuild`.
    - `1131c4` from 8C1131DC: R10.1 `njSystem_`'s DSG (`076fe4`'s; the word
      `__nj_version` differs): `__nj_blank_count_`, `__nj_vertex_2v_type_`,
      `__NJ_GO_TO_LOOP`, `__nj_img` (were `init_8c1131ec`-`f8`).
    - `113314`: R10.1 `sofdecfx` `adx_stms`' DSG (`09b9a4`'s, whose code is
      the member's but for `adxstmf_stat_exec`'s 4 bytes; its CSG at
      8C10C824 is exact): `_adxstm_gdfstoprd_cnt`,
      `_adxstm_sj_internal_error_cnt`; 2.00J `sj_mem`, `sj_rbf`, `sj_uni`'s
      DSGs (`09cc00`'s): `_sjmem_vtbl`, `_sjmem_init_cnt`, `_sjrbf_vtbl`,
      `_sjrbf_init_cnt`, `_sjuni_vtbl`, `_sjuni_init_cnt`.
    - `113568`: `njGlobal_`'s DSG (R10.1, 1.42J and 1.55J alike, exact; 13
      labels already had its names): `__nj_texture_memory_size`,
      `__nj_vertex_buffer_op_`/`_om_`/`_tp_`/`_tm_`/`_pt_`,
      `__nj_eor_function_`, `__nj_eor_function2_`,
      `__nj_vertex_buffer_size_`, `__nj_usr_vertex_buffer_ptr_`,
      `__nj_usr_vertex_buffer_size_`. Its DSG32 (`119980`) already has
      R10.1's names.
    - `119058`: NAOMI kamui `internal_`'s DSG (exact): `_kmiHardwareResource`;
      `kmsurfac_`'s (exact): `_kmiDummyOpaque`.
    - `119634`: NAOMI kamui `fballoc_`'s DSG (exact): `_KM_TEXTURE_ONE_BANK`,
      `_KM_TEXTURE_BANK_SIZE`; `tactrl_`'s (exact, also R9/R10.1's):
      `_gkmCopyTransToPunchthrough`.

    Exports with no label of their own stay unlabelled (`_sygMallocBuild`,
    `_sygMallocVer`, `_pdgGunHandlerNo`, `_sygMmuVer`, `_kdgBuild` at
    8C113554, `_kmuiBtBuild` at 8C10D5D0, `_sj_build` at 8C113368,
    `__nj_copyright`/`_version`/`__nj_version`/`__nj_mmu`, `__nj_flip_on_`,
    `__nj_rotate_func_flag_`, `__nj_texload_wait_`, and the build/version
    words of `syCache_`, `syChain_`, `syIntCtrl_`, `sySq_`, `sh4tmr_` in
    `10c824`, exact at 8C10CC44-8C10CD4C). Members placed with only
    statics, so nothing to name: the CSGs of `adx_tlk` (8C10B648),
    `adx_tsvr` (8C10C928), `sj_mem`/`sj_rbf`/`sj_uni`, `njSystem_`
    (8C10C4BC), `mpapi_` (8C10D0F8 and 8C10DC58, the same string),
    kamui `kmdevice_`/`kmsurfac_`/`kmtex_`/`kmvtxbuf_`/`kmutil_` (10D2B8 to
    10D630), `fballoc_`/`inifile_`/`kmframe_`/`video_` (`112110`), the DSGs
    of `kmvtxbuf_` (`1194a0`), `kmutil_` (`119508`), `interupt_`,
    `kmframe_`. Nothing new in `10b5c4`, `10bdc4`, `10d058`, `10d180`,
    `10dc28`, `112cb0`, `1133e0`, `113550`, `113750`,
    `1195a8`, `1195b4`, `1195c0`, `119970`, `119980`. Rejected as
    coincidences: 4- to 12-byte hits (`nwGlobal_`'s `__nw_TextColor`,
    `st_cnst`, `sd_snd_mem_clear_`, `pingerMain`, `ngip_eth_out`,
    `njMotionInterpolCore_`, 2.00J `sg_video`'s DSG at four places,
    `njTexinner_`'s ".PVR"); 1.42J `njSystem_`'s DSG at 8C1131E4 (another
    layout; R10.1's code puts its DSG at 8C1131DC); R9 `adx_inin` at
    8C112CC4 (13 nonzero bytes, other layout). Undo: reverse the rename
    table (this commit's diff), drop the eleven tags and the five
    `LCSG_` exports.
95. **Library-side SDK-name sweep, batch 5 (bss-only units): 61 labels in
    seven BSG/BSG32 units take the SDK's names** where the label is owned
    by an object already matched: placed by that object's own code
    relocations (one base for the section), or named by a matched object's
    external relocation, the label starting at the member's export and
    spanning no other export. A label may end early at a boundary the
    member's own relocations land on (a static, or a field). The seven get
    `@library`.
    - `3296d8`: `pdmain_`'s BSG (NAOMI, 1.55J and R11b alike; `073374`'s
      code): `_pdgEnableSupport`, `_pdgKaedeInitFlag`, `_pdgGunMode`,
      `_pdgPeripheral`, `_pdgPerError`, `_pdgLogic`, `_pdgThOn`,
      `_pdgThOff`; NAOMI `syMalloc_`'s from 8C329C5C: `_sygMallocIFPtr`,
      `_sygMallocBase`, `_sygMallocFreep` (the three labels after it are
      statics).
    - `332b48`: R10.1 `sofdecfx` `adx_stms`' BSG (`09b9a4`'s; `libs2`, so
      placed by its 0xC80 bytes, the whole unit): `_adxstmf_obj`.
    - `334ef0` from 8C3363B8: 2.00J `sj_mem`, `sj_rbf`, `sj_uni`'s BSGs
      (`09cc00`'s, back to back to the unit's end): `_sjmem_obj`,
      `_sjrbf_obj`, `_sjuni_obj`.
    - `341b34`: NAOMI `pdvib_`'s BSG (`_pdgVib`); `kdapi_`'s from
      8C341F2C (1.55J, R10.1, R11b alike; 20: `_kdgChID` to
      `_kdgTriggerNew`); R10.1 `njGlobal_`'s from 8C3424FC to the unit's
      end (0xD64; 66 labels already had its names at its offsets; R10 and
      R11b alike), 20 more that `njSystem_` (`076fe4`) imports by name:
      `__nj_display_mode_`, `__nj_waitvsync_count`,
      `__nj_start_vertex_op`/`_om`/`_tp`/`_tm`/`_pt`, `__nj_vsync_count_`,
      `__nj_eor_flag_`, `__nj_eov_flag_`, `__nj_render_flag_`,
      `__nj_palext_height_ratio_`, `__nj_frame_addr_0_`/`_1_`,
      `__nj_ctx_color_mode_`, `__nj_background_ctx_`,
      `__nj_ppSurfaceArray`, `__nj_wait_vsync_in_`,
      `__nj_current_texture_back_`, `__nj_current_texture_bank_back_`.
    - `343480`: NAOMI kamui `internal_`'s BSG: `_kmiVersionInfo`
      (8C343978); `kmsurfac_`'s (8C34398C): `_kmiTextureRenderParam`.
    - `343a18`: NAOMI kamui `kmvtxbuf_`'s BSG (also R9/R10.1's):
      `_kmiSystemConfig`, `_kmiVertexBuff`.
    - `37e080`: R10.1 `njGlobal_`'s BSG32 (0x6E0, the whole unit; ten
      labels already had its names): `__nj_view_`.

    Left as they are, sizes disagreeing: `_var_8c342498` (16 bytes:
    `_kdgGunPosition` and `_kdgGunFlashTime`, 8 each); `_var_8c37bdac`
    (`interupt_`'s `_kmiIntStatisticData`, which `kmsurfac_` reads at +0x2C);
    `njGlobal_`'s `_var_8c3425ac` (`__nj_fatal_err_callback_` and
    `__nj_motion_camera_`), `_var_8c342d10` (`__nj_SystemConfigStruct_`,
    0x60, read at +0x1C and +0x24, split over three labels),
    `_var_8c342d7c` (`__nj_wait_vsync_out_` and two more), `_var_8c37e120`
    and `_var_8c37e240` (each a multilight buffer and its `_mdst_`/`_dst_`).
    Placed members with only statics, so nothing to name: `njSystem_`'s
    BSG (`32a2c0` from 8C32A2E0), `syCache_`'s and `sh4tmr_`'s (`338060`),
    `fballoc_`'s (`350da8`), 1.55J `sd_drv_midi_set_speed_`'s (`37bffc`)
    and 2.00J `sd_drv_pstm_set_pitch_`'s (`37c024`). Nothing new in
    `338060`, `34464c`, `37ef60` (their names were already there).
    No member placed in `329688`, `332310`, `34f164`, or `37dfcc` (only
    1.55J's `sdPstmSetDrctLev`/`SetFxLev`, 2 bytes off, Taken 93). Undo:
    reverse the rename table (this commit's diff) and drop the seven tags.

96. **`0475c4`'s misses, a third pass** (114 of 127 match; still built from
    asm). `FUN_8c048b1c` matches: the frame's block byte is `i * 16`, not
    `i << 4` (SHC strength-reduces the shift into a second counter stepping
    by 16; the multiply stays on `i`, as in the ROM), and the 16-byte copy
    is `for (n = 0; n < 16; n++)` (a `dt` loop); the registers this frees
    leave `src` in the ROM's frame slot (88 -> 0; each change alone 18 and
    85). `nlaVersionInfo` matches with it (its pick followed
    `FUN_8c048b1c`, 4 -> 0). Closer: `nlaCheckCreditEnough` 18 -> 16
    (`chute = ... == 0 ? 0 : pl;`, the ROM's `bra` with `mov #0` in its
    slot). The rest are under Open with what was measured. Undo: revert the
    commit.
97. **`cabinet`'s misses, a third pass** (50 of 57 match; still built
    from asm). `CabinetGetAxis` matches: a `max` local again, and the
    clamp tests the assignment, `if ((range = max - min) <= 0)` (one
    reference of `range` fewer: the oracle's `range` priori -1 gave the
    ROM's `mov r6,r5`; 9 -> 0). Closer: `readReplies` 55 -> 53, the reply
    read as nlajamma.c reads one, `(int)&nlaJAMMAInput[node][0] +
    nlaJAMMAAcknowledgeIndex[node][cmd]` (the input row's offset is now
    computed first and takes the ROM's frame slot). The rest are under
    Open with what was measured. Undo: revert the commit.
98. **`title`'s misses, a third pass** (92 of 100 match; still built from
    asm). Nothing new matches. Closer: `TitleDrawCredits` 77 -> 21 (the
    free-play test wraps the body, `if (coinFlag != 1) {..}`, not an early
    `return`, and `credits` is declared before `positions`: the permuter's
    find; the wrap alone gives 33), `stopMapTask` 121 -> 116 (`map`
    declared first). The rest are under Open with what was measured. Undo:
    revert the commit.
99. **`asset_queues`' initialized data moved into `input`** (the DC half of
    the hypothesis that `input` and `cabinet` are one object on NAOMI). A
    probe showed SHC emits initializer string literals at the end of a
    file's C, each padded to 4. `asset_queues`' D (`init_dataEmpty`, the
    four `init_btnRemap*` tables) and C (`"DATA EMPTY"`) sit right before
    `input`'s (`init_fortyFive`, `"FortyFive"`), so one `input.c` defining
    them in that order emits the same D and C bytes, and `asset_queues`
    defines no data at all, only uses it. Moved: the five definitions
    (now public, declared in `012324_input.h` with `ButtonRemap`), the
    archives' D/C on DC and NAOMI (NAOMI's `init_dataEmpty` still points at
    `cabinet`'s `const_dataEmpty_8c04ef04`; `NAOMI_CHANGE_DATA_EMPTY_IN_CABINET`
    stays; DC's archive pads `"DATA EMPTY"` with `.RES.B 1`, as SHC does). All three matching builds match. Tests: `asset_queues`' read
    the symbols as imports (an `allocDataEmpty()` helper; the remap tables
    laid out back to back), `input`'s drop their `setSize`/`rellocate` of
    the tables. Eight NAOMI `asset_queues` copies now equal the DC test
    but for their header comment. Undo: revert the commit.
100. **On NAOMI, `input` and `cabinet` are one object** (the NAOMI half of
    Taken 99). The code permits it: no call crosses 8C023BE8 either way
    (`input` reads only `cabinet`'s B and the two strings; `cabinet` takes
    `FUN_8c023b74`/`FUN_8c023b84` only as pointers in `init_motorPhases`/
    `init_motorModes`), and `delinker/delink.py` rates 8C023BE8 "open"
    (pools and the `jsr` rule neither require nor forbid a cut); the next
    required cut, 8C024EEC (`cabinet`|`game`, 4 pools), stays. The C and D
    layout requires it: C runs `input`'s motor strings, `cabinet`'s C, the
    3-byte "DGJ", then `"DATA EMPTY"` and `"FortyFive"` padded to 4, which is
    SHC's order for one file whose initializers (`init_dataEmpty`,
    `init_fortyFive`) use them; D runs `input`'s tables into `cabinet`'s
    `init_motorPhases`. Compiled as one file, C, D and B equal the merged
    archive's (dcdiff; C ends 2 bytes short, the archive's end-of-section
    pad), and P differs only in `cabinet`'s seven misses at the same counts
    (6, 136, 151, 37, 12, 53, 12; `compareStage`/`compareScore` 2 each, the
    trailing `RTS`); `input`'s functions match. The 0x39/0x3c loose end of
    Taken 99 is the pad before `cabinet`'s C. Form: `naomi/src/023468_input.c`
    (was `023be8_cabinet.c`) includes `012324_input.c`, then `cabinet`'s code:
    the NAOMI unit `naomi/023468_input` replaces `core/012324_input` in
    `NAOMI_UNITS`, so DC never sees `cabinet`, no flag is needed, and the
    build, test build and naming check need no special case (`unused_load`/
    `drive_msg` were merged by hand because both were DC files). Its archive
    is `naomi/asm/023468_input.src` (the two merged per section, the
    cross-imports internal): NAOMI `input` is built from asm until
    `cabinet`'s misses are fixed; DC `input` still builds from C. B: SHC lays
    it out by first declaration, and `012324_input.h` declared `cabinet`'s B
    (through `023be8_cabinet.h`) before `input`'s statics, so
    `var_keyRepeat`, `var_stickLatchX`/`Y` and `var_bootSentinel` are public,
    declared in `012324_input.h` above that include (`KEEP_PUBLIC`; only
    `input` uses them, and the ROM cannot tell `static` from public).
    `input.c` includes `0100bc_sound.h` (it called `SndUpdateAdxVolFade`
    undeclared, which the merged file rejects). Gone:
    `NAOMI_CHANGE_DATA_EMPTY_IN_CABINET`, `NAOMI_CHANGE_FORTY_FIVE_IN_CABINET`
    and `cabinet`'s `const_dataEmpty_8c04ef04`/`const_fortyFive_8c04ef10`;
    `input` keeps DC's literal initializers. Tests: `cabinet`'s 57 moved to
    `naomi/tests/012324_input/` and run with `input`'s against the merged
    objects (four drop their `setSize` of now-internal symbols); deleted the
    eight `asset_queues` copies and `InputCheckColdBoot`'s, the groups list
    the DC tests again. `check_naming` passes with the archive untagged; a
    `; @unit Input` tag flags `cabinet`'s `Cabinet*` and its unconditionally
    exported statics. Undo: revert the commit.
101. **`CreditInfo`'s counts are `Uint32`** (Decided 2026-12-01), as
    `NLA_CREDIT_INFO` (nlam.h) types them: `credit`, `remain`, `baseRate`,
    `chute`, `sequence[8]`; `status`, `coinFlag` and `chuteType` are SDK
    enums and stay `int`. The six `(Uint32)` casts that faked it are gone
    (`rankingTask` 2, `TitleDrawCredits` 2, `setStateByCredit` 1,
    `CabinetUpdateCredits` 1), and `TitleDrawCredits` matches (21 -> 0: one
    `credit_0x00` load for both bounds). The game's signed compares take
    `(int)` casts, each measured to restore the ROM's `cmp/gt`/`cmp/ge`:
    `rankingTask`'s two (0 -> 4 without), `attract`'s `tourWaitPhase` and
    `guideMode` two each (0 -> 4 each without), so six casts out, six in.
    No other function reading the fields changed (`route`, `0475c4`, the
    rest of `title` and `input`). All three matching builds match. Undo:
    revert the commit.
102. **Library-side SDK names, second tier** (Decided 2026-12-01): 39
    labels take SDK names from table or relocation evidence, or from a
    near-identical member whose only difference is a data word.
    - `0756d8`: `gdfs_`'s `_gdg_fs_lif_tbl` (`const_8c10c084`) holds 1.42J's
      slot order (1.55J, R11b and NAOMI's alike), so its other 13 slots name
      their functions: `gdFsInitG` 8C075C48, `gdFsReinitG` 8C075D4C,
      `gdFsFinishG` 8C075E40, `gdFsSetGlobalErrG` 8C075720,
      `gdFsGetWorkHnG` 8C076192, `gdFsGetSysHnG` 8C07619A, `gdFsOpenG`
      8C07607A, `gdFsOpenRangeG` 8C076108, `gdFsExecServerG` 8C076166,
      `gdFsGetGlobalErrG` 8C07618A, `gdFsGetDrvStatG` 8C0761A2,
      `gdFsReqDrvStatG` 8C0761CA, `gdFsIsTrayOpenG` 8C076240 (NAOMI's table
      zeroes `gdFsGetTocG` and the six `gdFsDa*`).
    - `076b5c`: `gdFsOpenRange` 8C076C8C, R10.1 `adx_stms`' external
      relocation at `ADXSTM_Tell`+0x24 (the pool word `09b9a4` points at it).
    - `073374`: `pdmain_`'s statics `__pd_peripheral_set_id` 8C0736E6 and
      `__pd_peripheral_error` 8C073736, which 1.42J's `pdmain_` exports at
      +0x372 and +0x3C2. The two are byte-identical, so position decides.
    - `0c3f50`: `mpdrv_init` 8C0C45E4, R10.1 (and 1.42J/1.55J) `mpapi_`'s
      but for its last pool word (0x615540FF, the SDKs' 0x6155404F).
      `mpdrv_init_ex` (8C0C4700, 133 bytes off at best) and
      `mpdrv_frame_send` (8C0C4A12, 44) differ in code (shifted
      displacements, other instructions), not in one word, so they stay
      `FUN_`.
    - `10a94c` (now `@library`): 1.55J `sg_sd`'s `sdPstmGetDrctLev`,
      `sdPstmGetErr`, `sdPstmGetFxLev`, `sdPstmGetPan`, `sdPstmGetPitch`,
      `sdPstmGetTotalSmpFrame`, `sdPstmGetVol`, in order and at their
      lengths, each off only in the work-struct halfword (0x02A0, 1.55J's
      0x0350), the same word as the named `sdPstm*` (Taken 93).
    - `112cc0` (now `@library`): the ADXT data in R10.1 `sofdecfx`'s
      order, placed by `0705c0`'s pool words, which follow the members'
      (as 1.30J/1.42J record the offsets): `adx_inis`' `_adxt_obj` 8C112CD4
      (0x4A0 bytes, no revision's size), `_adxt_chain`,
      `_adxt_vsync_svr_flag`, `_adxt_init_cnt` (`ADXT_Init`'s pool: flag,
      count, obj, chain); `adx_tlk`'s `_adxt_svrcnt`, `_adxt_svrcnt_sjd`,
      `_rna`, `_adxf`, `_adxstm`, `_hndl` 8C113180-94 (`FUN_8c071160`,
      `ADXT_ExecServer`: each count after its `*_ExecServer`).
    - `113314`: `mw_rna`'s DSG at 8C113320: `_mwg_rna_build` (points at
      "mwRna Ver.1.28"), `_mwg_sndlib_vtbl`, `_mwg_sndlib_obj` (R10.1
      `mwRnaSetupSnd`'s DSG+0 and +4, in `mwRnaFinish`'s pool),
      `_mwg_rna_wait_cnt` (`mwRnaSetTransSw`'s DSG+8),
      `_mwg_rna_not_end_cnt` (`mwlRnaExecSvrHndl`'s DSG+0xC, `FUN_8c09d6e0`).

    Unlabelled exports stay unlabelled (`_adxt_obj_mark` 8C112CC4,
    `_adxt_build` 8C113198). Left unnamed: `FUN_8c0a7084` and
    `FUN_8c0c264c` (coincidences). Batch 5's `njGlobal_` names stand. All
    three matching builds match. Undo: revert the commit.
103. **Library layout fixes** (Decided 2026-12-01). No byte moves: all
    three matching builds match, and every symbol the NAOMI map keeps
    stays at its address.
    - 8C0B8E60 is NAOMI kamui `kmsrvice_`'s last export, not R10.1
      `kamui2`'s `kmChangeDisplayDitherMode_km2device_lib_`: the member is
      out of `build/lnk_naomi.sub`, and `0b7238` ends with
      `kmfSetNoWaitVSyncAtDisplayModeChange` (0x40 bytes; its pool word is
      `_kmiDeviceExtension+H'4F4`). `076fe4`'s import
      `_kmChangeDisplayDitherMode` renamed to match.
    - 8C0F3F80-8C0F6004 is the rest of NAOMI kamui `kmasm_` (0x20C4 bytes
      from 8C0F3F40), not R10.1 `kamui2`'s `kmiAsmcallback_kmybase_lib_`:
      the member is out of the layout, and `0f0320` ends with `kmasm_`'s
      0x2000-byte stack, the two words above it (`LD_8c0f5f80`, its top,
      and `LD_8c0f5f84`, the caller's SP) and `kmiExCallBackFunc`
      (8C0F5F88), now defined there.
    - `FUN_8c0b7238` -> `kmiInitTimer`, moved past the 8 bytes of padding
      to 8C0B7240 (`internal_`'s first export).
    - Labels inside one SDK variable folded into it (uses written
      `_var+H'off`), each size from the member's export spacing:
      `_kmiDeviceExtension` 0x4F8 (155 labels, `_kmiExtension` among them;
      `internal_`'s next export, `_kmiVersionInfo`, at +0x4F8);
      `__nj_screen_` 0x14 (2; `NJS_SCREEN`); `__nj_texerr_` 0x20 (2);
      `_var_8c342d10` -> `__nj_SystemConfigStruct_` 0x60 (2);
      `_var_8c37bdac` -> `_kmiIntStatisticData` (2: the +0x2C that
      `kmsurfac_` reads through the export and the +4 before it), 0x40, up
      to the next label `interupt_`'s own code lands on (+0x40, a static
      or a field). `350da8` gets `@library`.

    Left (Open, batch 5): the early-ending names with no size evidence,
    and the labels spanning more than one SDK variable, `_sdgG2LibResult`
    among them (listed for a merge, it needs a split). `scripts/dcdiff.py`
    compares only one-letter sections (C/D/B), so on these BSG/DSG units it
    reports MATCH without checking; the NAOMI map before and after was
    compared instead. Undo: revert the commit.
104. **`cart` is compiled with SDK 1.00J's SHC 5.0 Release28** (Decided
    2026-12-01). `build.py`'s `UNIT_SDKS` names the SDK whose SHC compiles
    a unit's C, wherever it is compiled (`Toolchain.compiler`; regular,
    matching and test builds alike); only `naomi/0474b0_cart` has one,
    `1.00J` (`DC_SDK_100J`, laid out as 1.55J's `DC_SDK`: `shc/bin`,
    `shc/include`, `shinobi/include`). SHC 5.0 takes the same `.sub`
    options (all in its `-help`), so no per-unit options. It is C89:
    `//` comments are errors, so `includes.h`'s and `version.h`'s closing
    `#endif // ...` became `/* */`, and `cart` includes `sg_xpt.h` (its
    types; no `//`) instead of `shinobi.h` (R10.1's has `//`, 1.00J's
    needs a `memory.h` the SDK lacks). Request 12 -> 0, Read 71 -> 55;
    `cart` still builds from asm in the matching build (Read misses), as
    the other `naomi/src` units with misses do, so today only the test
    build compiles its C, and its four tests pass against the SHC 5.0
    object. All three matching builds match. Undo: revert the commit.
105. **`cabinet`'s code is in `input`'s own source** (Decided 2026-12-01),
    behind `NAOMI_CHANGE_CABINET_IO`, not a NAOMI `.c` that includes it
    (Taken 100's form). `src/core/012324_input.c` carries `cabinet`'s
    includes, macro, types, B, forward declarations, D and functions, each
    gated after `input`'s in its own section; `012324_input.h` its
    declarations, gated where it included `023468_input.h`. Gone:
    `naomi/src/023468_input.c`/`.h`; the units that included the latter
    include `012324_input.h`. Layout: the definitions keep the wrapper's
    order and the header declares the data in it, so SHC's first-declaration
    and literal order give the same sections. Measured: the NAOMI
    C object (matching defines) is the wrapper's, section bytes,
    relocations and symbols alike; against `naomi/asm/023468_input.src`,
    C, D and B match (dcdiff; C 2 bytes short, the archive's end pad) and
    P differs only in `cabinet`'s seven misses at Taken 100's counts (6,
    136, 151, 37, 12, 53, 12; `compareStage`/`compareScore` 2 each). The
    DC objects (orig, Rev A, test) are unchanged. `build.py`: a
    `naomi/<NAOMI address>_<DC unit>` unit with no `naomi/src` file
    compiles the DC unit's source, so `naomi/023468_input` (still built
    from its archive) compiles `src/core/012324_input.c`, and the test build
    assembles the `naomi/asm` of every NAOMI unit whose C exists but is
    still in progress (before: of every `naomi/src` file). The NAOMI tests
    run against `build/output_test_naomi/src/core/012324_input.obj`. All
    three matching builds match. Undo: revert the commit.
106. **`input` is renamed `io`** (ShortUnit `Io`; Decided 2026-12-01): with
    the cabinet's code it also drives the lamps, the motor and the outputs.
    `012324_input` -> `012324_io` (source, header, `asm/matched`, tests),
    NAOMI's `023468_input` -> `023468_io` (archive, `NAOMI_UNITS`), the 3
    `Input*` and 36 `Cabinet*` functions -> `Io*` (`InputInstall_8c0128cc`
    -> `IoInstall_8c0128cc`, `CabinetGetAxis_8c024c26` ->
    `IoGetAxis_8c024c26`), their test files with them; the `[INPUT]` log
    tag -> `[IO]`. Statics, types (`CabinetSettings` and the rest) and the
    flags' names stay. Done by script over every tracked file but this
    one's history; the objects differ from Taken 105's only in those names
    (orig, Rev A, NAOMI, test). The archive stays untagged: a `; @unit Io`
    would still flag its unconditionally exported statics (Taken 100).
    All three matching builds match. Undo: revert the commit.

107. **`scripts/dcdiff.py` compares every data section** (Decided
    2026-12-01). It read `sh4objtest inspect -x`'s text and matched only
    one-letter section names, so the SDK's `BSG`, `BSG32`, `DSG`, `DSG32`,
    `DSGLH` and `CSG` were skipped and a library unit reported MATCH with
    nothing compared. It now reads `inspect --format=json -x` and takes a
    section as code or data by the object's own attribute (`contents`), not
    its name: every data section is compared (bytes, relocations, size,
    exported offsets), code may differ as before. A data section empty on
    both sides is an error, not a match; an object with no data section at
    all says `MATCH (no data sections)`. `scripts/dcdiff_test.py` (new,
    run directly) covers both. Measured: the 71 DC object pairs (regular vs
    matching C objects) give the old script's verdict, all MATCH; on the
    NAOMI library units with such sections, Taken 103's parent against
    today, 93 of 96 match and the three it folded differ in exactly its
    folds (`343480`: 155 labels gone; `341b34`: 7 gone,
    `__nj_SystemConfigStruct_` new; `350da8`: 3 gone,
    `_kmiIntStatisticData` new), no byte, size or kept offset moved. Undo:
    revert the commit.

108. **Library labels that span several SDK variables are split**
    (Decided 2026-12-01), at the owning member's export offsets, each new
    label named with its export: 16 labels, 69 new labels, six
    placeholders renamed to the export at their own address (uses in
    `076fe4` and `0a75f4` with them; nothing pointed inside a split label,
    so no `+H'off` use moved). A sweep of every data-only `naomi/asm` unit,
    placing each member by the labels that already carry its export names,
    found them all; the members agree with every label they share:
    - R10.1 `kdapi_` (`341b34`): `_var_8c342498` -> `_kdgGunPosition`,
      `_kdgGunFlashTime` (8 each).
    - R10.1 `njGlobal_`'s BSG (`341b34`): `_var_8c3425ac` ->
      `__nj_fatal_err_callback_` + `__nj_motion_camera_` (0x40);
      `_var_8c342d7c` -> `__nj_wait_vsync_out_` + 2; `__nj_motion_scale_`
      + 1, `__nj_mot_shape_data_type_` (0x32E) + 30,
      `__nj_shape_buf_` + 17, `__nj_tex_err_surface` + 1,
      `__nj_motion_callback_` + 2. All 143 exports now have their label.
    - R10.1 `njGlobal_`'s BSG32 (`37e080`): `_var_8c37e120` and
      `_var_8c37e240` -> `__nj_cnk_easy_`/`__nj_cnk_simple_multilight_buffer_`
      (0x50) + `_mdst_` (0x10) + `_dst_` (0xC0); `__nj_camera_matrix_`
      (0x40) + `__nj_diff0_`, `__nj_ambi0_`, `__nj_diff1_`, `__nj_ambi1_`.
    - R10.1 `njModelGlobal_` (`37ef60`, placed by `_vtx2`, `_vtx4`,
      `__njm_col`): `_var_8c37ef60` -> `_polyvtx` + `_texvtx` (0x820
      each), `_vtx2` + `_vtx3`, `_vtx4` + `_vtxbuf` (0x80 each).
    - R10.1 `sd_buffer_` (`34464c`): `_sdgHostCmd2ndBuf` (0x2000) +
      `_sdgPstmLinearMute`, `_sdgPstmAdpcmMute` (0x1000 each).
    - `338060`: `_sdgG2LibResult` is `sd_global_variable_`'s whole BSG (4);
      NAOMI `syCache_`'s BSG (0x14, statics only, no export) follows as
      `_var_8c338064`, which `syCache_`'s pool in `09ff98` addresses as
      the raw words `H'8C338064`/`H'8C338068` (left raw).
    `njModelGlobal_` and `sd_buffer_` were not on Taken 103's list; the
    sweep found them. No byte moved: the NAOMI binary is identical, the
    map keeps every symbol at its address (only the six placeholders gone,
    75 names new), and dcdiff on every `naomi/asm` object differs only in
    those exports (`338060`, `341b34`, `34464c`, `37e080`, `37ef60`: sizes
    and kept offsets equal) and the two users' renamed relocation targets
    (code). All three matching builds match. Undo: revert the commit.
109. **`stopMapLoading`'s null buffer returns no value** (`return;` in an
    `int` function): NAOMI's branch for kind 0 with no buffer jumps past
    the shared `mov #0,r0` to the epilogue, so r0 keeps the switch's 0. A
    bare `return` reproduces that path and the label that keeps the `mov`
    before the `lds` (2 -> 0); every `return 0`/`break` spelling of it
    sets r0 or merges the exit. The forcing oracle had nothing to move
    (registers already match, T0). Undo: revert the commit.
110. **The name entry's held-pedal tests are `== 0`** (`accelHeld`,
    `brakeHeld` in `nameEntryInput` and `nameEntryConfirm`): `!flag` left
    the r2/r3 scratch picks after the byte test swapped. `brakeHeld == 0`
    alone fixes `Input` (20 -> 0); `Confirm` needs both (26 -> 18 with
    `accelHeld`, 8 with `brakeHeld`, 0 with both); both spellings in both
    functions keep `Input` at 0. Undo: revert the commit.
111. **`MenuState`'s NAOMI word at 0x78 is `Uint32`** (inside
    `NAOMI_CHANGE_MENU_STATE_WORD_0X78`; only `title` writes it, 0 or 1).
    An int 0 right after a zero stored as unsigned is a constant of its
    own: shcgen loads it with `mov #0` and shcpep turns that into a copy of
    r14. `TitleStart` clears the word just before `AsqInitQueues(8, 0, 0,
    8)`, and NAOMI passes those zeros as `mov r14,r3; mov r3,r5; mov
    r3,r6`, which the unsigned word reproduces (`TitleStart` 20 -> 11).
    The DC builds do not see the field. Undo: back to `Sint32`.
112. **`stopMapTask`'s tamper roll has its own locals, and `playMode` is
    `Uint32`.** NAOMI keeps the roll's two intermediates as variables (the
    quotient in fr4, the int in r4, copied to r1 for `__modls`), so
    `fraction = rand() / 32768.0f; roll = fraction * 10.0f; if (roll % 7
    == 0)` inside `if (var_tampered == 1)`. With them SHC hoists what the
    ROM hoists after `TaskUninstall` (10.0 and 32768.0 into fr14/fr15, 1
    into a callee-saved register, `var_tampered` into r4): 116 -> 68,
    where the third pass needed invented locals for 44. `showNameEntry`'s
    `playMode` unsigned (by Taken 111's rule: case 2's third argument 1 no
    longer folds into the ternaries' 1, which then use the 1 register as
    the ROM does) gives 36; `initNameEntry`'s parameter and
    `NameEntry.playMode_0x10` take the same type (neutral). Undo: revert
    the commit.
113. **`var_systemSwitches_8c173d5e` is one byte**, followed by
    `var_8c173d5f[0x201]`, a placeholder for the unreferenced span up to
    `var_analogs_8c173f60` (the old 0x202-byte array was only our label
    over the gap). Nothing reads past the first byte, and the array's
    `[0]` read is not what NAOMI compiled: a scalar's byte test loads the
    address into r3 and the byte into r0 as the ROM does, in
    `IoUpdateCredits` (12 -> 0) and `IoReadSwitches` (12 -> 0);
    `readReplies`' store is unchanged (53). Same B (dcdiff, test build);
    the archive's label is split the same way. Undo: revert the commit.
    Superseded in part: the placeholder is `Uint32 var_8c173d60[128]`
    (Taken 123).
114. **`CabinetSettings.warningShown_0x04` is `Uint32`** (written 0 or 1,
    tested `== 0`; its neighbours `magic`, `counts` and `times` are
    `Uint32` too), and `defaultSettings` sets its three range pointers
    before the magic and warning stores. By Taken 111's rule the unsigned
    warning zero is the constant the three `min` stores share: one 0 in
    r13 as NAOMI has it, 0xff in r7 and a fresh 0xa0 (37 -> 4); the
    pointers first give the ROM's schedule (4 -> 0). Neither alone: the
    type 4, the order alone 39. No other function moves. Undo: revert
    the commit.
115. **`var_gameStarted_8c1d9128` is `Uint32`, `IoApplyVolume_8c024294`'s
    `scene` an `int`** (both were our guesses; written 0 or 1, tested as a
    flag; `scene` is 0, 1 or 2). By Taken 111's rule `TitleStart`'s
    `var_loadingStarted` zero, right after the unsigned `var_gameStarted`
    zero, gets its own copy of r14 as NAOMI has it (11 -> 0). The unsigned
    flag alone broke `attract`'s `guideMode` (0 -> 29: its `= 1` shared one
    hoisted 1 with `IoApplyVolume(1)`'s unsigned argument); with `scene`
    signed, `guideMode` matches again. `route`, `attract`, `io` unchanged
    otherwise. Undo: revert the commit.
116. **`0475c4`'s `var_8c252678` is `Uint8 *`** (the backup area's base; was
    `SystemBackup *`). Evidence: the ROM's CRC length is a pointer
    difference against it (`(a + 8) - base`, negated, plus 0xf8: the
    `sub; neg; add` grouping), and `FUN_8c04778c` reloads it after storing
    it; `backupSize` is now `0xf8 - (p->data_0x08 - var_8c252678)`, the
    credit backup's copies `var_8c252678 + 8`. With it the CRC functions
    read the records in the ROM's load order: `a`, the size, then `b`
    (`FUN_8c04761a`, `FUN_8c047678`, `FUN_8c047750`; `FUN_8c047716` `a`
    first), the CRC in a `crc` local as the first two have it, and
    `FUN_8c04778c` stores 0xa0200100 to `var_8c252680` and reads both
    records back (`b` after `sumA`) as the others do. Unit 504 -> 449:
    `FUN_8c047716` 34 -> 24, `FUN_8c047750` 18 -> 16, `FUN_8c04778c` 49
    -> 6; `FUN_8c04761a` 14 and `FUN_8c047678` 18 unchanged; none reaches
    0, the unit still built from asm. Undo: revert the commit.

117. **Each arm of `IoApplyVolume_8c024294` starts with dead code**, an
    empty `if (0) {}` (its content unknown). The retail fingerprints: the
    zero arm's `SndSetMidiVol` address picked into r3 after the flag test
    (a block of its own before it), and `&SndSetAdxVol` loaded at entry
    before `volumes`. A block in the zero arm alone gives the pick (6 ->
    2); in all three arms, the entry order too (0). Any content works
    (an Adx call or `scene = 0`), so none is guessed; a dead
    `SndSetAdxVol` after the switch with the zero arm's block also gives
    0. Found by the combination search (`naomi_wip/io_combo`, about 100
    variants). Undo: revert the commit.

118. **`IoRankInsert_8c02476e`'s `time` is one local: the clock, then
    `time -= var_playStart_8c174354`** (was `now` and `time = now -
    start`). The extra definition ranks `time` above the constants, so
    it takes r9 as NAOMI has it, the frame drops to NAOMI's 72 and 0x80
    is loaded fresh into r8 (no 9 to derive it from): 151 -> 95. With
    NAOMI's loop shapes on top it gets worse (118-135), as do 15 other
    edits and their pairs and triples. No other function moves. Undo:
    revert the commit.

119. **`FUN_8c0478ec`'s second copy has dead code between its two reads of
    `var_8c2526b4`** (an `if (0)` with a store, its content a guess). The
    retail fingerprint: NAOMI reads the global twice, for `dst` and for
    `n`, with nothing stored between; ours CSEs it. An empty block does not
    stop the CSE; any store not through `src` or `dst` does (another
    global, a hardware word: all 4), one through them does not (12-36), a
    call makes the copy's registers callee-saved (34-35). With it, in the
    order `src`, `dst`, block, `n`: 22 -> 4, the first copy's registers
    the ROM's too; left, the second loop's word temporary (r3, the ROM's
    r2). Found by the combination search (`naomi_wip/lib_combo`). No other
    function moves; the unit still built from asm. Undo: revert the commit.
    Superseded by Taken 142 (a match without dead code).

120. **`FUN_8c048a20` keeps the frame in a `top` local** (`p = top =
    frame;`, the second header `p = top;`), as the `nlaJAMMAAcknowledge2`
    pair and `nlaJAMMAAutoCommandEntry` write it. `top` lives across the
    sends in a frame slot, so the ROM's spill of the frame address
    (`mov.l r11,@(4,r15)`, after the constant loads) and its reload for the
    second header follow; ours spilled a CSE of `&frame[0]` from r4 (20 ->
    12). `p = frame` in either header is 71, `&frame[0]` in the chain 20,
    `top` set before the first wait 45. Left, the last copy's registers
    (the ROM's `dst` r4, `n` r6; ours r6, r4): the oracle's `order:9,8,10`
    gives them, no assignment or declaration order does. Found by the
    combination search (`naomi_wip/lib_combo`). No other function moves;
    the unit still built from asm. Undo: revert the commit.

121. **The `nlaJAMMAAcknowledge2` pair's send loops test a `ret` local that
    is never assigned** (`do { mpdrv_setcmd(..); } while (ret == -1);`;
    was `while ((int) &top == -1)`). SHC reads the unassigned local as
    `mov r15,r0`, the ROM's test, so the loop never retries as before; the
    slot sharing follows (`top`, then `nlaInput6149`'s CSE in one slot:
    the ROM's 68-byte frame). Most likely the SDK's own bug (the `ret =`
    left out). Assigned, `ret` is 11 and retries; forced into the frame
    slot (oracle) it compiles to the correct `mov.l r0,@r15`, not the
    ROM's. 25 -> 7 and 17 -> 7; left in both, the copy loop: the ROM
    enters it by a `bra` to its `cmp/hs` test, ours drops the entry test
    (pointer loops: 10-32 with it). No other function moves; the unit
    still built from asm. Undo: revert the commit.
    Reverted (Decided 2026-12-02): not a match, so the code is back to
    `while ((int) &top == -1)` (25, 17); the finding is under Open.
    Reinstated by Taken 127, with which it matches.

122. **`TitleDrawPrompt_8c02b8d4` declares `blink` first.** SHC emits a
    block's initializers in declaration order, so `blink = 0` (a copy of
    the hoisted 0 in r8) lands before the aggregate copies, at entry, as
    NAOMI has it; declared after the arrays it was sunk into the timer
    test's delay slot. 44 -> 40; left, the entry loads of `&anim` and
    `&var_creditInfo` (Open). No other function moves; the unit still
    built from asm. Undo: revert the commit.

123. **`io`'s placeholder after `var_systemSwitches_8c173d5e` is `Uint32
    var_8c173d60[128]`** (Decided 2026-12-02; was Taken 113's `Uint8
    var_8c173d5f[0x201]`). Nothing reads it. SHC aligns it to 0x8c173d60,
    leaving the pad byte at 0x8c173d5f; it ends at `var_analogs_8c173f60`.
    The span was cabinet's own before Taken 100, not the `input`/`cabinet`
    boundary (that is `var_bootSentinel` | `var_8c173d2c`). Same B (dcdiff,
    test build); the archive has an unnamed `.RES.B 1` before the label.
    Undo: revert the commit.

124. **`TitleDrawPrompt_8c02b8d4` has dead code before its switch** (Decided
    2026-12-02: kept as the best form, not a match; to revisit after the
    100% match): `if (0)` with two `njPrintD` of `anim.u1` and
    `var_creditInfo_8c1d8d20.player_0x00[0].status_0x0c`, the content a
    guess (any two fields of the same two objects give the same). `blink`
    lands in r11 as in the ROM: 40 -> 20. Left: `&anim`,
    `&var_creditInfo` and `blink = 0` load at their uses, where the ROM
    loads them at entry. Found by the fifth pass, measured again on top of
    Taken 122 (`naomi_wip/title_combo`, move `p9.print2`). No other
    function moves; the unit still built from asm. Undo: revert the
    commit.
    Superseded by Taken 139 (a match without the prints).

125. **`backupSize`'s data address is `(Uint8 *) (&p->flag_0x04 + 1)`**,
    the end of the header (the same address as `p->data_0x08`), and the
    CRC functions read `b` before the size (`FUN_8c04778c`: before
    `sumA`); `FUN_8c047678` declares `n` before `p`. Found with the R10.1
    scratch-pick tools (agent run, `naomi_wip/r10_picks/agent_a`): in `L -
    R` shcgen keeps a plain member address on the left as an addressing
    mode until the `sub`, so the base's load takes the first scratch pick
    (base r2, `a + 8` r1); an arithmetic left (the end of `flag`) is picked
    first: `a + 8` r2, base r1, `&base` r0, the ROM's. Of the arithmetic
    spellings only one starting from a member address keeps the ROM's
    `sub; neg; add #0xf8` (`(Uint32) p + 8` or a header type plus one
    emit `mov.w; sub`). `FUN_8c04761a`, `FUN_8c047678`, `FUN_8c047750` and
    `FUN_8c04778c` match (14, 18, 16, 6 -> 0), `FUN_8c047716` 24 -> 6 (its
    two stack slots swapped), unit 423 -> 351; each part is needed (the
    helper alone 433). No other function moves; the unit still built
    from asm. Undo: revert the commit.

126. **`var_8c2535e0` is a one-member struct** (`struct { Uint32 t; }`; a
    guess, for review: nothing names it, and the ROM's B places it as a
    standalone 4-byte object after `nlaOldJAMMAIOID`, so only a larger
    aggregate is ruled out). shcgen's value cache records a load from a
    plain variable, never from a member: as an `int`, `var_8c2535e0`'s
    value stays cached in r0 and `nlaUpdateTotalTime`'s `p[1]` takes r1;
    as a member, r0 is free and taken, the ROM's whole listing following
    (6 -> 0; `nlaInitSystem` still 0). A union or an `int` member gives
    the same; `volatile`, a one-element array, `*&` or casts at the read
    do not. Found by an agent with the R10.1 scratch-pick tools
    (`naomi_wip/r10_picks/agent_b`). Unit 351 -> 345. Undo: revert the
    commit.

127. **The `nlaJAMMAAcknowledge2` pair: Taken 121's unassigned `ret`, and
    dead code in the copy loop** (`if (0) { continue; }`; both guesses,
    for review). With both, both functions match (25, 17 -> 0). The copy
    loop: SHC emits a constant-bound index loop as counted (no guard, falls
    into the body) and rotates a pointer loop behind a `cmp/hs` guard; a
    `continue` keeps the step in its own block, so the loop is neither,
    and strength reduction gives the ROM's end pointer and `bra` to the
    bottom test. About 60 natural loop forms give a guard or direct entry
    (probes); only `continue`, `!(..)`, `&&` and goto loops give the
    `bra`, and none of those reaches 0 without `ret`. A bare `continue;`
    ending the body is the same 0. `libam.lib`'s later `nlam` keeps `top`
    in its own slot as a plain local (so `&top` is not needed) and tests
    the send's result, its copy loop direct-entry: the ROM's version
    differs in both. Found by an agent with the R10.1 tools
    (`naomi_wip/r10_picks/agent_c`). Unit 345 -> 303. Undo: revert the
    commit.

128. **`stopMapTask_8c02ab44` reads `var_courseVariants_8c1d9138` directly
    and keeps each `IoRankInsert` result in a `rank` local** (was a
    `variants` pointer and the call nested in `showNameEntry`'s
    arguments). With the result in a variable, SHC sets the constant third
    argument before the ternary's diamond (`mov #0,r6` in the `bf/s` slot,
    as NAOMI has it): 36 -> 38 alone, the tail fixed but `map`/`variants`
    swapped; without the pointer the global is a constant candidate, not a
    variable, which gives the rank order the oracle wanted (`order:1,3,2`)
    and fr14/fr15: 0. No guess. Found by an agent (`naomi_wip/r10_picks/
    agent_e`). No other function moves; title 74 -> 38, the unit still
    built from asm. Undo: revert the commit.

129. **`FUN_8c048a20`'s first copy sets `src` in two statements** (`src =
    device->data_0x08; src += 4;`, was one). The oracle matches with that
    `src`'s priori +1; the extra reference reorders a profit-1 tie, so the
    last copy's `dst` ranks before its `n` (`dst` r4, `n` r6 as in the
    ROM): 12 -> 0. `*dst++ = *src; src++;` in the loop gives the same.
    No guess. Found by an agent (`naomi_wip/r10_picks/agent_d`). Unit 303
    -> 291. Undo: revert the commit.

130. **`nlaCheckCreditEnough`'s first arm is `*(coin =
    &var_8c252964.field_0x30[0]) = coin[1] = 0;`, the second a plain
    indexed store** (a guess, for review: `coin` is written and read in
    one expression with no sequence point, undefined in C; SHC does the
    write first, which is what the ROM's code does). With `coin` at two
    references (priori 2, was 3) a profit-0 tie reorders: `&var_8c252a40`
    r11, `sequence * 4` r10, as in the ROM; the chained store loads the
    zero once, as the ROM does: 16 -> 0. Defined forms reach 4 at best
    (`(coin = &..[0])[1] = 0; *coin = 0;`: the registers right, the
    second zero picked into r2 after the last pick r3, `mov r3,r2` and a
    `nop` in the slot; forcing that pick gives the ROM's bytes). Found by
    an agent (`naomi_wip/r10_picks/agent_d`, forms listed there). Unit
    291 -> 275. Undo: revert the commit.

131. **`IoSendOutputs_8c0245a0`'s four `len + k` subscripts are `(int)(len +
    k)`.** For `a[i + c]` with a literal `c`, SHC computes `row + len` once
    and puts each `k` in the store's displacement (`@(k,Rn)`); NAOMI adds
    `len + k` and then the row for each store, and with no shared sum keeps
    `&nlaJAMMAAddCommandBytes[node]` in a frame slot. Anything between the
    sum and the subscript stops the fold (a cast, a `const int` for the
    literal, `len - -k`); parentheses, an `enum`, `2u`, `register`,
    `volatile` do not. All four casts are needed (+3/+4 only 79, +2 only
    152): 136 -> 0. No runtime change; the casts are a guess at the
    spelling. The DC listings are unchanged. Found by an agent
    (`naomi_wip/r10_picks/agent_g`). `io` 288 -> 152. Undo: revert the
    commit.

132. **`readReplies_8c024ce6` reads each reply in three statements** (`reply
    = (Sint8 *)nlaJAMMAInput[node]; offset = nlaJAMMAAcknowledgeIndex[node]
    [0x20]; reply += offset;`, an `int offset` local) **and reads the
    switch counts through `board` with no `switches` pointer.** Split, the
    ack row's offset (`node << 10`) is computed in node's own r4 after its
    last use and `reply` lands in r6 (one sum copies node to r1 and hoists
    it); `offset` gives the ack value r4 and the second read the ROM's
    `mov.w #0x88,r0; mov.l @(r0,r5),r5`; dropping `switches` removes one
    allocator entry, which restores the sort order `offset` disturbed
    (board r5, analogs r11, the two offset slots the ROM's way): 53 -> 0
    (split alone 40, with `offset` 44, plus no `switches` 0). No guess;
    NAOMI-only. Found by an agent (`naomi_wip/r10_picks/agent_f`, its
    `sim.py` runs the allocator's sort model over constraints). `io` 152
    -> 99. Undo: revert the commit.

133. **`IoRankInsert_8c02476e`'s shift loop runs `j = 8..i`, copying `[j]`
    to `[(int)(j + 1)]`** (was `j = 9..i+1`, `[j - 1]` to `[j]`): NAOMI's
    shape; the cast keeps `j + 1` from folding into the displacement, as
    in Taken 131 (without it 118). 95 -> 91, not a match: left `entries`/
    `entry` in r14/r12 (the ROM's r12/r14), 0x80 in r8 (ours 8), and the
    rank loop, where NAOMI runs `j = 0..8` with `[j + 1]` apart from `[j]`
    and strength-reduces only the arm accesses (no spelling tried does:
    SHC canonicalises `(int)j`, `(long)j`, `j + 0` back to one address;
    `(short)j` 112; 32 cast combinations 143-166). No guess. Found by an
    agent (`naomi_wip/r10_picks/agent_f`). `io` 99 -> 95. Undo: revert the
    commit.

134. **`IoRankInsert_8c02476e` has no `entry` local and its rank loop runs
    `j = 0..8` over `[j]`/`[(int)(j + 1)]`, the rank `(int)(j + 2)`** (was
    `j = 1..9` over `[j - 1]`/`[j]`, `j + 1`; the same values). A plain `j
    + 2` anywhere in the loop turns strength reduction off for the whole
    loop; cast, the rank read and the else store each get their own pointer
    (the ROM's r5, r6), `j + 2` its own counter (r7), the compares stay
    plain shifted addresses (r11/r12). That loop alone 101; the stores after
    the shift loop through `entries[i]` 94; no `entry` local at all: the
    r12/r14 swap, 0x80 in r8 and the shift loop's r4/r5 follow, 0. No
    guess. Found by an agent (`naomi_wip/r10_picks/agent_i`, forms listed
    there). `io` 95 -> 4 (`compareStage`/`compareScore`'s archive
    artifact): every function matches. Undo: revert the commit.

135. **NAOMI's `io` builds from C**: `naomi/asm/023468_io.src` moved to
    `naomi/asm/matched/` (`naomi/tests.php` points the group there), so the
    matching build compiles `src/core/012324_io.c` for `naomi/023468_io`;
    the NAOMI matching build still matches the ROM. The 2-line diffs left
    on `compareStage`/`compareScore` are the archive's `.DATA.L
    H'0009000B`, the same bytes. Undo: revert the commit.

136. **`FUN_8c048492`: the frame checksum reads a `Uint8 *bytes` as `(char)
    *bytes++` in a `for` count, the address's two bytes are added in two
    statements, and `var_8c253350` is a one-element array** (the array a
    guess, for review: as `var_8c253350[1]` its store takes the ROM's
    picks, as a scalar 12; merged with `var_8c253354[63]` into one
    `[64]` reply buffer it matches too, which drops a symbol). The ROM's
    `__divls` was never a candidate problem: 0x80000000, 4 and 0xa05f6c04
    all have priori 10 and tie at profit -6 in the unstable sort, and
    `sum` must follow 0x80000000 (r9 0x80000000, r8 `sum`). The two-
    statement sum raises `sum`'s priori 9 -> 11, the plain compare keeps
    it one web (`sum &= 0xff` makes a second), the uncast pointer drops
    one compiler temporary; the `for` count gives `i` four references, so
    it takes the ROM's slot (slots by descending reference count). 257 ->
    0; one change undone: 12 to 239. A constant is not hoisted if its first
    use in a block fits an immediate (probe; the w16 rule). Found by an
    agent (`naomi_wip/r10_picks/agent_h`, which ran fleet2's `w16_cand` on
    R10.1 with shcmdl addresses +0xe0). Unit 275 -> 18. Undo: revert the
    commit.

137. **`nlaLoadBootService`'s loop has dead code between the mask and the
    compare** (an empty `if (0) {}`; a guess, for review, the retail
    dead-code pattern). Candidate creation walks the blocks forward and
    each block's use list in reverse statement order; a dead `if` is a
    block boundary in shcmdl and emits nothing, so the mask (block 3) is
    created before the compare's 0x0c010000 (block 4) and wins their
    bucket-0 tie: 8 -> 0, priori unchanged. `if (0);` or `if (0) {
    return; }` give the same; an unused label flips the order but the loop
    stops being counted (17); `C - (v & M)` flips it with `sub; tst` (20).
    Found by an agent (`naomi_wip/r10_picks/agent_k`, with `cand.py` on
    R10.1). Unit 18 -> 10. Undo: revert the commit.

138. **`drawRows_8c028e04` passes `y + 120.0f` to its four score draws** (no
    second `rowY` assignment; the first, `rowY = y + 112.0f`, stays). As a
    variable the second `rowY` was a list entry (priori 10, profit 0);
    inline, `y + 120.0f` is a CSE temporary later in the list (priori 8,
    profit -2), which changes the unstable sort's partitions: `rows` ranks
    before `y` (the ROM's slots) and 88f still before 32f (fr12): 18 -> 0.
    The variable list is in first-read order, not definition order. No
    guess. Found by an agent (`naomi_wip/r10_picks/agent_j`; its `sim6.py`
    corrects the earlier sort model). `title` 38 -> 20, `TitleDrawPrompt`
    its last miss. Undo: revert the commit.

139. **`TitleDrawPrompt_8c02b8d4` declares an unused `credit`
    (`&var_creditInfo_8c1d8d20.player_0x00[0]`) first and `anim` as a
    one-element array** (both guesses, for review), and Taken 124's dead
    prints go. A frame object's address is an allocator candidate only
    through array decay, never through an explicit `&` (dead uses of
    `&anim` leave it out of the table): as `anim[1]` it is one (r5, set
    beside the first copy as in the ROM). `&var_creditInfo` takes a
    register only with a second use whose range crosses no call and that
    comes before the aggregate copies: an unused initialised local declared
    first gives r6 at entry (Taken 124's `njPrintD`s clobbered the scratch
    registers). Neither alone matches (`anim[1]` 58); with both 20 -> 0.
    `credit` after `blink` 2, `int status`/`int *status` locals 0. Found by
    an agent (`naomi_wip/r10_picks/agent_m`). `title` 20 -> 0: every
    function matches. Undo: revert the commit.

140. **`FUN_8c047716` passes `b` through an inline identity helper,
    `backupId(b)`, to its final call** (a guess, for review: nothing in
    the ROM shows a helper). Its parameter copy is a second read of `b`'s
    slot that does not change `b`'s priority class: `b`'s slot frequency
    becomes 2, ranked below `size` (the read comes at the call), and on
    the tie the lower-ranked record takes slot -1, so `b` lands at @R15 as
    in the ROM: 6 -> 0. An inline wrapper around the final call gets the
    slots but loses the tail call (5); `b` from an inline returning the
    global ranks above `size` (20-24). Found by an agent
    (`naomi_wip/r10_picks/agent_l`). Unit 10 -> 4. Undo: revert the
    commit.

141. **NAOMI's `title` builds from C**: `naomi/asm/028ce4_title.src` moved to
    `naomi/asm/matched/` (`naomi/tests.php` points the group there); C, D
    and B match the archive (dcdiff) and the NAOMI matching build matches.
    D is laid out in definition order (the groups' externs in
    `015ab8_title.h`, seen first, do not move them; measured), C's
    initializer strings in source order, B by first declaration. So the
    title screen's data (`init_digitSprites`, DC's five resource groups,
    an unreferenced copy of the digits `init_8c062154`, `init_coinStatusDraws`,
    `init_titleStates`) is an "Initialized Globals (continued)" block after
    `requestMap_8c02a4a8`, whose local groups' strings come first in the
    ROM. The groups keep DC's names; NAOMI's common group
    (`init_commonResourceGroup_8c044244`, `arcade_common*`, unreferenced as
    on DC) and the title's `arcade_title.pvm` are NAOMI's strings. For B,
    `028ce4_title.h` declares `var_menuState_8c1bc7a8` between
    `var_loadingStarted` and `var_gameStarted`; the types it needs
    (`ResourceGroupInfo`, `ResourceGroup`, `MenuState`) moved from
    `015ab8_title.h` to `src/ui/menu_state.h` (its old TODO), which
    `015ab8_title.h` includes, so nothing else changed. `TitleStart_8c015fd6`
    and `var_menuState` are declared in both title headers (the unit's own
    header must declare its public functions). Archive: the strings'
    `const_` exports dropped, the C's `STATIC` symbols exported under
    `.AIFDEF UNIT_TESTING`, the two new labels added, its last string's
    end-of-section pad dropped. Undo: revert the commits.

142. **`FUN_8c0478ec` reads `var_8c2526b4` through a `size` pointer set in
    its first read (`n = *(size = &var_8c2526b4) >> 2;`), the second copy
    as `*size` and `*(unsigned int *) size`** (guesses, for review; Taken
    119's dead store goes). SHC merges repeated loads of a global in one
    block only if the block has no store, and every control-flow kill
    (`if`, `goto`, an inline `return; store;`) empties the scratch cache,
    which the ROM's picks rule out (Open); two different expressions over
    the same address register are not merged yet both load through r7.
    Written as a separate `size = &..;` the pointer takes priority 4 and r4
    (28); folded into the read it stays at 3, and the second copy gets the
    ROM's src r4, n r5, dst r6, the word r2: 4 -> 0. `unsigned int` is
    `Uint32`'s width (`(Sint32)`/`(long)` views also 0). Found by an agent
    (`naomi_wip/r10_picks/agent_o`). Unit 4 -> 0: every `0475c4` function
    matches. Undo: revert the commit.

143. **NAOMI's `0475c4` (libam `nlam`) builds from C**: its archive moved to
    `naomi/asm/matched/` (`naomi/tests.php` points the group there) and the
    NAOMI matching build matches. One more change for it: `FUN_8c04954c`
    sets `src` before `dst`, so `&var_8c252a58` is created first and the
    literal pool it shares with `FUN_8c049568` lists it first, as the ROM
    does (the per-function scorer erases symbols, so it showed 0 either
    way; the binary differed in those 8 bytes). The lint: the unit's 35
    SDK functions the game never calls, and the uncalled `FUN_8c0489e2`
    (was `NM_STATIC`; now public and declared in `0475c4.h`), are kept
    public in `check_private_decls.py`'s `KEEP_PUBLIC`, as NAOMI `jvs`'s
    are: SHC drops an uncalled static, and `NM_STATIC` is exported in
    every NAOMI build, so `check_naming` wants it declared. Undo: revert
    the commit.

144. **`cart`'s `nlaPFSBDecodeRead` keeps the raw read in a `data` local,
    narrows it inside the first store (`*dst++ = (word = (Uint16) data) >>
    8;`), and copies the limit in the `for` init (`for (i = 0, n = size /
    2; i < n; i++)`)**, and `cart` builds from C (its archive moved to
    `naomi/asm/matched/`; the NAOMI matching build matches). Under SHC 5.0
    the narrowing inside the store keeps the read in its own callee-saved
    register, r13 shared with LOW, and gives the ROM's prologue rank order
    (LOW r13, the bank r12 renamed to r0, 0x4001 r11, HIGH r10): 55 -> 13;
    the limit assigned after `i = 0` gives the ROM's `mov r6,r7` copy,
    leaving r6 for the word: 0 (`n` assigned before the `for`: 2). No guess,
    no use of the dead `addr` (as the counter it also matches). The lint:
    the uncalled `nlaPFSBAccessBank` is in `KEEP_PUBLIC`, as Taken 143's.
    Found by an agent (`naomi_wip/r10_picks/agent_p`). Undo: revert the
    commit.

145. **NAOMI's `04b1e4` (libjamma's `nlajfunc.c`) builds from C**: the 16
    reply handlers and `nlaJAMMAAckFunctionTable`, written from Sega's
    `nlajfunc.c` 1.10 (1.9's code), which rebuilds the unit byte-exact; the
    handlers take `jvs`' `JvsCursor` (the SDK's `NLAJ_ACK_INFO`, same
    layout) and the table drops the SDK's `(void *)` casts. Its archive
    moved to `naomi/asm/matched/` (`naomi/tests.php` points the group
    there) and the NAOMI matching build matches; dcdiff: D matches. The
    archive's raw `jammaAnyReq1DataAckFunc` (`LAB_8c04b328`, `.DATA.L`) is
    decoded, labelled and exported, so its test runs on both objects.
    Undo: revert the commit.

146. **NAOMI's `0c3510_syMmu` (Shinobi's `syMmu_`) builds from C**: its four
    functions, `sygMmuBuild` and `sygMmuVer`, written from Sega's leaked
    `SG_MMU/syMmu_.c` (the build string's `__DATE__`/`__TIME__` as the
    ROM's text), which compiles to the ROM's code under our SHC. The unit is
    the object whole: its CSG, unit `10dba4` until b9483356 merged it in.
    Sega built it with `-section=p=PSG,c=CSG,d=DSG,b=BSG`; the C gets the
    same names from `#pragma section SG`, as `235ca0_nj_buffers` gets
    `B32`. The types come from R10.1's `sg_mmu.h` (not in `shinobi.h`);
    `0c3510_syMmu.h` includes it and repeats its four prototypes, since
    `check_naming` looks for a public function's declaration in the unit's
    own header. The register macros (`REG_RD32`) and the `#if 0` arms are
    expanded or dropped. Its archive moved to `naomi/asm/matched/`, with
    `_sygMmuVer` labelled and exported and the string's label no longer
    exported; the tests give the MMU registers and arrays (P4) their
    values; the NAOMI matching build matches; dcdiff: CSG matches. Undo:
    revert the commit.

147. **NAOMI's `0a160c_sh4tmr` (Shinobi's `SH4TMR_`) builds from C**: its
    20 functions (two the static TMU1/TMU2 interrupt handlers), its four
    static callback words and `sygTmrBuild`, written from Sega's leaked
    `SG_SYTMR/SH4TMR_.C` (the build string's `__DATE__`/`__TIME__` as the
    ROM's text), which compiles to the ROM's code under our SHC. 77086e70
    carved the object whole into one unit (`carve.py` in
    `naomi_wip/sdk_src_match`): its code (`0a160c`), its CSG from the end of
    `10c824` and its BSG from the end of `338060`, all at `0a160c`'s place
    in the template; the matching build still matched. `#pragma section SG`
    as in Taken 146; the header includes `sg_sytmr.h` and `sg_tmr.h`, its
    API's two SDK headers; Sega's register macros stay, `USER_VECT` from
    `sg_int.h`. Its archive moved to `naomi/asm/matched/`, with the statics
    named as Sega's (exported under `UNIT_TESTING`), `_sygTmrBuild`
    labelled and exported and the string's label no longer exported. The
    callback arms of `syTmrInt1SetEx` and `syTmrGenSetInt` are untested:
    sh4objtest does not simulate `STC VBR`. NAOMI matching build matches;
    dcdiff: PSG, CSG, BSG match. Undo: revert the two commits.

148. **NAOMI's `0a088c_syChain` (Shinobi's `syChain_`) builds from C**: its
    seven functions, `sygChainBuild`, `sygChainVer`, `sygChainIsrPool` and
    `sygChainKeyTbl`, written from Sega's leaked `SG_CHAIN/syChain_.c` (the
    build string's `__DATE__`/`__TIME__` as the ROM's text). 1c11ae17
    carved it as Taken 147 did `SH4TMR_`, but out of the middle of `09ff98`
    (`syCache_`): what followed it there, `syIntCtrl_` and `sySq_`, became
    unit `0a0d50` with their CSG from the end of `10c824` and BSG from the
    end of `338060`, both units placed right after `09ff98`; the matching
    build still matched. `338060`'s `_var_8c3392b8` and `_var_8c3392c0`
    were `sygChainKeyTbl`'s VBLANK and HBLANK slots (768 bytes in all).
    Sega's `kamui.h` (Kamui 1) is R10.1's `kamui2.h`, which declares the
    same `kmSetVSyncCallback`/`kmSetHSyncCallback` and `PVOID`; it needs
    `_STRICT_UNION_`, as Sega's build defined it. Its `kmbase.h` defines
    `STATIC` too: `includes.h` now `#undef`s it and comes after the unit
    header. The four handlers only `syChainInit` installs are `STATIC`
    (Sega's are public; the archive exports them under UNIT_TESTING);
    `syIntBrkRteRte` (`shinobi.lib(syIntChkIsr_)`, in no SDK header) keeps
    Sega's local `extern`, allowlisted in `check_naming`'s
    `NO_HEADER_ALLOWLIST`. The release's empty `if` around a dropped
    `dbErrMsg` in `syChainDeleteHandler` stays: without it the code
    differs. Its archive moved to `naomi/asm/matched/`, with the C's data
    labelled and exported and the string's trailing pad dropped. Untested:
    the first or last handler of an event Kamui does not own (`USER_VECT`,
    `STC VBR`) and `syChainClx1Handler`'s IRL4 (Holly's registers at
    0xa05f6900 do not map). NAOMI matching build matches; dcdiff: PSG, CSG,
    BSG match. Undo: revert the two commits.

149. **NAOMI's `0a0f48_sySq` (Shinobi's `sySq_`) builds from C**: its four
    functions, `sygSqBuild`, `sygSqVer` and the three `sygSqMmu*Entry`
    arrays, written from Sega's leaked `SG_SQ/sySq_.c` (the build string's
    `__DATE__`/`__TIME__` as the ROM's text). c45fa491 carved it off the
    end of `0a0d50` (code, CSG and BSG), placed after it; the matching
    build still matched. The leak's `sySq_.src` is not a hand-written
    source: Sega's `MK.BAT` builds through `-code=asmcode`, and R10.1's SHC
    emits it from `sySq_.c` line for line, but for the date. The unit takes
    `syMmuAddEntry`/`syMmuDeleteEntry` from `0c3510_syMmu.h` (Sega's
    `sg_Mmu.h` through it); `REG_RD32` is expanded, the `#if 0` arms
    dropped, as in Taken 146. Its archive moved to `naomi/asm/matched/`,
    with the C's data labelled and exported and the string's trailing pad
    dropped. NAOMI matching build matches; dcdiff: PSG, CSG, BSG match.
    Undo: revert the two commits.

150. **NAOMI's `0c45e4_mpapi` (Shinobi's `MPAPI_`) builds from C**: the
    Maple driver's API, its 37 functions and `_mpdrv_dbg_out` written from
    Sega's leaked `KAEDE/MPAPI_.C`. 94246b2b carved it off the end of
    `0c3f50` (code), `10dc28` (CSG) and `34f164` (BSG), with its DSG
    (`_mpdrv_dbg_out`) off the head of `1195c0`; the rest of `1195c0` went
    to a new unit `1195c4`, placed after `0c45e4_mpapi`, which goes after
    `0c3f50`. The matching build still matched. Of the gap unit's six
    unnamed labels, `FUN_8c0c4700`, `FUN_8c0c490e` and `FUN_8c0c4a12` were
    `mpdrv_init_ex`, the static `frame_make` and `mpdrv_frame_send`
    (renamed in `0a75f4`, which calls the first and last), and
    `mpdrv_get_lastsendaddr` sat unlabelled as data after
    `mpdrv_get_optimize`. `FUN_8c0c3f50`, `FUN_8c0c4312` and
    `FUN_8c0c433a` stay in `0c3f50`: another object, whose CSG is the
    "RMC Version 0.90 1999-06-25 SEGA SEGAKATANA" string left in `10dc28`
    and whose BSG is `34f164`'s `var_8c34f164`; it is in no leak or SDK
    library here. NAOMI's `MPAPI_` differs from the leak twice:
    `mpdrv_init` and `mpdrv_init_ex` write 0x615540ff to RAMPRT (the
    leak's, and `mpdrv_exit`'s, 0x6155404f), and `frame_make` skips device
    A0. Sega's `mpdrv.h`/`mpglobal.h` are KAEDE-private: the unit header
    carries what `MPAPI_` uses of them (the types, the public functions,
    `mpgbl_`'s and `mpdrv_`'s symbols); `_mp_SemaphoreAddress` comes from a
    new `0c4fa4.h` (`MPSMP_`, asm) and `kdgGunModeTimeout`, a local extern
    in Sega's source, from a new `10d0ac.h` (`Kdapi_`'s data, asm).
    `mpdrv_exit` casts `syTmrDiffCount` to `long`: Sega's source has no
    prototype for it, so it compares signed. `mpdrv_get_device` is
    `STATIC` (only `MPAPI_` calls it here); `mpdrv_get_version` and
    `mpdrv_get_lastsendaddr`, uncalled, are KEEP_PUBLIC. Its archive moved
    to `naomi/asm/matched/` with the C's names, the string's label
    unexported and its trailing pad dropped. Untested: past
    `GETSMP` (`TAS.B`, which sh4objtest does not simulate), i.e. most of
    `mpdrv_frame_send` and `mpdrv_frame_recv_pre`'s success, and
    `mpdrv_exit`'s second timeout (its DMAST write ends the wait in
    memory). NAOMI matching build matches; dcdiff: PSG, CSG, DSG, BSG
    match. Undo: revert the two commits.

151. **NAOMI's `076b5c_gdfsif` (Shinobi's `GDFSIF_`) builds from C**: the
    GD file system's calls through its interface table, 21 functions and
    `gdl_fs_lif`, written from Sega's leaked `SG_GD/GDFSIF_.C`. NAOMI's
    object lacks the leak's `gdFsGetToc` and its six `gdFsDa*` (CD-DA)
    functions; without them the leak's code is the ROM's byte for byte.
    It starts the code gap unit, so `FUN_8c076b5c`, `FUN_8c076ba0` and
    `FUN_8c076c48` were `gdFsReadW`, `gdFsInitOvl` and `gdFsGetDirInfo`
    (renamed in `0756d8` and `09b9a4`), and ten more sat unlabelled as
    data (decoded in the archive). d9654cec carved it with its DSG
    (`gdl_fs_lif`, from the middle of `1131c4`): the code from `syHwInit`
    on and `1131c4`'s DSG after `gdl_fs_lif` became unit `076d4c`, placed
    after `076b5c_gdfsif`; the matching build still matched. `076d4c`'s
    `FUN_8c076dd6`, `FUN_8c076de6` and `FUN_8c076e00` are `Syhw_`'s
    `syHwCacheFinish` and statics `p2_cache_set` and `hwInit` (diff 0
    against the leaked `SG_SYHW/Syhw_.c`). The unit header carries
    `struct GDS_FS_LIF` from Sega's private `gdfs.h` and the six functions
    no SDK header declares (uncalled here: KEEP_PUBLIC);
    `gdg_fs_lif_tbl`, a local extern in Sega's source, comes from a new
    `10c080.h` (`GDFS_`'s CSG, asm). Its archive moved to
    `naomi/asm/matched/` with the C's names. NAOMI matching build matches;
    dcdiff: PSG, DSG match. Undo: revert the two commits.

152. **NAOMI's `0a76b0_kdapi` (Shinobi's `Kdapi_`) builds from C**: KAEDE's
    `kd*` API, its 63 functions and data written from Sega's leaked
    `KAEDE/Kdapi_.c`. The ROM's object is the leak's byte for byte but for
    its build string, "kd Ver 1.48KUNOICHI2 Build:Dec 01 1999 14:49:43":
    `match.py`'s one difference, in `kdRecvFrame`, is `MULU` against
    `MULU.W`, one instruction under two names. 25ad2878 carved it off the
    end of `0a75f4` (code), `10d0ac` (CSG) and `113550` (DSG, `kdgBuild`;
    the word before it stays) and out of the middle of `341b34` (BSG): what
    followed it there, Ninja's `_nj_*`, became unit `3424fc`, placed after
    `0a76b0_kdapi`, which goes after `0a75f4`; the matching build still
    matched. Of the gap unit's unnamed labels, `FUN_8c0a780c`,
    `FUN_8c0a784e` and `FUN_8c0a7bf6` were the statics `copy_device`,
    `init_sub` and `trigger`, and `kdGetVersion` and `kdGetSystemInfo` sat
    unlabelled as data (decoded in the archive); `kdgSystemInfo` was three
    labels. `FUN_8c0a75f4`-`FUN_8c0a76a4`, left in `0a75f4`, are another
    object: an interrupt-masked lock (init, take, give, an empty finish)
    over `341b34`'s `var_8c341f24`, whose CSG is `10d0ac`'s head, the
    build string "knG1Smph Ver 1.00 Build:Jun 25 1999 18:34:17". NAOMI's
    `syHwInit` and `syHwFinish` call its init and finish (the leaked
    `Syhw_.c` does not), `pdvib_` and `0c3f50` its take and give; it is in
    no leak or SDK library here. The `mpglobal.h` macros both KAEDE units
    use (`GETSMP`/`RELSMP`, `REG_*`, `MP_CMD_*`) moved from
    `0c45e4_mpapi.c` to its header, which now also declares the
    `mpdrv_set_*` and `mpdrv_setcmd*` that `Kdapi_` and `nlam` call
    (`mpdrv_setcmd_force` with `MPDRV_.C`'s signature: Sega's `Kdapi_.c`
    calls it unprototyped). A new `0a76b0_kdapi.h` declares
    `kdgGunModeTimeout` (replacing `10d0ac.h`) and `kdDevGetVibrationInfo`
    (`pdvib_` calls it; `kaede.h` lacks it). `0475c4`'s stand-in
    `0a75f4.h` (`KdDevice` and `int` signatures for `kdGetDevice`,
    `kdGetStatus`, `kdSetHandler`, and `mpdrv_`'s `mpdrv_setcmd`) is gone:
    `nlam` takes `kaede.h` and `0c45e4_mpapi.h` and reads `recvdata` for
    `data_0x08`, its bytes unchanged. The four handlers `init_sub`
    installs, and `kdExecGun`, are `STATIC` (Sega's are public; the
    archive exports them under UNIT_TESTING). `kdExitSystem` deletes
    `kdgChID[4]`, past the array (`kdgHandler[0]`), and never `kdgChID[0]`:
    Sega's, kept. Its archive moved to `naomi/asm/matched/` with the C's
    names, `devno`'s and the two strings' labels unexported and the build
    string's trailing pad dropped. Untested: all twelve `kd*Ex` (`GETSMP`'s
    `TAS.B` comes first); what touches Holly's registers (0xa05f....),
    which sh4objtest does not map: `kdDmaEndHandler1` and `kdExitSystem`
    whole, `kdVbOverHandler`'s ISTNRM write, `kdSendFrame` past the gun
    hand-over, `kdRecvFrame` past `mpdrv_frame_recv_main`; and `kdExecGun`
    past its no-gun return (it writes through a P2 address). NAOMI matching
    build matches; dcdiff: PSG, CSG, DSG, BSG match. Undo: revert the two
    commits.

153. **NAOMI's `073a38_syMalloc` (Shinobi's `syMalloc_`) builds from C**:
    `syMalloc`, `free` and the rest of the heap's 16 functions,
    `sygMallocIF` and its data written from Sega's leaked
    `SG_MALOC/syMalloc_.c` (the build string's `__DATE__`/`__TIME__` as the
    ROM's text). The ROM's object is the leak's byte for byte: `match.py`'s
    three differences in `syMalloc_default_malloc` were its unreachable
    epilogue left as raw words. 81593a4c carved it off the end of `073374`
    (code, after `PDMAIN_`), `10beec` (CSG) and `3296d8` (BSG), placed
    after `073374`; the matching build still matched. `syRealloc`,
    `realloc`, `syCalloc` and `calloc` sat unlabelled as data (decoded in
    the archive; `scripts/decode_raw.py` now reads a PSG section too), and
    `var_8c329c84`-`var_8c329c8c` were the statics `brk`, `heapSize` and
    `heapStart`. `UNIFIED_MALLOC`'s dead arms (`syMorecore`, `sySbrk`,
    `sbrk`) are dropped; two of Sega's dead forms stay, since without
    either the code differs: `syMalloc_default_realloc`'s `if (0)`
    shrink-in-place arm and the `set_imask` after
    `syMalloc_default_malloc`'s endless loop. The four
    `syMalloc_default_*` only `sygMallocIF` points at are `STATIC` (Sega's
    are public; the archive exports them under UNIT_TESTING). Its archive
    moved to `naomi/asm/matched/` with the C's names, the string's label
    unexported and its trailing pad dropped. Sega's bugs kept:
    `syMalloc_default_realloc` copies the old block's header-counted size
    and, moving the data up, copies downward from the data's start;
    `syMalloc_default_calloc`'s byte loop restarts at the last word, so it
    zeroes bytes only for a size under 4. NAOMI matching build matches;
    dcdiff: PSG, CSG, BSG match. Undo: revert the two commits.

154. **NAOMI's `0a0d50_syIntCtrl` (Shinobi's `syIntCtrl_`) builds from C**:
    `syIntInit`, `syIntEnableInt`, `sygIntBuild` and `sygIntVer` written
    from Sega's leaked `SG_INT/syIntCtrl_.c` (the build string's
    `__DATE__`/`__TIME__` as the ROM's text). The ROM's object is the
    leak's byte for byte. Its carve: once Taken 148 and 149 had cut
    `syChain_` and `sySq_` out, `0a0d50` held only `syIntCtrl_` (code, and
    CSG from `10c824`'s end; no BSG); 230bacb4 renamed it
    `0a0d50_syIntCtrl`, and 820884fe named its pool words for
    `syIntISRRTE`/`syIntISRBottom` and the like, which share addresses in
    `shinobi.lib(syIntIsr_)`. The matching build still matched.
    `syIntEnableInt`, `ChBL` and `cacheOCBP` are Sega's `#pragma
    inline_asm` functions, kept as written (c9978c21 builds the file
    through `-code=asmcode`); the `#if 0` CodeWarrior arms are dropped.
    The `syIntIsr_` symbols the unit uses (the handler blocks it copies to
    VBR+0x000/0x100/0x400/0x600, the master ISRs, the nesting state) keep
    Sega's local declarations, allowlisted in `check_naming`'s
    `NO_HEADER_ALLOWLIST`; `check_naming` now also reads a
    function-pointer `extern` (`Void (*syIntMastISR)(Uint32)`), which it
    took for a declaration of `Void`. The header only includes `sg_Int.h`,
    which declares both functions. Its archive moved to
    `naomi/asm/matched/` with the C's names, `syIntEnableInt`'s alignment
    NOP and trailing `RTS`/`NOP` decoded and the string's label unexported
    (the string fills its last word: no pad to drop). Untested: everything
    in `syIntInit` from the first `STC VBR` (the copies, the `OCBP`
    purges, `USER_VECT`, clearing SR.BL), and `syIntEnableInt`'s SR write,
    which sh4objtest does not expose. NAOMI matching build matches;
    dcdiff: CSG matches. Undo: revert the commit (and 230bacb4, 820884fe).

155. **NAOMI's `076d4c_syhw` (Shinobi's `Syhw_`) builds from C**:
    `syHwInit`, `syHwInit2`, `syHwFinish`, `syHwCacheFinish`,
    `p2_cache_set`, `hwInit` and their data written from Sega's leaked
    `SG_SYHW/Syhw_.c` (Ver 1.07), changed to what NAOMI's build of it
    does. d3fbd33d carved it off the head of `076d4c` (code, and
    `sygIntStack`, the first word of its DSG) and out of `10c080`'s CSG
    (8c10c14c-8c10c45c, after `GDFS_`'s data); `076d4c`'s rest became
    `076e8c` (`syBtExit`, `syCblCheckCable`, ...) and `10c080`'s CSG tail
    `10c45c` (their build strings and data on), both placed after
    `076d4c_syhw`; the matching build still matched. NAOMI's object
    differs from the leak in four places, all reproduced: the build string
    is "syHwKn Ver 1.02 Build:Dec 01 1999 14:46:54"; `syHwInit` calls
    `FUN_8c0a75f4` between `syCacheInit` and `syTmrInit`, and `syHwFinish`
    `FUN_8c0a76a4` before `sySqFinish` (the init and empty finish of
    the "knG1Smph" lock, Taken 152); `syHwInit2` ends with
    `syG2DmaSetProtect(0x0c000000, 0x0dffffff)`, setting G2-DMA's area
    protection to NAOMI's 32 MB of main memory (after `sygHwRegs`'s
    0x46597f00).
    `match.py`'s 16 differences are these calls; `sygHwRegs` and the rest
    are the leak's. `syG2DmaSetProtect` (`shinobi.lib(sy_g2_dma_set_protect_)`,
    returning 0) is in no SDK header: a local `extern`, allowlisted in
    `check_naming`'s `NO_HEADER_ALLOWLIST`. The lock's functions keep
    their placeholders, declared in a minimal `0a75f4.h`: Sega's NAOMI
    builds mark the object's name with "Kn" (`syHwKn`, `syBtKn`,
    `syCblkn`) but name its functions without it (`syHwInit`), so
    "knG1Smph" fixes no function prefix. `syHwCacheFinish`, public in
    Sega's, is `STATIC`, as `check_private_decls` wants of a function only
    its unit calls; it and the two statics are exported from the archive
    under UNIT_TESTING. The `#if 0` arms are dropped. Its archive moved to
    `naomi/asm/matched/` with the C's names, the string's trailing pad
    dropped. Untested: `hwInit`'s `sygHwRegs` writes (Holly's registers do
    not map). NAOMI matching build matches; dcdiff: PSG, CSG, DSG match.
    Undo: revert the two commits.

156. **NAOMI's `076e8c_syBt` (Shinobi's `SG_SYBT_`, NAOMI's "syBtKn"
    rewrite) builds from C**: `syBtExit` and `sygBtBuild` written from the
    ROM. NAOMI's object is not the leak's `SG_SYBT/SG_SYBT_.C` (Ver 1.06)
    edited but a file of its own, "syBtKn Ver 1.03 Build:Aug 17 1999
    16:13:26", in no leak; only Sega's names (`syBtExit`, declared by the
    SDK's `sg_sybt.h`, and the `sygBtBuild` pattern) carry over.
    `syBtExit` calls `FUN_8c04b1ac` (which copies a 0x60c-byte routine to
    0xadfff000 and runs it) and tail-calls `nlaJumpTestMode`, where the
    leak's ran the boot ROM's GUI/Mai(3)/Maigo; there is no
    `syBtCheckDisc`. The build string is a `const char[]` in CSG (no
    pointer). `match.py`'s 22 differences are the different body. The
    NAOMI SDK's `shinobi.lib(sg_sybt_)` is the DC build (Ver 1.06), no
    help. 9ab42b2b carved it off the head of `076e8c` (code) and `10c45c`
    (CSG, its string); the matching build still matched. `FUN_8c04b1ac`
    keeps its placeholder, declared in a new minimal `04b1ac.h`;
    `nlaJumpTestMode` comes from `0475c4.h`. Its archive moved to
    `naomi/asm/matched/` with `sygBtBuild` labelled and the string's
    trailing pad dropped. NAOMI matching build matches; dcdiff: CSG
    matches. Undo: revert the two commits.

157. **NAOMI's `076ea4_syCbl` (Shinobi's `sg_syCbl`, NAOMI's "syCblkn"
    rewrite) builds from C**: `syCblCheckCable`, `syCblCheckBroadcast`,
    `syCblCheck` and `sygCblBuild` written from the ROM. Like Taken 156's
    syBtKn, NAOMI's object is a file of its own, "syCblkn Ver 0.01
    Build:Sep 29 1999 12:05:55", in no leak, not the leak's
    `SG_SYCBL/sg_syCbl.c` (Ver 1.10) edited: `syCblCheckCable` calls
    `nlaGetBootFlag` and returns VGA (0) when `nlaGetSystemFlag()`'s word
    at +0x0c (`SystemSettings.field_0x0c`, the display mode) is non-zero,
    else RGB (2), where the leak's read the cable bits off PDTRA (its
    `syCblCheckCableType` is gone); the function at 8c076ec6 returns 0
    (NTSC); `syCblCheck` at 8c076eca is the leak's `SG_SYCBL/sg_syBrd.c`'s
    as written, which on DC is a separate object (`sg_syBrd`) -- NAOMI's
    reaches both others by `bsr`, so one file. The build string's pointer
    is non-const, in DSG (8c1131d8), the string in CSG. `match.py`'s 15
    differences are `syCblCheckCable`'s body; the two later functions
    were raw words it never saw. For review: the name
    `syCblCheckBroadcast` for 8c076ec6 is a guess, from `syCblCheck`
    calling it where `sg_syBrd.c`'s does and the SDK's `sg_sycbl.h`
    declaring it; nothing in the ROM names it.
    15aa56d4 carved it out of `076e8c` (all
    its code left, the first word of its DSG) and `10c45c` (CSG, the
    string); `076e8c`'s DSG rest (Ninja's data from 8c1131dc) became
    `1131dc`, placed after it; the matching build still matched. The
    SDK's `sg_sycbl.h` (through `shinobi.h`) declares all three
    functions and the enums; the nla functions come from `0475c4.h`.
    Its archive moved to `naomi/asm/matched/` with the raw words decoded
    to `syCblCheckBroadcast`/`syCblCheck`, `sygCblBuild` labelled (its
    string's label left unexported) and the string's trailing pad
    dropped. NAOMI matching build matches; dcdiff: PSG, CSG, DSG match.
    Undo: revert the two commits.

158. **NAOMI's `0a6344_pdvib` (Shinobi's `PDVIB_`) builds from C**: the
    vibration pack's `pdVib*` (`pdVibIsReady` to `pdVibGetDirection`, 9),
    `pdgVibBuild`, `pdgVib` and the two tables written from Sega's leaked
    `SG_PDVIB/PDVIB_.C`. The leak is Ver 2.01 (2000/2/15); NAOMI's build
    string reads "pdVib Ver 1.02 Build:Apr 26 1999 16:55:32", and Ver
    1.02 is the leak without 2.01's one change, its release note's
    frequency floor: `pdVibStart` sends `param->freq` as given and
    `pdVibSetUnitInfo` reports `data[2]` as `min_freq` as read, where 2.01
    raises anything under 15 to 15. `match.py`'s 95 differences are those
    two clamps; with them dropped the C object's PSG is the ROM's byte for
    byte. 5846ae35 carved it off the head of `0a6344` (code; the rest,
    from 8C0A678C, is another object), `10cdd4` (CSG; the word at
    8C10CE28, a pointer to the next build string, stays) and `341b34`
    (BSG), placed before `341b34`, ahead of the remainders in all three
    sections (no PSG between); the matching build still matched.
    `const_8c10ce00`/`const_8c10ce18` were the statics `rootdev` and
    `dirtbl`. `pdVibSetUnitInfo` (called only by the two callbacks) and
    `pdVibEnumUnitCallback` (installed by address) are `STATIC`; the
    uncalled `pdVibGetUnitInfoCallback` (no `pdVibGetUnitInfo` installs
    it, in 2.01 either) stays public, declared in the unit's header and
    listed in `check_private_decls`' KEEP_PUBLIC: SHC drops it when static
    and the build differs. `kdDevGetVibrationInfo` comes from
    `0a76b0_kdapi.h`, the rest from `kaede.h`. Its archive moved to
    `naomi/asm/matched/` with the statics' names (exported, with the two
    static functions, under UNIT_TESTING); the build string fills its last
    word, no pad. Untested: `pdVibEnumUnitCallback` with no `enumfunc`,
    where Sega's `ret` is read uninitialised (R12, the caller's). NAOMI
    matching build matches; dcdiff: PSG, CSG, BSG match. Undo: revert the
    two commits.

159. **NAOMI's `073374_pdmain` (Shinobi's `PDMAIN_`) builds from C**: the
    controller library's `pd*` (`pdInitPeripheral` to `pdGunSetCallback`,
    22), its five statics (`_pd_peripheral_set_null`,
    `_pd_peripheral_set_data`, `convert_support`, `_pd_peripheral_set_id`,
    `_pd_peripheral_error`), `pdgBuild`, `pdgGunHandlerNo`,
    `pdgAutoServer` and the bss written from Sega's leaked
    `SG_PAD/PDMAIN_.C`, as is. The leak is Ver 1.50 (1999/5/27); NAOMI's
    build string reads "pd Ver 1.50 Build:Jun 17 1999 10:27:56", a later
    build of the same source: the C object's PSG, CSG and BSG are the
    ROM's byte for byte (the code is R10.1's `pdmain_`, Taken 90).
    `match.py`'s 107 differences were `pdExecPeripheralServerUser`, which
    `pdExecPeripheralServer` reaches by a tail `BF` and the gap unit left
    unlabelled inside it; the unit's 17 later functions were raw words.
    69430d2d carved it whole: `073374` (code, all `PDMAIN_` since Taken
    153), `10beec` (CSG) and `3296d8` (BSG) became `073374_pdmain` at
    `073374`'s place (nothing between them has CSG or BSG); the matching
    build still matched. Taken 102's names `___pd_peripheral_set_id`/
    `___pd_peripheral_error` had one underscore too many (1.42J's
    exports are `__pd_peripheral_*`, the C names `_pd_peripheral_*`);
    `FUN_8c0734f2`, `FUN_8c073530`, `FUN_8c0736c4`, `const_8c10bf20`,
    `var_8c329c2a` and `var_8c329c42` were `_pd_peripheral_set_null`,
    `_pd_peripheral_set_data`, `convert_support`, `_pd_devname_null`,
    `old_l` and `old_r`;
    `pdGunGetLatchedPort`'s local `portno` (8C10BF2C) keeps a placeholder
    label, unexported. The SDK's `sg_pad.h` and `kaede.h` declare every
    public function and every `kd*` it calls. Its archive moved to
    `naomi/asm/matched/` with the raw words decoded and labelled, the
    statics exported under UNIT_TESTING and `old_r`'s trailing pad
    dropped. Every path is tested; `_pd_peripheral_set_id` reads `ctl`
    uninitialised when the device has no controller function (Sega's),
    which its test seeds. NAOMI matching build matches;
    dcdiff: PSG, CSG, BSG match. Undo: revert the two commits.

160. **NAOMI's `0756d8_gdfs` (Shinobi's `GDFS_`) builds from C**: the GD
    file system's 28 functions (`gdFsGetLE4` to `gdFsIsTrayOpenG`, the
    `gdFs*G` behind the interface table among them), `gdgFsBuild`,
    `gdg_fs_lif_tbl`, `gdg_fs_pvd`, `gdg_fs_def_tmode`, its DSG, BSG and
    DSGLH `gdg_fs_libhdl`, written from Sega's leaked `SG_GD/GDFS_.C`. The
    leak is Ver 1.09 (1999-11-25); NAOMI's build string reads "rmFs Ver 1.07
    Build:Apr 22 1999 12:49:33", a NAOMI build of 1.07 (1.42J's `gdfs_` is
    "gdFs Ver 1.07 Build:Mar 03 1999"). Against the leak it has `USE_OVLIB`
    on (1.42J's DSGLH handle, Taken 91), `DDS_SYSTEM` off (no `gdFsLockDir`,
    `ddswk`), no `gdFsGetToc` or `gdFsDa*` (their table slots NULL, as Taken
    102 found), no `TOCCHK` arm in `gdFsGetStatG` (1.09's CD-DA pause
    workaround, with its statics `a`, `b`, `c`), and `gdFsReinitG` doesn't
    clear `istray` (1.42J's doesn't either); with those the C object's PSG,
    CSG, DSG, DSGLH and BSG are the ROM's byte for byte. The one NAOMI
    change: `gdFsReqDrvStatG` reopens the system handle and marks it
    complete and idle (`gdchn` 0, `stat` `GDD_STAT_COMPLETE`, `act` IDLE),
    returning `GDD_ERR_OK`, where 1.07's asks the drive for its subcode; its
    form is a guess (review). `match.py`'s 143 were these (`gdFsReqDrvStatG`
    79, `gdFsLoadDirG` 58, `gdFsReinitG` 4) plus `gdFsIsTrayOpenG`'s 2, a
    register choice the `gdFsDa*` functions' presence shifts; the five
    unlabelled functions (`gdFsCheckMedia`, `gdFsGetStatG`,
    `gdFsHdlG1DmaEnd`, `gdFsHdlExecServer`, `gdFsInitSub`) weren't counted.
    55b5e97c carved it: `0756d8` (code, all `GDFS_`), `10c080` (CSG),
    `1131c4` (DSG), `02113c` (DSGLH) and `32a2c0`'s first 32 bytes
    (`gdg_gdcver`) became `0756d8_gdfs`; `32a2c0`'s rest (`076fe4`'s B)
    became `32a2e0`, its template line moved after `0756d8_gdfs` (no BSG
    between); the matching build still matched. `10c080`'s last 16 bytes are
    `GDFSIF_`'s CSG, not `GDFS_`'s: 1.42J's `gdfsif_` CSG is exactly that
    GUID (`gdl_fs_lid`, declared outside `USE_OVLIB` there and unused),
    1.42J's, 1.55J's and R10.1's `gdfs_` CSG end at the build string, and
    SHC emits that literal last; `gdfshn_` between has no CSG. They moved to
    `076b5c_gdfsif`'s archive and C. The unit header carries what `GDFS_`
    and `GDFSIF_` use of Sega's private `gdfs.h` (`struct GDS_FS_LIF`, moved
    from `076b5c_gdfsif.h`, `GDD_FS_LID`), `gd_ctl.h` (`struct GDS_DCF`),
    `gdDec.h` and `gdfs_dir.h` (the `gdfshn_`, `gdfsdir_`, `gdDec_` members'
    functions); `10c080.h` is retired. Sega's `gdFsGetGdDcf` and
    `gdGdcG1DmaEnd` are the still-unnamed `FUN_8c0a7084` and `FUN_8c0a69e2`
    (Taken 102 left the first unnamed), declared by new stand-in headers
    `0a6e14.h` and `0a6344.h`. The `gdFs*G` functions only the table
    installs are STATIC; `gdFsGetLE4` and `gdFsReadWG` are called by
    `shinobi.lib`'s `gdfsdir_`, which `check_private_decls.py` doesn't read:
    KEEP_PUBLIC. Its archive moved to `naomi/asm/matched/` with the C's
    names, the statics exported under UNIT_TESTING, the two literals
    unexported and the build string's pad dropped. Every function is tested,
    both objects. NAOMI matching build matches; dcdiff: PSG, CSG, DSG,
    DSGLH, BSG match (`076b5c_gdfsif`: PSG, CSG, DSG). Undo: revert the two
    commits.

161. **NAOMI's `09ff98_syCache` (Shinobi's `syCache_`) stays asm**: the
    leak's `SG_CACHE/roundnear/syCache_.src` is Sega's hand-edited asm for
    it (its `syCache_.c`'s asmcode with hand-written parts), so it is not
    decompiled. NAOMI's object is that file's Ver 1.52 ("syCache Ver 1.52
    Build:Jul 22 1999 18:55:18") byte for byte: PSG (assembled with asmsh,
    pool relocations masked) and CSG. The carve moved `10c824`'s CSG tail
    (8C10CC44: `sygCacheBuild`, `sygCacheVer`, the build string) and
    `338060`'s BSG tail (`_var_8c338064`, 0x14) into `09ff98`, renamed
    `09ff98_syCache` (template line too); nothing with CSG or BSG sits
    between those units and `09ff98`. The raw words are decoded and the
    leak's names labelled: `syCacheOCI_P2_`, `syCacheMOVCAL`,
    `syCacheAllocCacheRAM`, `syCacheFreeCacheRAM` (raw words before),
    `sygCacheBuild`, `sygCacheVer`, and the BSG's statics `syCacheAllocPtr`
    and `syCacheAllocEntry` (unexported, as the string). The `FUN_`s are the
    leak's unnamed local labels (its P2 helpers) and keep their
    placeholders. A comment line at the top names the source. `0c4fa4`
    (`_mp_Semaphore*`, the leak's `KAEDE/MPSMP_.SRC`) stays asm for the same
    reason. NAOMI matching build matches. Undo: revert the commit.

162. **NAOMI's `0c2f6c_sd_sys_set_err_callback`,
    `0f9f74_sd_drv_midi_set_speed`, `0fa0b8_sd_drv_pstm_set_pitch` and
    `09f230_sd_memblk_get_stat` (sg_sd's members of those names) build from
    C, written from the ROM**: one function each, in no leak. NAOMI's sg_sd
    is "sd for Dreamcast Ver 2.02.01 Build:Nov 27 1999" (`sdgBuild`), between
    1.55J's 2.00.03 and R10.1's 2.02.02. `sdDrvMidiSetSpeed` is 1.55J's
    `sd_drv_midi_set_speed_` byte for byte and `sdDrvPstmSetPitch` 2.00J's
    (Taken 93); R10.1's differ (speed times 4, no pitch range check).
    `sdSysSetErrCallback` stores the callback without R10.1's `sdgWrkPtr`
    check and returns nothing (R0 is left at the field offset), so the C has
    no `return` under `sg_sd.h`'s `SDE_ERR`. `sdMemBlkGetStat` runs
    `sdMemBlkServer` first when entered at IMASK 15, which neither 1.55J's
    (no masking) nor R10.1's does. Only these bytes match: the host command
    is a function-local static (`hostCmd`; at file scope SHC addresses its
    fields off one base), and the error exits are `goto end` with an empty
    `if (err) goto end;` before the label (its test is the ROM's doubled
    `TST`); `sdDrvPstmSetPitch` reads the port number into a `Sint32` first
    (else `MULS.W` for the ROM's `MUL.L`). 4dea7630 carved them: `0c2f6c`
    and `09f230` renamed, `0f9f74` and `0fa0b8` merged with their BSG
    (`37bffc`, `37c024`, the line before each). For review:
    `naomi/src/sg_sd_private.h` stands for Sega's private sound-library
    header (no leak): the host command, the port, the PCM stream port's
    work (0x2A0 bytes, `slotCount` +9, `slotNo` +0x21C) and `sdgWrkPtr`'s
    work (`pstm` +4, `errCallback` +0x438), laid out from the ROM under our
    names, and the R10.1 members' functions they call (`sdHostCmdSet`,
    `sdSysErrTrap`, `sdMemBlkCheck`, `sdMemBlkServer`); `sdgWrkPtr` comes
    from a stand-in `1133e0.h` (its still-asm owner). The `sdDrv*` take an
    `SDS_PORT *` (what a handle points at; its first byte the port number).
    `sdDrvMidiSetSpeed` is in `check_private_decls`' KEEP_PUBLIC: NAOMI
    links no `sdMidiSetSpeed` to call it. The archives moved to
    `naomi/asm/matched/` with the BSG labelled `_hostCmd` (unexported; the
    tests find the C's through its debug symbol) and its field labels folded
    into offsets. Every path is tested. NAOMI matching build matches; dcdiff:
    PSG, BSG match. Undo: revert the two commits.

163. **NAOMI's `0f9d20_sd_memblk_end_transfer_handller` (sg_sd's
    `sd_memblk_end_transfer_handller_`) builds from C, written from the
    ROM**: `sdMemBlkEndTransferHandller`, in no leak. Under IMASK 15, a
    block not yet finished is marked finished, its callback run, the work's
    transferring flag cleared and end count raised, and the next queued
    block popped and started by CPU or DMA as the work's transfer mode says
    (+0x7C, R10.1's `sdMemBlkGetTransferMode` reads it there). R10.1's also
    times the transfer (`syTmrGetCount`); 1.55J's is 0xC0 bytes; NAOMI's is
    0xB0 and matches neither. Only the `goto end` form matches (the
    `if`-nested one swaps R2/R3 throughout), as Taken 162's. Where R10.1's
    calls `sdMemBlkDmaTransfer` NAOMI's calls `FUN_8c0c1fbc` (`0c1fbc`,
    still asm; stand-in `0c1fbc.h`; see Open). `sg_sd_private.h` gains the
    work's three memory-block fields and the four `sd_memblk_*` members'
    functions it calls. 14b9735e carved it (a rename). Its archive moved to
    `naomi/asm/matched/`. Every path is tested. NAOMI matching build
    matches; dcdiff: PSG matches. Undo: revert the two commits.

164. **`072c18` and `329688` are R10.1's `sd_midi_set_pitch_` and
    `sd_midi_set_vol_`, now linked from `sg_sd.lib`**: `072c18`'s two
    functions are 2 x 0xB4 bytes and `329688` 2 x 0x14 of BSG (each
    member's host command), byte-identical to the two R10.1 members with
    relocations masked (the sg_sd agent's comparison, Taken 162's session).
    The bootstrap had left them unlinked because their BSG was not where
    the order put them; with each member one input at `329688`'s and
    `072c18`'s adjacent template lines, both sections land in place and
    the NAOMI matching build matches. The two gap units are deleted.
    Undo: revert the commit.

165. **Library-side sweep for R10.1 members to link: eleven more linked**.
    Every R10.1 member (all `Libraries/*.lib`, `cri_adxs` extracted with
    R10.1's `lbr`) whose code, relocations masked, lies inside a gap unit,
    then its relocation targets checked against the map and its data
    against the ROM; data-only members placed by their export names. Each
    linked one is one input, its pieces carved out of the gap units, and
    the NAOMI matching build matches:
    - `asinf` (sh4nlfzn) for `04af84`: one of 68 identical math stubs, told
      apart by its call to `__in_asins`.
    - `njSetFogColor_`, `njSetFogTable_` (ninja) for `09647c`: the game
      calls both by these names; `njSetFogTable_`'s jump goes to
      `kmSetFogTable` (`njSetFogDensity_`'s would not).
    - `mpsmp_` (shinobi) for `0c4fa4`; `_mp_SemaphoreAddress` is now
      declared in `0c45e4_mpapi.h` (Sega's mpglobal.h has it) and
      `0c4fa4.h` is gone.
    - `adx_fcch` (cri_adxs): `09b9a4`'s last 0x30C bytes and its CSG word
      at 8C10C998 in `10c824`; `10c824`'s CSG after it went to the new
      `10c99c`, right after the member.
    - `sd_pstm_set_use_slot_num_` (sg_sd): `1099f0`'s
      `sdPstmSetUseSlotNum` and the sixth of `37dfcc`'s seven 0x14-byte
      host-command slots (one per Set member with a BSG, in order; nothing
      references it); `sdPstmSetVol` and the seventh slot went to the new
      `10a290`, after it.
    - `njGlobal_` (ninja): its DSG is `113568`'s first 0x70 bytes, its
      DSG32, BSG and BSG32 the whole of `119980`, `3424fc`, `37e080`; one
      input just before `113568`.
    - Data-only members, whole units: `sd_global_variable_` (sg_sd) for
      `1133e0` and `338060`; `sd_buffer_` (sg_sd) and `sy_g2_variable_`
      (shinobi) for `34464c` (their two BSGs back to back) and `1195b4`;
      `njModelGlobal_` (ninja) for `37ef60`.

    Refused: NAOMI Kamui's `kmglobal`, `kmimem`, `kmvtxbuf`, `tactrl`
    (same bytes, but every reference to `_kmiDeviceExtension` lands 4
    bytes short of NAOMI's: NAOMI libkamui's `internal_` has it at 0);
    `kmutil` (build string Nov 15 1999, R10.1's Jul 26 1999); `njSystem_`
    (DSG `__nj_version` 0x01200106, R10.1's 0x01100111; two imports R10.1
    names that NAOMI lacks); `sd_version_` (version text differs);
    `memcpy8_`, `kmiAsmcallback`/`kmChangeDisplayDitherMode` (Kamui2),
    `sfd_win`, `kmuConvertFBtoBMP` (coincidences inside NAOMI Kamui or
    other code). Left for review: `0c264c` could be any of the identical
    `sd_snd_mem_write_*`; R10.1's `sd_snd_mem_allocate_bank_` calls
    `sdSndMemWriteSint32` there (Open). Also found: the C units
    `0a088c_syChain`, `0a0d50_syIntCtrl`, `0a0f48_sySq`, `0a160c_sh4tmr`,
    `0c3510_syMmu` are R10.1's members byte for byte, build strings
    included (`kdapi_`, `pdmain_` differ in theirs). Undo: revert the
    commits.

## Decided (2026-11-28)

- **Matching tools:** NAOMI support stays in the patched copy
  (`~/code/tweaking/naomi_wip/matching`); `../tbg-experiments` is not changed.
- **One object, two sources:** merge the DC pairs (`route` + `unused_load`,
  `drive_msg` + `grading`) instead of a NAOMI wrapper. NAOMI's cross-boundary
  `bsr`s make each one file there; on DC nothing contradicts it
  (`delinker_boundaries.md` already had `drive_msg` + `grading` as a suspect,
  and `unused_load` only takes `route`'s task's address). The merge must keep
  all three matching builds; if one breaks, it's disproved and the wrapper
  comes back. Done: `unused_load` is in `013ae8_route`, `drive_msg` in
  `02b2f0_grading` (NAOMI's `0429c0_grading`); all three builds still match.
- **`naomi/src/`** holds NAOMI-only C: `title`'s rewrite, `023be8` and the
  other NAOMI-only units. Done: set up (docs/naomi.md), with empty
  `023be8.c` and `028ce4_title.c` and the NAOMI-only headers moved there.
- **`stop`:** duplicate `StopSetup` under a NAOMI flag for now. Later: look
  again for one shared source, or for a compiler change between the DC and
  NAOMI builds (which would mean adapting the tools). Superseded: the dead
  `if (0)` placeholder instead (Taken 48).
- **`game`:** keep searching for `GameInit`'s dead `mov r12,r2`, probably with
  better tooling. Deferred, since everything else matches. Resolved: the
  pointer retype (Taken 51).

## Decided (2026-11-30)

- **Library code:** `0475c4` (`libam`), `cart` (`nlasec`) and `coin`/`jvs`
  (`libjamma`) are SDK library code, not game code; the shared headers'
  symbols take the SDK's `nla*` names. For `coin`/`jvs`, first build the 1999
  RCS revisions of `nlacred.c`/`nlajamma.c` against NAOMI's bytes (also
  settles the `var_8c1d8d20`/`8d60` coin-state fold). Fold done from
  `nlam.h` instead (Taken 80).
- **`title`'s data layout:** the ~16 private D tables go public in address
  order with KEEP_PUBLIC entries, once `title`'s misses are fixed.
- **Names:** `NAOMI_CHANGE_TITLE_RESOURCE_SETS` -> `NAOMI_CHANGE_COURSE_VARIANTS`;
  "stop map" stays; `var_8c173ca8` -> `var_tampered_8c173ca8`; settings
  `field_0x04` -> `warningShown`, `CabinetFUN_8c024996` ->
  `CabinetMarkWarningShown_8c024996`, `CabinetFUN_8c0249a0` ->
  `CabinetShouldShowWarning_8c0249a0`.
- **Struct returns:** sh4objtest v0.1.56 has a `Struct` type (`allocStruct()`)
  for struct arguments and returns. Done: the dummy-argument tests
  (`SpriteGetQuadSize`, `CabinetGetAxisRange`, `CabinetGetOperatorSettings`)
  use it.
- **`nla*` names, option (a):** the SDK library units (`coin`, `jvs`, `cart`,
  `0475c4`, the libjamma part of `04b1ac`) are marked as library: SDK names
  verbatim, exempt from the ShortUnit and address-suffix rules; ROM-only
  symbols named in the same style. The ROM -> SDK table is in git history
  (c04c1537) and `~/code/tweaking/naomi_wip/libjamma_rcs/symmap.py`. Done
  (Taken 82).
- **`init_replyHandlers_8c0701b8`:** `nlajfunc.c`'s table. Split `04b1ac`
  (`FUN_8c04b1ac`; `nlajfunc.c` from `0x8c04b1e4`; `nlajmold.c` from
  `0x8c04b554`) and move the table to the `nlajfunc` unit. Done (Taken 81).
- **Unused locals:** allowed where they give the frame, marked as unused in
  the source, like `JvsInit`'s `char unused[256]`.

## Decided (2026-12-01)

- **Inferred names:** `var_relineMode` -> `var_relining`, `var_8c173cac` ->
  `var_checksumFailed_8c173cac`; `docs/gameplay.md` notes that NAOMI's
  `CabinetVibStart` ignores the DC callers' patterns 0-2.
- **Kept as they match:** the never-resend `while ((int) &top == -1)`;
  `backupSize`/`copyBoot`, `nlaGetTestModeCount`'s missing `return`,
  `CabinetRankInsert`'s `keys[10]`, `drawCursor`'s unused
  `QuadSpriteSize`; `CabinetGetAxis`' `if ((range = max - min) <= 0)`.
- **`CreditInfo` counts:** `Uint32`, with one cast on `rankingTask`'s signed
  compare.
- **Library names, second tier:** names from table or relocation evidence
  are accepted, in one commit naming each one's evidence. The coincidences
  (`FUN_8c0a7084`, `FUN_8c0c264c`) stay unnamed. Batch 5's `njGlobal_`
  names are accepted; their sizes go with the layout fixes.
- **Library layout fixes:** one layout-only commit: 8C0B8E60 and
  8C0F3F80-8C0F6004 as NAOMI `kmsrvice_`/`kmasm_`, `FUN_8c0b7238` moved
  onto `kmiInitTimer`, the labels that cut one SDK variable merged,
  `_kmChangeDisplayDitherMode` -> `kmfSetNoWaitVSyncAtDisplayModeChange`,
  `_LSC_LockCrs`/`_LSC_UnlockCrs` -> `mwRnaLockCs`/`mwRnaUnlockCs`.
- **`cart`:** built with SHC 5.0 (`dc_sdk/100j`) through a per-unit compiler
  in `build.py`. `addr` as Read's loop counter (Read 38 under 5.0): a known
  lever, recorded and not applied; better forms are still wanted.
- **`input` + `cabinet`:** one source, not NAOMI's `.c` wrapper: `cabinet`'s
  code goes into `input`'s source behind a NAOMI flag, like every other
  NAOMI difference. The unit is renamed `input` -> `io` (ShortUnit `Io`);
  `Cabinet*` -> `Io*`. Done (Taken 105, 106).
- **Library labels that span several SDK variables** (`_sdgG2LibResult` and
  the rest under the batch 5 bullet): split them, on the same evidence
  standard as Taken 103's folds. The early-ending names keep their sizes
  until something gives one. Done (Taken 108).
- **`scripts/dcdiff.py`:** learn the long section names (BSG, DSG, CSG, ...)
  so it compares the library units; it reported MATCH on them unchecked
  (Taken 103). Before the splits, which it then verifies. Done (Taken 107).
- **Housekeeping:** `build/f2/` deleted, `tbg-experiments/matching`
  committed (d03081b), `naomi` pushed.

## Decided (2026-12-02)

- **Push:** after the picks below are applied and the full checks pass.
- **`io`'s placeholder** after `var_systemSwitches_8c173d5e`: `Uint32
  var_8c173d60[128]` (Taken 123).
- **Accepted:** Taken 117 (`IoApplyVolume`'s empty dead blocks), 119
  (`FUN_8c0478ec`'s dead store), 109, 111 and 112. `TitleDrawPrompt`'s
  two dead prints are kept (Taken 124). 117, 119 and 124 are to be
  revisited after the 100% match (Open).
- **Reverted:** Taken 121 (the unassigned `ret`). A form that does not
  match is logged for later agents and its code reverted; the finding is
  under Open.
- **Kept open:** the `nlaJAMMAAcknowledge2` pair; it needs more work. A
  store nothing reads (`top = nlaInput6149`) is no reason to drop a form:
  unread variables happen.
- **Not applied, recorded under Open:** `readReplies`' 51-line form,
  `cart`'s `addr` loop counter.
- **wibo:** the owner posts the issue and the PR; no fork release, the
  patched binary stays local until upstream has the fix.
- **`Bool`:** the SDK's is `Sint32` (`sg_xpt.h`), so Taken 111's unsigned
  word could not have been one.

166. **NAOMI's `09f7d4_sd_snd_mem_get_bank_stat` (sg_sd's
    `sd_snd_mem_get_bank_stat_`) builds from C, written from the ROM**:
    `sdSndMemGetBankStat` returns where a bank sits (pointer, size) from
    the work's bank table, by data type and bank number; an unknown type
    (the driver and multi-unit types included) clears the outputs to 0 and
    -1. Its code is 1.55J's member with the work's table 0x10 bytes lower
    (8 words); R10.1's is 0x178 bytes. Only the `goto end` form matches,
    as Taken 162's; the null test is `(ptr == NULL) | (size == NULL)` (the
    ROM's `MOVT`/`OR`). `sg_sd_private.h` gains the bank table (`+0xA4`,
    laid out from this function and `09f600`'s offsets; our names), and
    `sdgWrkPtr`'s declaration, its stand-in `1133e0.h` retired (the unit is
    R10.1's `sd_global_variable_` since Taken 165). 75701934 renamed
    `09f434`, `09f600` and `09f7d4` after their members, one each
    (`09f434`'s `FUN_8c09f56e`, a tail jump to `sdSysServer`, is the
    member's static helper: 1.55J's has it too). `09f434`
    (`sdMemBlkTransfer`) and `09f600` (`sdSndMemAllocateBank`) stay asm:
    their C is 4 and 14 words off, a scratch and a callee-saved register
    pair swapped, after ~300 and ~30 variants (drafts in
    `naomi_wip/sdk_src_match/`). Every path is tested. NAOMI matching
    build matches; dcdiff: PSG matches. Undo: revert the three commits.

167. **NAOMI's seven `sdPstmGet*` members (sg_sd's `sd_pstm_get_drct_lev_`,
    `_err_`, `_fx_lev_`, `_pan_`, `_pitch_`, `_total_smp_frame_`,
    `_vol_`) build from C, written from the ROM**: f07951f1 carved
    `10a94c` into one unit each (`10a94c` ... `10ad48`). Each reads one
    field of a stream slot's state in sound memory (the work's `+0x88`
    plus `0x1200`, 0x40 bytes a slot, the slot from the port's
    `slotNo[]`) through R10.1's `sdSndMemRead*` and unbiases it (0x80 for
    the levels, pan and volume, 0x8000 for the pitch). Each is 1.55J's
    member with the stream port's work 0x2A0 bytes instead of 0x350 (1
    word); R10.1's are 0x14-0x18 bytes longer. As in 1.55J's,
    `sdPstmGetDrctLev` never calls `sdSysErrTrap` and `sdPstmGetVol`
    takes a null output. The port number goes through a `Sint32` local
    (`MUL.L`), `sdPstmGetPan`'s through a `Sint8` one (`MULS.W`).
    `sg_sd_private.h` gains the slot state and sound-memory layout (our
    names) and the four `sdSndMemRead*`. Every path is tested; the read's
    output is the callee's local, at its stack address. NAOMI matching
    build matches; dcdiff: PSG matches. Undo: revert the two commits.

168. **NAOMI's ten more `sdPstm*` members build from C, written from the
    ROM**: `sdPstmGetFlg`, `sdPstmGetCurAdr`, `sdPstmGetStat`,
    `sdPstmSetBasePrm`, `sdPstmSetDrctLev`, `sdPstmSetFxCh`,
    `sdPstmSetFxLev`, `sdPstmSetPan`, `sdPstmSetPitch`, `sdPstmSetVol`
    (sg_sd's `sd_pstm_*_`). 8141fe60 carved `1099f0` into one unit per
    member and `37dfcc`'s five host-command slots into the five Set
    members after `sdPstmSetBasePrm` (in order; `37dfcc` is gone) and
    renamed `10a290`; a11a4d1e carved `0fa268` into `sdPstmGetFlg` and
    `sdPstmOnMemServer` (still asm). All but `sdPstmSetFxCh` are 1.55J's
    members with the stream port's work 0x2A0 bytes instead of 0x350 (1
    word; `sdPstmGetStat` 0 words, relocations masked, but NAOMI links no
    1.55J library); `sdPstmSetFxCh` matches neither 1.55J's (0xD0 bytes)
    nor R10.1's (0xF8): NAOMI's caps the level at 0xFE and sends channel
    0, level 0xFF for channel -1. Taken from the ROM, as in 1.55J's:
    `sdPstmSetPan`, `sdPstmSetVol` and `sdPstmSetPitch` keep a host
    command they never use (its BSG slot is there), `sdPstmGetStat` traps
    with `sdMidiGetStat`'s address and leaves the getters' errors
    unchecked, `sdPstmGetCurAdr` reads the ring buffer's bank place and
    drops it, the level senders keep going after a failed send (the last
    result is returned). `sg_sd_private.h` gains the stream port's
    per-slot parameter sets (base, fade target, current, fade step; the
    field at +0x1C is `speed`, after `SDD_PORT_FLG_CHG_SPEED`), filter,
    ring-buffer and PCM-type fields, the slot state's flags and current
    address, and the R10.1 members `sdDrvPstmSetPan`/`Vol`,
    `sdUtilCalculationFade`, `sdSndMemReadUint8`; names ours. The archives
    label each BSG `_hostCmd` (unexported). Every path is tested. NAOMI
    matching build matches; dcdiff: PSG, BSG match. Undo: revert the
    three commits.

169. **NAOMI's `0a75f4_knG1Smph` (the "knG1Smph" lock) builds from C,
    written from the ROM**: an object of NAOMI's own, "knG1Smph Ver 1.00
    Build:Jun 25 1999 18:34:17", in no leak and no SDK library (R10.1,
    1.55J, the NAOMI SDK's `libwin/lib`; no lib carries the string or a
    G1-semaphore name). Four functions, each under `set_imask(15)`:
    `FUN_8c0a75f4` (called by `syHwInit`) clears the lock and its key;
    `FUN_8c0a7624` takes a free lock, writes the next key to its argument
    and returns 0, else -1; `FUN_8c0a7668` frees it if its argument is
    the key it was last taken with (0), else -1; `FUN_8c0a76a4` (called
    by `syHwFinish`) is empty. The take/give pair's callers are `0a6344`'s
    remainder and `0c3f50` (still asm). "G1" and "Smph" read as the G1
    bus's semaphore, which on DC the boot ROM keeps for the GD drive; no
    source names the functions, so the FUN names stay, and the build
    string's pointer keeps the placeholder `const_8c10d0ac` (the SDK's
    pattern would be a `...Build`; a name for you). The state is one
    8-byte static (`var_8c341f24`: taken flag, key). 435536a3 carved it
    whole out of `0a75f4`, `10d0ac` (CSG: the pointer and string) and
    the tail of `341b34` (BSG) into one unit at `0a75f4`'s template line,
    no remainders: only units without CSG/BSG sit between. The stand-in
    `0a75f4.h` is retired for the unit's header. Its archive moved to
    `naomi/asm/matched/` with the pointer labelled, the string's label
    unexported, its pad dropped, and the static exported under
    UNIT_TESTING. Every path is tested. NAOMI matching build matches;
    dcdiff: PSG, CSG, BSG match. Undo: revert the two commits.

170. **NAOMI's `0a678c_gdRmc` ("gdRmc") builds from C, written from the
    ROM**: the rest of `0a6344` after `pdVib` (8C0A678C-8C0A6C3C) is one
    object, "gdRmc Ver 0.90 Build:Jun 28 1999 17:02:20", in no leak and no
    SDK library: Sega's GD controller interface (the leak's private
    `SG_GD/GDC.H`, on DC the boot ROM's) reimplemented over NAOMI's ROM
    board, with its CSG (`10cdd4`: the string's pointer, the pdVib entry's
    "next build string"), DSG (`113550`: one word, 0x800000, set by
    `FUN_8c0a678c` and read by `0c3f50`) and BSG (`341b34`'s
    `var_8c341dd4`: the driver's 0x150-byte state, `GDRMC_WORK`, our
    names). Its 13 functions, with the `gdc.h` call each matches by
    signature, order and the gdfs/gdctl callers (evidence for you; the FUN
    names stay): `FUN_8c0a67d0` queues a command (`gdGdcReqCmd`),
    `684c` reports it (`gdGdcGetCmdStat`), `694a` the drive
    (`gdGdcGetDrvStat`), `69e2` acknowledges the GD-DMA interrupt and calls
    back (`gdGdcG1DmaEnd`, as Taken 160 found), `6a12`/`6a48` check and
    request a DMA through RMC's `FUN_8c0c4312`/`FUN_8c0c433a`
    (`gdGdcCheckDmaTrans`/`gdGdcReqDmaTrans`), `6a7e` aborts a read
    (`gdGdcReadAbort`), `6aec` stops a running DMA under the knG1Smph lock
    (`gdGdcReset`?), and `6b44`, an endless server loop, runs queued
    commands through `04bca4`'s `FUN_8c04bca4` (a 48-entry jump table) and
    holds GDC_ERR_UNITATTENTION until a GDC_CMD_INIT; `678c` and `6794` (a
    word copy under `04bca4`'s TAS lock) have no `gdc.h` match. `678c`,
    `6794` and `6b44` are called from nowhere in the ROM (no pool word
    anywhere): public, in KEEP_PUBLIC. 0c076268 carved it from `0a6344`,
    `10cdd4`, `113550` and `341b34` (adjacent in the template: no
    remainders) and decoded its raw code (two functions at its head, the
    server loop at its tail, three dead epilogues after tail jumps).
    `0c3f50`'s three raw `H'8C113550` words now name `var_8c113550`.
    Forms that match, for review (a guess each): `67d0`'s idle test is a
    one-case `switch` (an `if` gives `TST`, the ROM `CMP/EQ #0`); `694a`
    tests the DMA flag twice (`if (dma == 0) ... else if (dma != 0) ...
    else ret = 1`: the ROM reloads it), with chained stores for the
    no-disc/open status and the media, and the state's `stat2`/`media`
    unsigned; `6a7e`'s handle and abort tests are separate `if`s.
    Stand-ins: `04bca4.h` (still asm), `0c3f50_rmc.h` (RMC, still asm; takes
    the state); `0a6344.h` retired, `0756d8_gdfs` includes the unit's
    header (which carries `gdc.h`'s `GDCH`, `GDC_FUNC`, `GDC_CMD_STAT`,
    `GDC_DRV_STAT`, `GDC_REQTRANSprm`; gdfs's own `GDC_FUNC` typedef
    dropped). Archive in `naomi/asm/matched/`, the statics exported under
    UNIT_TESTING, the string's pad dropped. Untested: `6aec`'s wait for
    the DMA to stop and the flag clear after it (a polled register the
    test cannot change mid-run). NAOMI matching build matches; dcdiff:
    PSG, CSG, DSG, BSG match. Undo: revert the two commits.

171. **NAOMI's `0fb420` (the GD commands' default handler) builds from C,
    written from the ROM**: one 6-byte PSG function, alone between
    `shinobi.lib(rfiber_)` and `ninja.lib`'s members, in no SDK library:
    `wk->err1 = 5` (illegal request), the handler `04bca4`'s 48-entry table
    names for every command RMC does not handle (its raw offset H'000AF764
    from 8C04BCBC). Reached only by that offset: public, in KEEP_PUBLIC; its
    header `0fb420.h` takes gdRmc's `GDRMC_WORK`. Archive in
    `naomi/asm/matched/`, the code's pad dropped. NAOMI matching build
    matches; dcdiff: PSG matches. Undo: revert the commit.

172. **Stock members linked in place of their C**: per Decided
    2026-12-03, `0a088c_syChain`, `0a0d50_syIntCtrl`, `0a0f48_sySq`,
    `0a160c_sh4tmr` and `0c3510_syMmu` (Taken 146-149, 153-154) are
    R10.1's `shinobi.lib` `syChain_`, `syIntCtrl_`, `sySq_`, `sh4tmr_`,
    `syMmu_` (Taken 165), and `109aec_sd_pstm_get_stat` (Taken 168) is
    1.55J's `sg_sd.lib(sd_pstm_get_stat_)`: code, relocation targets, no
    other section. Each template line now names the member; the units'
    C, headers, tests and archives are gone. `076d4c_syhw` includes
    `<sg_chain.h>` for the three headers it took; the `syIntIsr_` names
    in check_naming's NO_HEADER_ALLOWLIST went with `syIntCtrl_`'s C.
    NAOMI matching build matches. Undo: revert the two commits.

173. **Library-side sweep of 1.55J's and the NAOMI SDK's libraries: 23
    more members linked**. Every member of `155j/shinobi/lib/*.lib` and
    `naomisdk/libwin/lib/*.lib` (all one format; splitlib.py splits them)
    whose code, relocations masked, lies inside a library-side unit (asm or
    C), then its relocation targets, data and build string checked against
    the ROM; data-only members by their export names (none new). Each
    linked one replaces its pieces; the NAOMI matching build matches:
    - 1.55J `Ninja.lib`: `njCnkShapeS_` for `0b387c` and `113750` (its
      DSG), `njCnkEasyPolygon_` for `0b5080`.
    - NAOMI SDK `shinobi.lib`: `syCache_` for `09ff98_syCache` (asm),
      `syMalloc_` for `073a38_syMalloc` and `pdvib_` for `0a6344_pdvib`
      (C, Taken 153, 158), build strings included.
    - 1.55J `shinobi.lib`'s `pdmain_` for `073374_pdmain` (C, Taken 159;
      its "Jun 17 1999" string is 1.55J's, the NAOMI SDK's is Jul 30) and
      `sg_sd.lib`'s `sd_drv_midi_set_speed_` for
      `0f9f74_sd_drv_midi_set_speed` (C, Taken 162).
    - NAOMI SDK `libkamui.lib` (NAOMI Kamui): `kmvtxbuf_` for `0bd2e0`,
      `343a18`, `1194a0` and `10d560`'s head (its rest, `kmutil`'s CSG
      from the build string's pointer on, is now `10d5d0`); `fballoc_`,
      `hwinit_`, `inifile_`, `interupt_`, `kmasm_`, `kmframe_`,
      `kmimem_`, `tactrl_`, `video_` for the whole of `0f0320`, `0f6004`,
      `112110`, `119634`, `350da8` (just after R10.1's `dma_`);
      `kmcalbac_`, `kmdevice_`, `kmglobal_`, `kmsrvice_`, `kmsurfac_`,
      `kmtex_` for `0b7238`, `0b8ea0`, `10d1d0`, `119058`, `343480`, less
      `internal_`. Each member's own section padding stands in for the
      gap units' zero halfwords.
    Kept as asm: NAOMI Kamui's `internal_` (code, DSG, BSG the SDK's, but
    its build string is "KM1Naomi Ver 1.33 Build:Nov 15 1999" where the
    SDK's is "Ver 1.33.0.0 Build:Feb 04 2000"): carved out of those five
    into `0b7240_internal` (its 8-byte alignment pad kept), placed with
    the family after R10.1's `debugvq_`, whose DSG comes before it. So the
    linked Kamui members come from a later build of the library than the
    ROM's, byte for byte the same. Refused: `kdapi_` (1.55J's build string
    differs, as R10.1's), the NAOMI SDK's `pdmain_` (build string Jul 30
    1999), `kmutil` (Nov 15 1999 in no SDK we have), 1.55J's
    `internal_kamui_lib_` (other code), the `sd_snd_mem_write_*` stubs at
    `0c264c` (identical; still under Open), `memcpy8_`, `mw_rna`,
    `mpvasec`, `sfd_win`, `kmChangeDisplayDitherMode`, `kmiAsmcallback`,
    `nl_inv_camera_vec` (coincidences or names only). Seven members
    sh4objtest cannot read (libnaomi `m0019`, libnaomik2 `m0020`, 1.55J
    cri_adxs `m0007`, sg_mw `m0017`, sofdec `m0072`, `m0075`, `m0082`)
    went unchecked. The ported C's tests and archives went with it;
    `pdVibGetUnitInfoCallback` and `sdDrvMidiSetSpeed` left KEEP_PUBLIC,
    and `kdDevGetVibrationInfo` and seven `sdPstmGet*` joined it (only
    linked members call them now). Undo: revert the commits.

174. **NAOMI's `0bee00_kmutil` (Kamui's kmutil) stays asm, named**: `0bee00`
    (PSG), `10d5d0` (CSG: `kmuiBtBuild`, `MapOffset2`, the build string)
    and `119508` (DSG: `kmuiTarget`) are one object, carved into
    `0bee00_kmutil` at `0bee00`'s template line (R10.1's `kmvtxlst_`,
    between them, has no CSG, and its DSG comes before kmutil's). Its 0x15A4
    bytes of code are R9/R10/R10.1/R11b `ninja.lib`'s `kmutil_kmutil_lib_`
    byte for byte (relocations masked), but the build string: NAOMI's
    "KMUTIL Ver 1.0.0 Build:Nov 15 1999 20:29:09", R10.1's Jul 26 (1.55J's
    member differs in 440 halfwords). So it is Kamui 1's one-file
    `kmutil.c`; the Kamui2 leak's `KMUTIL/*.C` (2000-03) are that file
    split in ten, plus functions NAOMI's lacks. Names: the R10.1 member's exports (`kmuCreateTwiddledTexture`,
    `kmuConvertFBtoBMP`, `kmuSetTarget`, `kmuGeneratePassTable`,
    `kmuCheckPassTable`, `kmuiBtBuild`), and the leak's for the 22 statics
    (`kmuiChk*`, `kmuiGetPassNum`, `kmuiChangePassTable`, `kmutex_*`,
    `Map8to3`), unexported; the raw code from `kmuSetTarget` to
    `kmuiChangePassTable` and `Map8to3` decoded (`Map8to3`'s pool word sits
    in `kmutex_DitherMap`'s pool, split in two `.DATA.W` first).
    `decode_raw.py` now inserts imports into a unit that has none.
    The leak's files, concatenated in the ROM's order with `kmuSetTarget`
    added (R9's `kmutil.h` declares it), compile to the ROM's bytes but for
    two functions, given: Kamui's own flags, `-speed -extra=a=800` (the
    leak's `TEST/.../BUILD.LOG`; they make the 32-byte padding and shared
    pools), and Kamui 1's headers (R9's `kamui.h`/`kmutil.h`: Kamui2's
    `KM_TRILINEAR_A` is 2, Kamui 1's 1). Off: `kmutex_AutoMipmap2` (the
    table address is CSE'd into a spilled register where the ROM reloads
    it; 15 loop and declaration variants) and `kmutex_HalveResolution`
    (with `USize` in place of `XOrigSize` the frame matches, three stack
    slots in another order; 12 variants). Making the internals `static` (as
    R10.1's member has them) or another SHC (R9, R10, R11b, 1.55J) changes
    nothing. The unit stays asm; draft
    `naomi_wip/sdk_src_match/kmutil_work/kmutil_draft.c` (`run.sh` builds
    and compares it, `fd.sh START END` diffs a range). Under Open: what the
    C would need besides. NAOMI matching build matches. Undo: revert the
    commits.

175. **NAOMI's `0c525c_njTexLow` (Ninja's `njTexLow_`) stays asm, named**:
    `0c525c` (PSG) and `1195c4` (DSG: `_nj_dummy_texsurface`, its `+0x1C`
    alias label folded) carved into `0c525c_njTexLow` at `0c525c`'s line
    (the members between have no DSG). Against R10/R10.1/R11b's
    `njTexLow_` (Feb 2000, 0x1C0) the ROM differs in one function:
    `njReleaseTextureLow` tail-calls `kmFreeTexture` (as 1.55J's member)
    where R10.1 returns 1 or -1. Names: R10.1's exports; `njReleaseTextureLow`
    and `njLoadTextureFinishDMA` decoded from raw, their `kmFreeTexture` and
    `kmQueryFinishLastTextureDMA` pool words symbolised; `0ab094`'s
    reference to `njLoadPvrHeader` renamed. No C port of `njTexLow_`
    exists in tbg-sdk-decomp (the DC game does not link it). A C draft
    written from the ROM and R10.1's member (R10.1 SHC, `shc.sub` options,
    `kmLoadTexturePart` in `njLoadTexturePartLowOld`, Sega's local externs
    for `njLoadTexturePart` and `njTexMemCopy`) matches every function but
    `njReleaseTextureLow`: SHC emits `add #-4,r15` ... `mov.l r4,@r15`
    where the ROM, and 1.55J's member, have `mov.l r4,@-r15`, one
    instruction: a hand edit of the asmcode (Ninja is `A_SH`), which C
    cannot express. Forms the rest needed: named locals in
    `njGetTexSurface` (`surface`, `width`, `height`, `type`: the three
    stack slots) and a `Uint32 *addr` in `njReadTexturePartLow`. The unit
    stays asm; draft `naomi_wip/sdk_src_match/texlow_work/njTexLow_draft.c`
    (`fd.sh START END`). NAOMI matching build matches. Undo: revert the
    commits.

176. **`04c9ec` and `04cd50` are 1.55J's `Sh4nlfzn.lib` `_i_atans`,
    `_i_fmds` and `_in_coss`, now linked**: the C runtime's math internals
    (`__in_atans`; `__in_fmods`, `__in_coss`). Each member's code is
    1.20J-1.55J's and R9 `sh4nlfzz`'s byte for byte, relocation targets
    included; `_i_atans`' C constants are only 1.55J `Sh4nlfzn.lib`'s:
    its first word 0x3E7ADBB1 (Taken 91's "the SDKs' 0x3E7ADBB0" was the
    `sh4nlfzz` builds; 1.55J and R10/R10.1/R11b `sh4nlfzn` have B1, but
    R10+'s code is 0x1E4 bytes, 176 bytes off). `_i_fmds` (0x104) and
    `_in_coss` (0xF0) fill `04cd50` exactly. All three are SHC output
    (`C_SH` objects). Template: `@SDK:1.55J@\shc\lib\Sh4nlfzn.lib(...)` in
    the two units' places; their `.src` are gone. NAOMI matching build
    matches. Undo: revert 702c0994.

177. **NAOMI's `0c1fbc_sd_memblk_dma_transfer` (sg_sd's
    `sd_memblk_dma_transfer_`) builds from C, written from the ROM**:
    `0c1fbc` (PSG, 0x114) and `1195a8` (DSG, one word) are one object,
    carved into `0c1fbc_sd_memblk_dma_transfer` at `0c1fbc`'s line
    (54f8febd; the members between have no DSG). It matches no member of
    any SDK (1.30J-1.55J, R9-R11b, 2.00J `sg_sd`/`sg_sd2`; nearest 264-336
    bytes off) and is between them: 1.55J's `sdMemBlkDmaTransfer` less its
    `sdMemBlkGetStat`/`sdMemBlkSetStat` calls, R10.1's less its
    `syTmrGetCount` timing and DMA history (its DSG is R10.1's exported
    `sdlMemBlkG2DmaErrNum`, a static in 1.55J's member). Under IMASK 15 it
    checks the block, refuses a size not a multiple of 32, sets up the G2
    DMA from the block's real-use address and size to `0xa0800000 +
    dst_adr` with `sdMemBlkEndTransferHandller` as callback, marks the
    block in transfer, counts the start and triggers it; a G2 error is
    counted (`FUN_8c0c2098`, 1.42J's exported `sdMemBlkG2DmaErrTrap`), an
    sg_sd error goes to `sdSysErrTrap`. Names: `FUN_8c0c1fbc`,
    `FUN_8c0c2098` and `init_8c1195a8` stay (Open). The form that matches
    (a guess, for review): the fields read through a local of a private
    block type, `SDS_MEMBLK_WRK *blk = (SDS_MEMBLK_WRK *)handle;`, after
    the check (`handle->m_Member[i]`, casts or a `SDMEMBLK` local swap
    registers or spill, ~300 variants; every SHC from 1.42J to R11b
    gives the same). `sg_sd_private.h` gains `SDS_MEMBLK_WRK` (stat at
    +0x04, real-use address/size at +0x1C/+0x20 as R10.1's
    `sdMemBlkSetRealUse*` write them), the work's `memBlkStartCount`
    (+0x58), `g2Dma` (+0x60), `memBlkTransferring` now a `SDMEMBLK`, and
    `sdgG2LibResult`; `0c1fbc.h` retired. Archive in `naomi/asm/matched/`,
    the statics exported under UNIT_TESTING. Every path is tested. NAOMI
    matching build matches; dcdiff: PSG, DSG match. Undo: revert the two
    commits.

178. **NAOMI's `04b1ac` builds from C, written from the ROM**: in no SDK
    library (its code and its D's bytes found in no file under any SDK,
    the NAOMI SDK's included). `FUN_8c04b1ac`, `syBtExit`'s first call:
    `memcpy`s its D, a 0x60c-byte SH4 routine linked to run at 0x8dfff000,
    to 0xadfff000, runs `syCacheICI()` (`sg_cache.h`'s macro: the P2 call
    of `syCacheICI_P2_`) and jumps to 0x8dfff000. The routine stays data
    (`init_8c06fbac`, a `Uint32` table); it ends in 1.42J's "syInt Ver 1.35
    Build:Mar 03 1999" string, so it is a prelinked image of Shinobi code,
    likely the NAOMI exit/reboot stub. No pragma (P, D). Archive in
    `naomi/asm/matched/lib/nl/`, the table exported under UNIT_TESTING.
    Tested: the copy, the cache call at the P2 address and the jump.
    NAOMI matching build matches; dcdiff: P, D match. Undo: revert the
    commit.

## Decided (2026-12-03)

- **Guesses that match are committed**, each Taken entry marked "a guess, for
  review", and listed under Open's review entry; guesses that do not match
  stay out of the code (recorded under Open). So work goes on without
  waiting for a decision per guess.
- **Stock SDK members are linked, not decompiled**: wherever a gap
  object is a stock member of an SDK library byte for byte (code, data,
  relocation targets, build string), the template links it from that
  library, whichever SDK it is: R10.1's, 1.55J's (`@SDK:1.55J@`), the
  NAOMI SDK's (`@SDK:NAOMI@`, env `NAOMI_SDK`). Ported C of such objects
  goes (it stays in history): `syChain_`, `syIntCtrl_`, `sySq_`,
  `sh4tmr_`, `syMmu_` (R10.1), `sdPstmGetStat` (1.55J).

## Open (yours)

- **Name `FUN_8c0c1fbc` and `FUN_8c0c264c` from sg_sd's call sites?**
  (2026-12-03, Taken 163). Where R10.1's `sd_memblk_end_transfer_handller_`
  calls `sdMemBlkDmaTransfer`, NAOMI's calls `FUN_8c0c1fbc`; where R10.1's
  `sd_snd_mem_allocate_bank_` (one word off NAOMI's `09f600`) calls
  `sdSndMemWriteSint32`, NAOMI's calls `FUN_8c0c264c`, which Decided
  2026-12-01 kept unnamed as a coincidence (the `sd_snd_mem_write_*` stubs
  are identical). Relocation evidence of the second tier, as GDFS_'s.
  Since Taken 177 the code says more: `0c1fbc` is the member at
  `sd_memblk_dma_transfer_`'s place, 1.55J's/R10.1's `sdMemBlkDmaTransfer`
  less their version-specific calls, its DSG R10.1's `sdlMemBlkG2DmaErrNum`
  and its static 1.42J's `sdMemBlkG2DmaErrTrap`.
- **Name `FUN_8c0a7084` and `FUN_8c0a69e2` now?** (2026-12-03, Taken 160).
  Decided 2026-12-01 kept `FUN_8c0a7084` unnamed as a coincidence. GDFS_'s
  leaked source calls the two as `gdFsGetGdDcf` and `gdGdcG1DmaEnd` at the
  sites where the ROM calls them, which is relocation evidence of the
  second-tier kind. The port kept the FUN names (stand-in headers
  `0a6344.h`, `0a6e14.h`; `FUN_8c0a69e2` is `0a678c_gdRmc`'s since Taken
  170, which lists its siblings' `gdc.h` matches); naming them is one
  rename each.
- **Name gdRmc's and `04bca4`'s functions `gdGdc*`, then port `0a6e14`
  from `GDCTL_.C`?** (2026-12-03). `0a6e14` is NAOMI's build of Shinobi's
  `GDCTL_` (`gdDcf*`, `gdFsGetGdDcf`): its first 0x214 bytes
  (`gdDcfInit_`..`gdDcfReset_`) are byte-identical to every 1.42J-R10.1
  `gdctl_` (NAOMI SDK's included), their relocations resolving
  `gdGdcInitSystem` to `FUN_8c04bd7c`, `gdGdcReqCmd` to `FUN_8c0a67d0`,
  `gdGdcReqDmaTrans` to `6a48`, `gdGdcGetCmdStat` to `684c` and
  `gdGdcReadAbort` to `6a7e`; its tail drops the CD-DA, TOC and subcode
  functions and calls `694a`, `6a12`, `FUN_8c04be04`, `6aec` and `67d0`
  where the leak calls `gdGdcGetDrvStat`, `gdGdcCheckDmaTrans`,
  `gdGdcExecServer`, `gdGdcReset` and `gdGdcReqCmd`. Same compiled code
  with its relocation slots, so stronger than the call-site evidence above.
  A port of `0a6e14` from the leak calls these by Sega's names: it waits on
  this. `gdc.h` is Sega's private header (in no SDK): the names would be
  declared by `0a678c_gdRmc.h` and `04bca4.h`.
- **RMC (`0c3f50_rmc`) stays asm: a C draft matches 9 of 17 functions**
  (2026-12-03). Draft, its fdiff and the variant script in
  `naomi_wip/sdk_src_match/0c3f50_rmc_draft/`. Misses (normalised
  instruction lines): `3f6c` 12, `3f8e` 9, `4022` 13, `4150` 32, `4214` 5,
  `4244` 5, `433a` 6, `441a` 50, `4496` 26, `4510` 15. The ROM reloads
  `drvstat` in `drvstat == 7 || drvstat == 6` (C keeps it in a register;
  a `volatile` field matches RMC but breaks gdRmc's `694a`/`6b44`), does
  not hoist the yield's address or constants out of `441a`/`4496`'s
  loops, and picks other callee-saved registers in `4150`/`4510`. SHC
  R10.1, R10, R11b, R9, 1.55J and 1.42J compile the draft the same;
  `-nospeed`, `-speed`, `-loop`, `-inline`, no `-debug` do not help. The
  draft also shows the state's fields (the last LBA at +8, sector size at
  +0x84, bytes left to hand out at +0x74).
- **`04bca4` is the Dreamcast boot ROM's GD server, hand-written asm**
  (2026-12-03). Its `FUN_8c04bd7c`..data (8C04BD7C-8C04BFB8) is
  byte-identical to the boot ROM images' (`btrf5011.bin` and others) but
  for the `braf`'s offset, the initial save-area words included; the
  dispatcher is the boot ROM's too, with NAOMI's handler offsets.
  `bd7c` starts the server loop (`gdGdcInitSystem`), `bdac` yields back
  (copying the server's stack frames to a 0x134-byte save area in P),
  `be04` resumes it (`gdGdcExecServer`), `be5c`/`be6a` a TAS.B lock. C
  cannot express the stack switch, so it stays asm. A symbolic table
  (`.DATA.L _FUN_8c0c3f8e-LP_8c04bcbc`, `_FUN_8c0a6b44-LAB_8c04bda8`)
  builds and matches, but sh4objtest (check_private_decls, dcdiff) fails
  on the two-symbol relocation: patch in
  `naomi_wip/sdk_src_match/04bca4_symbolic_table.patch`, for when
  sh4objtest reads them (yours: its release flow).
- **kmutil and njTexLow_ from C?** (2026-12-03, Taken 174, 175). Both
  stay asm. kmutil's C would need, besides its two register misses, what
  the build does not have: per-unit SHC options (Kamui's `-speed
  -extra=a=800`; every C unit now takes `shc.sub`'s `-size`) and Kamui 1's
  headers (R9's `kamui.h`, `kmutil.h`; no SDK the build points at has
  them: a `DC_SDK_R9` root, or the types the unit uses in its own header).
  `njTexLow_` is one hand-edited instruction short of C
  (`njReleaseTextureLow`'s push); as for `syCache_` (Taken 161), asm is
  its source form.
- **`04b554` (`nlajmold.c`): where `nlaOldJAMMAIOID` is declared**
  (2026-12-03). The C byte-matches (`nlajmold.c` 1.2, P 700 bytes, 10
  relocations) but for one declaration: `nlaInitOldJAMMA` reads
  `0475c4`'s `nlaOldJAMMAIOID`, the last public B symbol before
  `var_8c2535e0`, after ~50 statics. Any declaration in `0475c4.h` (`[128]`
  or `[]`) moves it ahead of them, since B follows first declaration, and
  the NAOMI build differs. Sega's `nlajmold.c` declares it locally
  (`extern char nlaOldJAMMAIOID[];`), and no NAOMI SDK header declares it.
  Options: (a) Sega's local extern in `04b554.c`, an exception to the
  no-local-extern rule (check_naming flags it); (b) the B-layout pattern:
  every B symbol from `var_8c252674` to `nlaOldJAMMAIOID` declared public
  in `0475c4.h` in address order, with KEEP_PUBLIC entries (~50 symbols
  of another unit for one extern). Draft without the declaration:
  `naomi_wip/sdk_src_match/04b554_draft.c`; no tests yet, the unit still
  builds from asm.
- **For review: guesses committed on a match** (Decided 2026-12-03): Taken
  126 (`var_8c2535e0` a one-member struct), 127 (the
  `nlaJAMMAAcknowledge2` pair's unassigned `ret` and dead `continue`), 130
  (`nlaCheckCreditEnough`'s unsequenced `coin` store), 136 (`var_8c253350`
  a one-element array, or one buffer with `var_8c253354`), 137
  (`nlaLoadBootService`'s empty dead `if (0)`), 139 (`TitleDrawPrompt`'s
  unused `credit` local and one-element `anim`; replaces Taken 124), 140
  (`FUN_8c047716`'s inline identity `backupId`), 142 (`FUN_8c0478ec`'s
  `size` pointer set in its read and its `unsigned int` view), 177
  (`FUN_8c0c1fbc`'s block fields read through a private-type local).
- **Revisit after the 100% match** (Decided 2026-12-02): the retail
  dead-code guesses that do not stand on a match or whose content is
  guessed, probably with a stronger agent: Taken 117 (`IoApplyVolume`,
  empty blocks); 119 and 124 are superseded by Taken 142's and 139's
  matches. The older `if (0)`
  guesses with them: an `if (0)` whose 0 is held in a register keeps
  its test (`tst r9,r9`), `if (0u)` is removed whole.
- **Scratch-pick tools under R10.1** (2026-12-02; `naomi_wip/r10_picks`,
  README there). R10.1's `shcgen` is 1.55J's moved: same sections, the
  data 1:1, code shifted +0xb0..+0x170 (mapped by aligning the two
  disassemblies). The fleet2 oracle had kept 1.55J's pick address, so
  `--picks`/`scratch:` read the wrong instruction; with R10.1's they work
  (`FUN_8c0478ec`: `scratch:156=r2` gives the ROM's bytes). The w8 picker
  rule holds unchanged (1671/1671 picks of `0475c4`). New
  `probes/w12_force/pickstate.py UNIT FUNC [--explain]` (in
  `fleet2/oracle/m`): each pick with its state and category, or
  `regstate`'s account of where that state came from (22816/22824 states
  replayed; the 8 misses follow one store site). `FUN_8c0478ec`'s last
  miss, read with it: in the second loop's `*dst++ = *src++` a reset
  between the load and the store clears the last and previous-node
  registers, so the word is picked into r3 again; the ROM's r2 means r3
  was still recent there.
- **`0475c4`: every function matches and the unit builds from C** (Taken 143; 127; `FUN_8c0478ec` by Taken 142, `FUN_8c047716` by Taken 140, `nlaLoadBootService` by Taken 137, the CRC four by Taken 125, `nlaUpdateTotalTime` by Taken 126, the `nlaJAMMAAcknowledge2` pair by Taken 127, `FUN_8c048a20` by Taken 129, `nlaCheckCreditEnough` by Taken 130, `FUN_8c048492` by Taken 136); the unit was built
  from `naomi/asm/0475c4.src` until Taken 143. Diff lines from
  `~/code/tweaking/naomi_wip/helpers_0475c4/tcc.sh`:
  Fourth pass: the counts reproduce (504 lines); the forcing oracle runs
  through `helpers_0475c4/oracle.sh` (reference objects from
  `build_objs.py 0475c4`). `libam.lib`'s later `nlam`, disassembled, has
  the ROM's bytes for `nlaCheckCreditEnough`, `nlaLoadBootService`,
  `nlaUpdateTotalTime` and `FUN_8c04761a`: the same source, nothing new
  to read from it. `NLA_CREDIT_CONF`'s unsigned fields (nlam.h) in
  `CreditConf`: neutral, not kept. No source change kept.
  Declaration pass (2026-12-02, no change kept; variants in
  `naomi_wip/decl/`, `vary.py`): every candidate global keeps its own
  pool entry in the ROM, so none is a struct or array reached off one
  base (as an array or struct, `var_8c252678`-`680`, `var_8c2526ac`-`bc`,
  `var_8c2526c0`/`d2` and `var_8c253344`/`348` break matched functions:
  +60 to +440).
  - `var_8c252678` as `Uint8 *` (the backup area's base; the size then a
    pointer difference): SHC no longer folds the stored constant, so
    `FUN_8c04778c` reloads it as the ROM does, and the CRC functions get
    the ROM's `sub; neg; add #0xf8` grouping. What is left is scratch
    picks and the 0xa0200100 web: `FUN_8c04778c` 49 -> 37 with `b`
    assigned with the store (`var_8c252680 = b = ...`), but
    `FUN_8c04761a` 14 -> 16, `FUN_8c047678` 18 -> 20, `FUN_8c047750` 18
    -> 30 (22 with `size` before `b`); best total 504 -> 498, nothing
    reaches 0. `Uint32`/`int` (the size unsigned): the CRC functions 10,
    14, 32, 10 but the old grouping, `FUN_8c04778c` 52. `Uint32 *`, `char
    *`: as `Uint8 *` or no effect. A finding for the owner: the ROM's
    size is a pointer difference against this base.
  - `var_8c2526b4` (`FUN_8c0478ec`): `volatile` 13 (others +40), `int`
    28, `unsigned long` and `var_8c2526ac` as `Uint32 *`: no effect.
  - `var_8c252684` (`nlaUpdateTotalTime`) as a two-word struct pointer: no
    effect; `int *` 14, `Uint32 (*)[2]` 25, `var_8c2535e0` `Uint32` 10.
  - `var_8c2526c0`/`d2` (`FUN_8c048a20`) as `EepromRecord[2]`: 30.
  - `var_8c253344`/`348` (`FUN_8c048492`) as `unsigned long *` or `int *`:
    no effect (the `__divls` stays).
  CRC pointer pass (2026-12-02, Taken 116; variants in
  `naomi_wip/crcptr/`, `v1.py`..`v10.py` with their `.out`): 504 -> 449.
  - The helper's body, `Uint8 *` in place: `0xf8 - (p->data_0x08 -
    var_8c252678)` kept. Neutral: `(Uint32)`/`(int)` on the difference,
    `0xf8U`, `sizeof(SystemBackup)`, `&p->data_0x08[0]`, `(Uint8 *)
    &p->data_0x08`, `(Uint8 *)` on both operands, an `unsigned long`
    return, `-(..) + 0xf8`, the result in a local. Worse or the grouping
    lost: `var_8c252678 + 0xf8 - p->data_0x08` (fewer lines, but `sub`
    without `neg`: not the ROM's), `(Uint8 *) p + 8` (514), an `int`
    return (544), the difference in a local (542), the helper taking
    `a->data_0x08` (542), written out at the call sites (560), a
    no-argument helper reading `var_8c25267c` (523). The base as a
    second parameter or a local in the helper (`backupSize(a,
    var_8c252678)`): `FUN_8c047716` 20, `FUN_8c047750` 14, but
    `FUN_8c04761a`/`678` 20-34 and `FUN_8c04778c` 10 under the kept
    order: best total 459, not kept.
  - `FUN_8c04761a` (14), `FUN_8c047678` (18): `a`, size, `b` 14/18 (was
    16/20 with `a`, `b`, size); `b` first neutral; the size in the call
    (29/27), `b` after the call (30/34, 49/45), the stores reordered
    (26/30). Left: the ROM loads `b` before the size's `add #8` and holds
    the base in r1, `a + 8` in r2; no order gives both (`a`, `b`, size
    swaps the registers back).
  - `FUN_8c047716` (24), `FUN_8c047750` (16): a `crc` local, each of the
    three orders of `a`/`b`/size, initialisers or assignments
    (identical), the size in the call (23-31). Left: 7716's two slots are
    swapped (the ROM has `b` at 0, the size at 4); the oracle's `reg:`
    and `order:` forces do not move slots. 7750: `b`'s load scheduled
    after the size, the ROM's before.
  - `FUN_8c04778c` (6): the store and read-back of `var_8c252680` with
    `b` after `sumA`; `b` read with `a` (8), `b` first (12), `var_8c252680
    = b = ..` (37), `b` a constant (37), the size before `b` (30) or the
    sums (34), `sumB` first (30), 28 orders of the five stores (12 to
    44). Left: the ROM loads 0xf8 early (with the stores) and 0xa0200000
    before `var_8c252684`'s address.
  - `FUN_8c04761a` (14), `FUN_8c047678` (18), `FUN_8c047716` (34),
    `FUN_8c047750` (18): NAOMI computes the CRC's length as
    `(a + 8) - base`, negated, plus 0xf8, and stores it to a stack slot
    nothing reads (`FUN_8c047716`: a second slot holds `b`); ours folds it
    to `-(a + 8) + base + 0xf8` with no slot. A `#pragma inline` helper
    (`backupSize`) gives the slot in all four and is kept as a hypothesis:
    with the expression written out instead they are 30, 28, 34 and 32
    (`FUN_8c04778c` 53); what remains is the loads' order. No effect or
    worse: `&a->data_0x08`, `(a + 1)`, `Uint8 *`/`int` differences,
    `(Uint32) var + 0xf8 - ...`, a local for the offset, a second `base`
    parameter, `volatile`, a `Uint16` return; the helper's difference in a
    local (31), a `Uint8 *` pointer difference (16), two assignments (38);
    the permuter on `FUN_8c04761a` (5 min): nothing.
    Third pass (Taken 96), the helper's body: the difference in a local
    (31), `-(..) + 0xf8` (15), a `Uint8 *` difference (16), an `(int)`
    cast (20), `size = 0xf8; size -= ..` (27); the helper taking the
    offset (`0xf8 - off`, 31) or `a->data_0x08` (27). None keeps the ROM's
    `sub; neg` grouping.
  - `FUN_8c04778c` (49): NAOMI reloads `var_8c252678` after storing
    0xa0200008 into it; ours propagates the constant (the sum's length
    becomes 0xa0200100 - (a + 8), CSE'd with `b`). `volatile` on the
    pointer reloads it (47) but costs a second pool load. The ROM reloads
    `var_8c25267c` too; the five stores in an inline helper: 50 and 62.
    Third pass: `var_8c25267c = var_8c252678;` (52); the chain
    `var_8c25267c = var_8c252678 = ...` (47, the base still folds: not
    kept); the permuter (5 min, 4042 compiles): d3 32 -> 30 by swapping
    the `sum` reads, the base still folded.
  - `FUN_8c0478ec` (4, was 22; Taken 119): NAOMI reads `var_8c2526b4`
    twice for the second copy (destination and count); ours CSEs it. All 36 orders of the six
    assignments: no match (best 15). An inline word-copy helper for one or
    both copies: 21, 25.
    Third pass: `var_8c2526b4` `volatile` (13, but the unit +32); an
    inline `copyOut(size, dst)` mirroring `FUN_8c0479f8` (33), one taking
    only `dst` (23); `dst += size >> 2` (40); the permuter (5 min, 880
    compiles): nothing.
  Combination pass (2026-12-02, Taken 119; `naomi_wip/lib_combo`, the io
  harness generalised: 493 recorded moves, about 10k scored subsets up to
  three moves, `moves/` and `combos_*.jsonl`): 449 -> 431.
  - CRC family, the helper's body (15 forms) against each function's read
    orders and types: nothing reaches 0 or improves without others
    getting worse. Integer operands (`(Uint32)`/`(int)` on both) give
    `FUN_8c047716` 14 and, with `a`, `b`, size, `FUN_8c047750` 12: the
    ROM's load order, but SHC reassociates the arithmetic (`neg; add base;
    add 0xf8`, not the ROM's `sub; neg; add`), and `FUN_8c04778c` 37.
    `FUN_8c047716`'s slots stay swapped in every variant. The size as a
    plain local kept alive by dead code (before or after the call: 23-48)
    and the call's data argument written apart (`&a->data_0x08[0]`, a
    cast: neutral) do not replace the inline helper.
  - `FUN_8c04761a`/`FUN_8c047678`, `a`, `b`, size (16/20): the oracle
    reaches T1 dist 2 (was 6); left, base and `a + 8` swap r1/r2 (shcgen's
    picks: the ROM evaluates the base first) and `b`'s load follows.
    Scratch-pick pass (2026-12-02, R10.1 tools), `FUN_8c04761a` with `a`,
    `b`, size: the swap is one pick, the helper's first (unit pick 19,
    preferred any of r0..r3: r3 holds `&var_8c252680`, so the scan takes
    r2). Forced to r1, every register is the ROM's; left, `add #8` before
    `b`'s load (the ROM's after it), dist 2. For r1, r2 must be in use at
    that pick in the ROM's source.
    `FUN_8c04778c` with `a`, `b`, `sumA`, `sumB`, size (8, the forwarded
    `b`): 0xf8 is the helper's third pick (unit pick 84); forced to r1, all
    registers are the ROM's and the hoist follows, leaving the order of
    the 0xa0200000 and `&var_8c252684` loads (dist 2). It takes r3 because
    the pick before it is `a + 8`'s (r13), not the base's (r3). Read
    together with `FUN_8c04761a`'s pick 19: in both, the ROM's picks fit
    the helper generating `a + 8` before the base load, ours the base
    first.
    Helper forms for that order (the call sites as they are; `naomi_wip/
    r10_picks/v_bs.py`): a `(Uint8 *)` cast on the base, `+ 0`, `(Uint8
    *) &p->data_0x08`, an `(int)` difference, `0xf8 + -(..)`: 423, no
    change; `end`/`base` locals 476-492, `(Uint8 *) p + 8` 458. Not yet
    crossed with the `a`, `b`, size orders.
    Superseded by Taken 125 for four of them. Agent pass (2026-12-03,
    `naomi_wip/r10_picks/agent_d`) on what is left:
  - `nlaLoadBootService` (8): the two constants tie in hash bucket 0 and
    the tie follows creation order, the block walk over each block's use
    list, which is in reverse statement order: the compare constant (the
    later statement) is entered before the mask. Only 0x0c010000 -1 or
    the mask +1 match (oracle); in the loop each occurrence weighs 4, so
    no count reaches either. `(*p++ & m) != c` 24, `(v & m) != c` 16, `(v
    = *p++ & m) != c` 24, the comma form 8, `(v &= m) != c` 16, `c != (v
    &= m)` 16, `c != v` 8, `c != (v = *p++ & m)` 24.
  - `FUN_8c047716` (6): slots are numbered by descending read frequency;
    `size` shares slot -1 with the helper's return temporary (2 against
    `b`'s 1), the ROM needs it at 1 or less (`slot:4=-2 slot:6=-1` gives
    the ROM's bytes; `order:6,4` nothing). The size in the call gives `b`
    `@R15` but drops the slot store (23); no `crc` local 10; `crc`
    `Uint32`/`int` 6; `a->crc_0x00 = crc = ..` 10; a `Uint16` size 25;
    the size assigned after the declarations 6.
    Third look (2026-12-03, `naomi_wip/r10_picks/agent_k`): `size` alone
    holds slot -1 with frequency 2 (the helper's return copy is its second
    read), `b` slot -2 with 1; the ROM needs `size` at 1 or `b` at 2. Every
    form dropping the helper's temp also drops `size`'s slot (23); every
    dead read of `b` raises its priori (r13, 29); helper shapes (a local,
    `+ 0`, a cast) 6, an out-pointer helper 14, `backupCrc(a,
    backupSize(a))` 14. Resolved by Taken 140.
  - `FUN_8c04778c`: `b` read before `sumA` (`a`, `b`, `sumA`, `sumB`,
    size: 8) gives the ROM's `mov r3,r12` (the stored 0xa0200100
    forwarded to `b`; any read through a pointer between the store and
    `b` stops it). Left, 0xf8 picked into r3 after the `sub` (the ROM:
    r1, hoisted into the stores) and the 0xa0200000 load's place; none
    of 238 store orders under it, nor the helper forms, move them.
  - `FUN_8c0478ec`: see Taken 119; left, the second loop's word
    temporary (r3 vs r2), not moved by types, loop forms, the first
    block's order or the dead store's place and content.
    Agent pass (2026-12-03, `naomi_wip/r10_picks/agent_l`): the deciding
    pick is the second loop's first body value (unit pick 154;
    `scratch:154=r3` gives the ROM's bytes), the word then takes the next
    free register. For 154 to be r3, r3 must hold a cache entry at the
    while-entry jump's pick and not be in the `n` statement's node; the
    dead `if` empties the cache, `n`'s pick takes r3, so the entry must be
    created after the block, which only `src =` (its address load) can
    do. Those orders (d,B,s,n; d,s,B,n; n,B,d,s; n,B,s,d: 14-22) give the
    word r2 but swap the second copy's registers: the ROM's src r4, n r5,
    dst r6 needs profits (n 0, d 0, s 1), which only `src`, `dst`, block,
    `n` gives. The two contradict in all 24 orders x 3 contents; volatile
    casts 15-27, `&&`/`?:`/comma dead forms 22, `while (0)` 16, `goto` 30,
    a second dead block with `var_8c252674++` 7.
  Second combination pass (2026-12-02, Taken 120-121; `naomi_wip/lib_combo`,
  seeds `lbs*`, `utt*`, `cce*`, `a20*`, `ack*`: about 140 moves, 2.7k
  subsets up to three): 431 -> 395.
  - `nlaLoadBootService` (8): the oracle's table puts 0x0c010000 and the
    mask in bucket 0 (both priori 4); 0x0c010000 at priori 3 matches.
    `copyBoot(var_8c2528fc, ..)` (the global read back) gives the ROM's
    registers (4; left, the load the ROM does not have): not kept, the
    ROM copies to the constant. It drops 0xac018000 from the candidates,
    so the quicksort's input changes. No effect: the copy's constants as
    other types or forms, the helper's parameter types, the store's
    place; worse: an inline validity helper (26-31), `src`/`dst`/`mask`/
    magic locals (12-34), the read-back in a local or chain (15-16), the
    copy written out (20).
  - `nlaUpdateTotalTime` (6): an inline RTC helper (16-38), an inline
    elapsed or store helper (16-25), a `start` or `base` local (14-30),
    `now + (p[1] - start)` (10), comma form (31); `*(p + 1)`, `register`:
    6.
  - `nlaCheckCreditEnough` (16): the arms as the ROM has them: the second
    a plain indexed store, the first `coin = &field_0x30[0]; coin[0] =
    coin[1] = 0;` (`&..[0]`, not the array: with the plain arm the 0
    stops being a candidate). Same count (16), but all of it is one
    swap, `&var_8c252a40` and `sequence * 4` in r10/r11; the oracle
    matches with `coin`'s priori -1 only (its three references to two).
    `coin = &field_0x30[1]; field_0x30[0] = *coin = 0;` (two references)
    gives the registers (12) but not the arm. No effect: block-scoped
    `coin`, an inline helper, `+ 0`, declaration orders; worse: a `work`
    pointer (24-54), the chute forms (20-42).
  - `FUN_8c048a20` (12, Taken 120): the last copy's 6 assignment orders,
    the second copy's 6, the 6 declaration orders of `src`/`dst`/`n`, an
    inline copy helper (38), a `for` count (34), the copy through `p`:
    none moves it.
  - `nlaJAMMAAcknowledge2` pair (7 with Taken 121, since reverted): the
    copy as pointer loops (`p`, `top`, `end`, `while`/`for`): 10-32 with
    the `ret` loop.
  Compiler pass after Taken 116 (2026-12-02, at 423 lines;
  `naomi_wip/shcvers_crc`, the earlier sweep's `run.sh`/`vcc.py` plus the
  katana SDKs): the CRC functions give 14, 18, 24, 16 and 6 under 120j's,
  130j's, 142j's and 155j's SHC as under R10.1 (100j: 26, 24, 30, 26, 26).
  R9's SHC (its own `shcfrt`/`shcgen`/`shcpep`, not tried before; R10 and
  R11b's are R10.1's) compiles the unit byte for byte as R10.1. No 0475c4
  function gets closer under any of them: the misses are not a compiler
  version.
  - Batch 2 (Taken 84), six more:
    - `nlaLoadBootService` (8, was 16): `v &= 0x0fff0000;` as its own
      statement gives the word r4 (the oracle's `v +2`). Left: 0x0c010000 and
      the mask swap r0/r6; the oracle matches with 0x0c010000's count -1 (or
      the mask and 8 +1), a tie of two bucket-0 numbers the statement order
      does not move. No effect: `v = *p++ & mask`, the test without `v`,
      operand orders, `v = v & mask`, `(v &= mask) != ..`, declaration orders.
      Third pass: `p[i]` (12), `if (v == ..) continue; return;` (15),
      `break` and a test of `i` after the loop (19, 20), a `do`/`while`
      (8), the constant first (8).
      Fourth pass: the oracle shows the tie (0x0c010000 and the mask both
      priori 4, profit 1). No effect: `v` as `int`, `long` or `Sint32`,
      `int *p`, a `U` on either constant, `p` set at its declaration or
      before the global's store, the compare constant as `0x0c010000 &
      0x0fff0000`, a `while` loop; worse: `i` unsigned (10), `p[i]` (12),
      `<= 7` (12), the `continue` form (15), counting down (20).
    - `FUN_8c048492` (439): ours calls `__divls` for the frame length's
      pointer difference (NAOMI shifts), so it saves PR and the frame is
      allocated differently; NAOMI also keeps the address's low byte in a
      stack slot for the checksum. Not pursued further.
    - `FUN_8c048a20` (12, was 20; Taken 120): NAOMI spills the frame pointer to a stack slot
      once more and swaps the last copy's two registers. Tried: a second
      pointer to the frame (83), statement orders of the last copy. Oracle:
      the last copy's `src` +1 halves it (d3 13 -> 7); `src = var_8c2526e4;
      src += 18` (34), `p = frame` for either reset (71), `&frame[0]` in the
      calls (89), an inline byte-copy helper for the last two copies (36).
      Third pass: the copies as counted `for (n = 0; n < N; n++)` loops
      (the 0x80 one: 20; the 18s: 32-36); the permuter (5 min, 3427
      compiles): nothing.
      Fourth pass: the oracle again: `src`'s priori +1 (d3 13 -> 7), an
      18-byte copy's `n` -1 worse (d3 18, 21).
    - `FUN_8c048b1c` and `nlaVersionInfo`: match (Taken 96).
  - Batch 3 (Taken 85), four more:
    - `nlaJAMMAAcknowledge2` (25) and `nlaJAMMAAcknowledge2Double` (17): an
      unassigned `ret` tested in the send loop gives 7 and 7 (Taken 121,
      reverted 2026-12-02: not a match). SHC reads it as `mov r15,r0`, the
      ROM's test, and the 68-byte frame follows; left, the copy loop's
      `bra` entry. Owner (2026-12-02): keep this open, the function needs
      more work; variables nothing reads do happen in this code, so the
      store `top = nlaInput6149` alone (below) is no reason to drop a form.
      The
      ROM's send loop tests `r15 == -1` (the address of the frame slot that
      holds `top` and later `nlaInput6149`), so it never retries. Ours keeps
      that behaviour with `while ((int) &top == -1)` (commented), which costs
      the shared slot (frame +4) and the copy loop's `bra` entry.
      `while (mpdrv_setcmd(...) == -1)` is 16 but retries (a test shows it);
      one plain call 59. Tried: a `ret` local's address (22), `top` reused as
      the copy pointer (19), index and pointer copy loops.
      Third pass: the permuter on `nlaJAMMAAcknowledge2Double` (5 min, 4077
      compiles): nothing.
      Fourth pass: the ROM's one slot (r15) holds `top`, then
      `nlaInput6149` before the copy loop; ours stores that value to a
      second slot (a spilled CSE, never read), hence 72 bytes. `top =
      nlaInput6149;` plus the copy as `for (p = nlaInput6149; p <
      nlaInput6149 + 16; p++) *p = *src++;` gives the ROM's 68-byte frame
      and slot (`Double` 17 -> 13, `Acknowledge2` 25 -> 21); left, SHC
      guards the loop's entry where the ROM branches to the test. Not
      kept: the store's only reader would be the never-true `&top` test,
      and the ROM's store reads as well as our spill sharing `top`'s slot,
      which a spilled (not address-taken) `top` would do; then the `r15 ==
      -1` test is not `&top`, and no C names that address. A finding for
      the owner. Others: `top = nlaInput6149` with the index loop (18; 16
      with the store between `src`'s two lines), `top` as the copy pointer
      (31, 32), `p = top`-based loops (17-23: `p < top + 16` rereads the
      slot), `p = top = ..` (23-29), a `while` (27).
    - `nlaCheckCreditEnough` (16, was 55; 18 before Taken 96): a `coin` pointer local set in
      each arm (`coin = field_0x30; coin[0] = coin[1] = 0;` /
      `coin = &field_0x30[chute]; *coin = 0;`) gives the ROM's `work + 48`
      and `@(4)`. Left: ours keeps 0 in r6 for `chute = 0` and both arms and
      merges the arms' last store; the ROM loads 0 in each. The oracle cannot
      drop 0's candidacy (0 -1: worse). No effect or worse: the pointer set
      once before the `if` (37), only in the first arm (57), `coin += chute`
      (52), separate zero stores (43), the arms swapped (37).
      Third pass: `chute` as `== 0 ? 0 : pl` (16, kept: the ROM's `bra`
      with `mov #0` in its slot); `chute ? pl : 0` (43), the `if` negated
      (18), `chute = 0; if (..) chute = pl;` (19). With it: the second arm
      as a plain indexed store (33), both arms plain (47), `coin =
      field_0x30; coin[chute] = 0;` (17), separate stores (110), the arms
      swapped (16). Left: both arms' zero still shares r6 and the last
      store merges. The permuter (5 min, before the ternary): nothing.
      Fourth pass: title's unsigned-zero rule does not reach it. The 0 is
      an allocator candidate (priori 2, r6, hoisted into the `bf/s` slot)
      whatever the zeros' types: `field_0x30` `Uint32`, `int *coin`, `0u`
      in either arm, `chute` `Uint32`, `(Uint8)`/`(Uint16)` zeros: all 16.
      The second arm as a plain indexed store (the ROM's shape there: an r1
      temporary, no merged store) is 33 with each of them, the 0 still
      hoisted. A `switch` (40-53), `else if (== 1)` (59), the `!= 0` arm
      first (41).
    - `nlaUpdateTotalTime` (6): `&var_8c2535e0` loaded before the `or` and
      `p[1]` read after the subtraction. Tried: `int`/`Uint32` for the time,
      `-=` first, operand orders, the global typed `Uint32 *` (kept: 10 -> 6).
      Then: `hi`/`lo` locals (24), an `elapsed`/`total` local (15-16),
      `p = var_8c252684` (25), every operand order of the sum (10-14), the
      RTC in two statements (6); the permuter (5 min, 1092 evaluations)
      found nothing. Oracle: only two lregs, the miss is a scratch pick (the
      second word read into r0 after the `sub`); its scratch forcing did
      not run under R10.1 then (it does since 2026-12-02: the scratch-pick tools entry at the top of Open).
      Third pass: `(Uint16)` casts for the masks (6), `volatile Uint16`
      reads (10), `* 0x10000` (6), `+` for the `|` (6). `libam.lib`'s later
      `nlam` has the ROM's bytes for this function.
      Fourth pass: `var_8c2535e0` `Uint32` (10), `now` `Uint32` (14),
      both (14), `now -= ..` first (16), `p[1]` first (10), `now + p[1] -
      start` (10), the RTC reads non-volatile (10), the RTC expression in
      the sum (27, 29); `*p` for `p[0]`, explicit parentheses, `volatile
      int`/`long` reads, a `(Uint16)` low half: 6.
      Scratch-pick pass (2026-12-02, R10.1 tools): one pick. Forcing
      `p[1]`'s pick (unit pick 1669) to r0 gives the ROM's listing, the
      schedule included. It takes r1 because r0 holds `var_8c2535e0`'s
      value as a cached variable (category 4; r1 is empty but the last
      pick, 3); the ROM's source leaves r0 uncached there. `var_8c2535e0`
      `volatile`: r0, but the address load stays after the `or` and
      `nlaInitSystem`'s write moves (2, writer 4); a `volatile` cast at this
      read 12; a one-element array 14 (writer 16); `now -= ..` first puts
      the load before the `or` but rotates the registers (16).
  - `FUN_8c048492` now 257 (was 439): `(addr & 0xff) << 24` in the frame
    header (the ROM keeps `addr & 0xff` in a frame slot for the checksum)
    and the checksum loop as `do {} while (--i)`. The `__divls` is not the
    pointer types: SHC hoists the constant divisor 4 of
    `var_8c253348 - var_8c253344` into a callee-saved register (r9), and a
    register divisor is a call; the ROM has no register left for it (r8 holds
    the checksum, which ours spills). `((int) p - (int) q) / 4` and
    `(Uint8 *)` casts hoist it the same way; goto loops, `register`,
    `char`/`Uint8` sums made it worse. Stopped there. Oracle (one run): 4 is
    a candidate (priori 10, r9) and forcing cannot drop a candidate, so the
    ROM's source must have fewer uses of 4 per block.
    Third pass: the checksum as `for (i = 0; i < 24; i++)` (269).
    Fourth pass: the frame length through a `#pragma inline` helper
    (454-458, it moves the whole unit), an `(int)`, `(Uint32)` or `(long)`
    cast of the difference (257), the `- 3` inside it (263).
- **`cart`: every function matches and the unit builds from C** (Taken 144;
  built with SHC 5.0 since Taken 104). Before Taken 144, one function did not
  match (`nlaPFSBDecodeRead`), so the unit was built from `naomi/asm/0474b0_cart.src`.
  Counts under SHC 5.0 (`naomi_wip/helpers_cart/tcc.sh`, now through
  `UNIT_SDKS`): Request 0, Read 55. The passes below measured R10.1's SHC
  unless they say otherwise. Both differed only in
  registers: `nlaPFSBDecodeRequest` in three scratch picks (`&nlaPFSBBank` and
  0xc000 swap r0/r1; the loop's index copy r1/r2), `nlaPFSBDecodeRead` in its
  allocation (`&nlaPFSBBank`, 0x4001 and the port's low-half address tie at
  priori 4; NAOMI holds the address in r0, the low half in r13 and reads the
  data into r13). Measured without effect: the `|` operand orders, `& 0xffff`
  for the casts, `0x4000 | 1`, a 32-bit offset with the flags in bits 31-30,
  locals for the offset, the count and the read word (and their types and
  declaration order), the parameters' types, `volatile` and `Uint16` flags,
  the flags' name, the early return as `if`/`else`. The forcing oracle runs on
  `naomi/src` units after two local patches (`fleet2/oracle/m`: `paths.py`
  lists them, `force.py` links `naomi/`); its scratch-pick listing is wrong
  under R10.1. Counts (`naomi_wip/helpers_cart/tcc.sh`): Request 12, Read 71.
  Pass 2 (2026-11-30, no change kept):
  - `nlasec.lib` (rev 1.4, Jan 2000; `nlasec.h` rev 1.3 added
    `nlaNRSDecodeRead`, the ROM's is older): its `DecodeRequest` is byte for
    byte our compile, picks included, so the ROM's rev differs in source (or
    compiler) there. Its `DecodeRead` has the ROM's prologue allocation (LOW
    r13, 0x4001 r11, `&nlaPFSBBank` r0) and reads into r13, but shifts the
    size in place (word in r7); ours differs from both.
  - Read, oracle: LOW, `&nlaPFSBBank`, 0x4001 and HIGH all tie at pr=4, so
    their rank order follows the lreg set (any loop-local change reshuffles
    it). The ROM's order is LOW > bank > 0x4001 > HIGH; the rank-2 callee-saved
    lreg is renamed to r0 by a later pass unless its register is reused (the
    ROM keeps r13 because the loop's read shares it, and renames bank's r12).
    `reg:` forcing with a separate read local (`Uint32 data; int word`) gives
    the ROM's loop (copied `size / 2` in r7, word r6, i r4, read r13); the
    prologue then renames HIGH instead. Not reached from source.
  - Read, measured: `Uint32 data` + `int word = (Uint16) data` 77;
    `Uint16 word` 73 (`shlr8`, the ROM shifts with `shad`); `(Uint16) data`
    at the uses 73; `& 0xffff` 71-77; `dst[0]`/`dst[1]`, `dst += 2` 81;
    `Uint16 data` 77; `Sint32` 77. Permuter 5 min: only the last three port
    stores moved into the `for` init (T1, not a source form).
  - Request: a `bank` local 28; `(Uint16) nlaPFSBBank` 12; four more `|`
    orders 12. Its picks fit `0xc000` being picked before `&nlaPFSBBank`
    (r1, then r0); the ROM picks the bank first.
  Pass 3 (2026-12-01, no change kept):
  - **The ROM's nlasec was built with an older SHC.** The unit as it stands,
    compiled with `dc_sdk/100j`'s SHC 5.0r28 (also 120j's 5.0r32, 130j's
    5.1r01; matching options, the headers inlined since those SDKs choke on
    `includes.h`): `nlaPFSBDecodeRequest` matches (12 -> 0, `AccessBank`
    still does), and Read's push order and prologue scratch picks become the
    ROM's (71 -> 55; 57 with 5.0r32/5.1r01). 142j's 5.1r04 and 155j/R10.1's
    5.1r08 give 12/71. So Request's picks are a compiler difference, not
    source; `cart` is built with SHC 5.0 (Decided 2026-12-01, Taken 104;
    no other unit wants one, see the next item).
    Script: `naomi_wip/matching/out/cart/vers/cc.sh VER FILE.c`.
  - **The other units, same axis** (the C unchanged, `tcc.sh`'s options;
    functions with a diff / diff lines; 142j's output is 155j's byte for
    byte):

    | unit | fns | R10.1, 142j | 130j (5.1r01) | 120j (5.0r32) | 100j (5.0r28) |
    |---|---|---|---|---|---|
    | `0475c4` | 127 | 13 / 504 | 36 / 1018 | 36 / 1018 | 72 / 1480 |
    | `cabinet` | 57 | 9 / 411 | 14 / 507 | 14 / 507 | 30 / 655 |
    | `title` | 100 | 8 / 267 | 15 / 544 | 35 / 1021 | 86 / 1647 |

    (`cabinet`'s 9 count `compareStage`/`compareScore`'s trailing `RTS`.) No
    function gets closer under an older SHC and many that match break, so
    libam's `nlam` and the game were built with 5.1r04 or later; only
    `nlasec` is old. Script: `naomi_wip/matching/out/shcvers/run.sh`.
  - Read, under 5.0r28, what is left is allocation only: LOW must be the
    rank-2 lreg (r13), the bank r12 (renamed to r0) and 0x4001 r11, with the
    loop's read in its own lreg sharing r13. R10.1 oracle: `order:1,4,3,2`
    gives that rank order; the late pass then renames LOW's r13 to r0, unless
    the read is a separate local forced to r13 (`order:1,4,3,5,2 reg:10=r13`
    on the `data` variant leaves only scratch picks).
  - Read, measured (R10.1 / 5.0r28): the loop counter as the dead `addr`
    parameter, `for (addr = 0; addr < size / 2; addr++)`, 58 / 38 (the ROM's
    loop: `size / 2` copied to r7, the counter in r4); known, not applied
    (Decided 2026-12-01). Also `key` reused as the word 65 / 49, `key` as the raw read
    62 / 42, a `data` local 70-77 / 48-65, `Uint16 word` 42 (5.0r28), `&
    0xffff` 38, the assignment inside the store 54, `nlasec.h`'s
    prototype types (`char *`, `unsigned short passcode`) 71, `int`/`long`/
    `unsigned int` bank 71 (`short` 73), `0x1fff8`-style register offsets
    with `>> 16` and `| 0x4000`, a `#pragma inline` helper, port macros as
    `base[n]` or `base + n`, `int i`, `i` declared second, `size >> 1`,
    `size /= 2`, a `while` loop: 71. Request (R10.1): `addr += 0x20000` 41,
    `src[i]` 25, `0x20000 + addr`, `0x8000 | 0x4000` 12.
- **`io`'s cabinet part: every function matches** (57; `IoRankInsert` by Taken 134, `readReplies` by Taken 132, `IoSendOutputs` by Taken 131, `IoApplyVolume` by Taken 117), and `io`'s
  NAOMI object is built from C since Taken 135 (the archive in `naomi/asm/matched/023468_io.src`; the C is
  `src/core/012324_io.c` under `NAOMI_CHANGE_CABINET_IO`, Taken 105); its C, D and B match. Counts are diff lines (`cc.py`, `naomi_wip/helpers_cabinet`;
  `try.sh` splices a variant in, `oracle.sh` runs the forcing oracle,
  which names the unit `012324_io`; `compareStage`/`compareScore` show 2
  lines there, the archive's `.DATA.L H'0009000B`, same bytes).
  Declaration pass (2026-12-02, no change kept; `IoApplyVolume`'s
  `scene` is `int` since Taken 115, all four counts as they were):
  `var_tally` `Uint32`, `var_playStart` `int`, `CabinetRankEntry`'s
  bytes `Sint8` (`IoRankInsert` 150), `CabinetOutputs.lamps` `Sint8`,
  `var_switchBytes` `Sint8` (`IoReadSwitches` 0 -> 2), `var_analogs`
  `Sint16` (`IoGetAxis` 0 -> 4), `JvsBoard`'s switch info `char`
  (worse); `var_outputs` is one object (the archive reaches `+H'2`).
  The earlier note that `ClearMacFiles` matches compiled alone was wrong (it
  misses alone too; its fix was source). A function added at the top of the
  file moves no later pick. The rest, with what was measured:
  - `IoApplyVolume`: resolved by Taken 117 (6 -> 0: dead code at the
    head of each arm). Earlier passes:
    `IoApplyVolume` 6: `CabinetVolumes *` and `SndSetAdxVol` swap
    r13/r14. No effect: the condition inverted (`== 0` arm first), a
    `SystemSettings *` local; worse: no `volumes` local (17), `if`/`else if`
    for the switch (32), case 1 as a `break` guard (13), a settings pointer.
    Third pass: the registers are the ROM's; what differs is the order of
    the two entry pool loads (`&SndSetAdxVol` first in NAOMI) and the
    zero arm's scratch pick (r3, ours r2). No oracle priori/order change
    moves it (T1 at best). No effect or worse: `volumes` assigned after
    its declaration (6), `case 2: case 0:` (10), case 1 first (39).
    Permuter 5 min: nothing (48 compiles). Fourth pass (oracle: the four
    lregs as listed, `&SndSetAdxVol` ranked first): no effect: the zero
    arm `break`ing into case 1 (fallthrough), its `return` instead of
    `break`, `== 0`/`!(.. == 0)`/a bare test, a `Sint8 *` volumes, a
    `const` one, a `default: break;`, `FALSE`, `switch ((int)scene)`, case
    1 as `if (== 1) break;`, a `SystemSettings *` local before or after
    `volumes`; worse: no local with the zero arm first (17), `== 1` for
    case 0's test (12), `> 0` (10), the flag in a local (18). Volumes
    applied once after the switch, the other arms `return`ing (13): the
    zero arm then picks the ROM's r3, but its last call merges into the
    tail's.
    Fifth pass (title's levers): none applies. The zero arm's three
    calls already match (no constant to split); `!flag` with the arms
    swapped, a bare test with the nonzero arm first, `!(.. == 1)` for
    case 1, a `SystemSettings *` local: no effect (6).
  - `IoSendOutputs`: resolved by Taken 131 (136 -> 0). Before, 136: NAOMI adds each index to the row separately
    (`len + 2`, then the row); ours folds row + `len` once. Sega's own
    `nlajamma.c` writes the same shape (`j = Bytes[node]; Cmd[node][j + 0]`)
    and its compile folds. No effect: `Uint32`/`Uint8`/`Sint16` `len`, `j +
    0`, `2 + len`, `char` rows, `*(row + (len + k))`, an `int *` to the count
    (with `len` or read each time: 145), the count read at each index (139).
    The ROM keeps `&nlaJAMMAAddCommandBytes[node]` in a frame slot for the
    final `+= 5`. Not retried in the third or fourth pass.
    Fifth pass: no constant is shared or derived here. No effect: the
    SDK's `char` for `nlaJAMMAAddCommand`, `node`/`len` assigned after
    their declarations; worse: `Uint16 len` (143), the count stored as
    `len + 5` (139).
    Sixth pass (combination search, about 70 edits): nothing below 136.
    A one-dimensional index (`((Uint8 *)nlaJAMMAAddCommand)[node * 0x20 +
    (len + k)]`, 179) is the only form that keeps `len + k` apart from
    the base and puts `&nlaJAMMAAddCommandBytes[node]` in a frame slot,
    as NAOMI does, but with `node * 0x20 + len` as the common part where
    NAOMI has the row (`node * 0x20 + &nlaJAMMAAddCommand`) and `len`.
    No effect: the SDK manual's spelling (`int i, node; i = ..; [i + 0]`),
    an `int *` count with `len`, `(int)` address sums, `k + len`, the
    stores reordered; worse: empty dead blocks between the stores
    (151-202), a `volatile` row (diagnostic, 134 but still folded).
  - `IoRankInsert`: resolved by Taken 134 (91 -> 0). Before, 91 (Taken 133: the shift loop's shape; 95 after Taken 118: `time` one local; 151 before).
    Left: `entries` and `entry` swap r12/r14, and the loops: NAOMI's
    shift loop counts `j = 8` down to `i` with two pointer IVs, its
    rank loop is `j = 0..8` over `[j]`/`[j + 1]`; ours keeps `j = 9; j
    > i` and `j = 1..9` (NAOMI's shapes on the new base: 118, 131, both
    129). Combination search (`naomi_wip/io_combo`, 15 edits up to
    triples): nothing below 95. Before Taken 118 (151, was 182, not
    retried in the fourth pass): keys are now an `int[10]` (frame 72
    as NAOMI's) and the rank loop runs `j = 1..9` over `[j - 1]`/`[j]`. Left:
    NAOMI keeps `time` in r9 and `&init_compares` in a slot (ours the other
    way, frame 76), and its shift loop counts `j = 8` down with two pointer
    IVs (`j + 1` not folded into `j`'s). `j = 9; j > i` over `[j - 1]` gives
    the two IVs but the count 9 (170); a `k = j + 1` local 154; `src`/`dst`
    pointers 191; the rankings indexed through `table` 206-239. Permuter 5
    min: only temporaries. Third pass: the rank loop in NAOMI is `j =
    0..8` over `[j]`/`[j + 1]`, `rank = j + 2`, with `[j + 1]` computed
    from `j + 1` (not folded into `[j]`'s address) and the rank read and
    `else` store through strength-reduced pointers. Ours folds `[j + 1]`
    as `[j] + 16` in both loops: `j = 8; j >= i` shift loop 170, `j =
    0..8` rank loop 170, both 174, a `k = j + 1` local 153, `a`/`b`
    entry pointers 170. Oracle: `time` priori +1/+2 or first in the
    order puts it in a register but breaks the rest (d3 90-92).
    Fifth pass: ours keeps 9 in r8 and derives 128 from it (`add
    #119`); NAOMI loads 0x80 fresh and has no 9 or 8 register (its `mov
    #8`/`mov #9` are per use). With NAOMI's loop shapes (`j = 8; j >=
    i` over `[j]`/`[j + 1]`, `j = 0..8`, 174) ours keeps 8 and 10 and
    derives 128 from 8. The SDK's `unsigned long` for `now` (and
    `time` unsigned): no effect; worse: `i <= j` (187), `j <= 8` (173),
    `i <= 9` (177), `nlaGetTotalTime()` inline (177).
  - `defaultSettings`: resolved by Taken 114 (37 -> 0: the warning flag
    unsigned, the range pointers first). Earlier passes had found the
    split 0 web and the 0xa0 derived from 0xff; the oracle's order with
    a unified 0 (memset's `0U`, not kept) put 0/255 in r13/r7.
  - `IoUpdateCredits`, `IoReadSwitches`: resolved by Taken 113 (12 -> 0
    each: the system-switch byte a scalar). No spelling of the `[0]`
    test moved them in four passes; the fifth's `== 0`/`!`, `!= 0`,
    split and nested tests, `U` constants and casts, locals did not
    either (an `int` local, 9, fixed the later picks only).
  - `readReplies`: resolved by Taken 132 (53 -> 0). Before, 53 (was 83, then 55): the reply as nlajamma.c reads one
    (Taken 97). Left (oracle): the reply and the switch-row pointer swap
    r6/r7 (they tie; forced, d3 33 -> 20), and NAOMI computes the
    acknowledge row's offset last, in `node`'s register. No effect or
    worse: the sum's operands swapped (55), `(int)nlaJAMMAInput[node]`
    without `&[0]` (55), an `offset` local as nlajamma.c has (91),
    `reply` assigned after the declarations (53). Permuter 5 min: one d3
    step (33 -> 32), not identified (the run was cut at its timeout).
    Before: `bytes`, `players`, `analogs` in that order
    (permuter; 24 orders measured with `reply`). Left: NAOMI computes the
    input row's offset first and spills it to the first slot; ours the
    acknowledge row's. No effect: the reply as `Input[node] + Ack[..]` in
    three spellings; an unused scalar anywhere in the declarations.
    Fourth pass: the first reply as `&nlaJAMMAInput[node][Ack[..]]` or
    with the sum's operands swapped, the second as it is, 51 (not kept:
    two spellings of one read, and the ack row is then computed first);
    both reads either way 55, mixed the other way 57. `reply` declared
    right after `node` (83), after `board` (79), after `switches` (71).
    Fifth pass: the 0 in r13 matches, so the unsigned rule has nothing
    to split; oracle baseline as before (d3 33, the two row offsets in
    frame slots). No effect: `nlaJAMMANodes != 0 ? 1 : 0`, `*reply ==
    1U`, `char *reply`, the SDK's types (`char *` for
    `nlaJAMMAAcknowledgeIndex`, `char` for `nlaJAMMAInput`: 55); worse:
    `== 0 ? 0 : 1` or `!nodes ? 0 : 1` (57), `analogs > 0` (58).
    Sixth pass (combination search, `naomi_wip/io_combo`, about 60
    edits, 18 combined up to triples): nothing below 51 (the first sum's
    operands swapped, or `(int)nlaJAMMAInput[node]`, alone). No effect:
    the counts read inline (`nlaJAMMAInfo[node].switchInfo_0x94[2]`, as
    the error screen does), a second local for the analog reply, an
    empty dead `if (0)` anywhere but before the first test (51);
    worse: `node` by `if`/`else` (113), a row pointer for the switch
    bytes (71-111), `Uint8` counts (95). Oracle: forcing the reply into
    r6 orders the input row's copy as NAOMI's (d3 33 -> 20); left are
    the acknowledge row computed in `node`'s register (NAOMI computes it
    last) and the second reply's reload into r5 with 0x88 in r0 (ours r0
    and r2), which no spelling of the second read gives.
  - C section: resolved by Taken 100 (the two strings are `input`'s
    initializer literals, padded to 4).
- **`title`: every function matches and the unit builds from C** (Taken 141; 100; `TitleDrawPrompt` by Taken 139, `drawRows` by Taken 138, `stopMapTask` by Taken 128, `TitleStart` by Taken 115; `stopMapLoading`,
  `nameEntryInput` and `nameEntryConfirm` by Taken 109-110); the unit was
  built from `naomi/asm/028ce4_title.src` until Taken 141 (Taken 88, 98, 101).
  Counts are `naomi_wip/helpers_title/tcc.sh`'s. Fourth pass: the
  oracle's scratch-pick hooks (`--picks`, `scratch:`) and the w14gen
  `regstate` tool read 1.55J's `shcgen.exe`; NAOMI's (R10.1
  `UtlDevHitachi`) is a different binary, so they report nothing usable
  for r0..r3 picks here. Ported since (2026-12-02: the scratch-pick
  tools entry at the top of Open).
  Declaration pass (2026-12-02): Taken 115 (`TitleStart`). No effect
  or worse for the rest: `CabinetRankEntry`'s fields signed or `score`
  unsigned (`drawRows` 18-22), `CreditData.status` `Uint32` and
  `var_creditInfo` reached as an array (`TitleDrawPrompt` 44),
  `MenuState.timer_0x68` `Uint32` (115), `var_tampered`,
  `var_gameMode`, `var_isAttractDemo`, `var_prevStopSegment` `Uint32`
  (`stopMapTask` 36), `CourseVariants.course` `Uint32` (72),
  `variants` `int` (38).
  - `drawRows` (18): agent pass (2026-12-03, `naomi_wip/r10_picks/agent_e`,
    its `sim*.py` reproduce the compiler's lreg sort): `order:` swapping
    only ranks 18/19 (`y`, `rows`: priori 7, profit -3, the unstable sort
    keeps first-use order) gives the ROM's bytes, but nearly every
    perturbation that flips them also flips 88f/32f (both profit -2; the
    ROM keeps 88f in fr12): dist 2. The one single change that gives T4:
    the int 0's priori 9 -> 7; its uses weigh 1 (`row = 0`), 4
    (`rows->counter_0x0c = 0`) and 4 (`i = 0`), so no removal subtracts 2,
    and `0u`/`0L`/casts fold to the same constant. Inserting one new
    candidate (a bucket-0 constant later in the chain with profit >= -1,
    or a variable first used between `row` and `y`) fixes both ties in
    the model; the natural ones tried change the code (`shown` 54, a
    `RowFilter` local 59). About 60 more forms: 18 or worse (list in the
    agent's `v_dr*.py`).
    Before: the frame slots of `y` and `rows` swap (NAOMI: y at
    sp+4). They tie (priori 7, profit -3); forcing either by one priori
    gives dist 2, not a match; forcing the slots, worse. No effect or
    worse: `break` for the filter's `return`, the for-init and step
    orders, `y = y + 32.0f`, `rows` assigned before the loop, `(x += 1)`.
    Third pass: every order of the four initialised declarations (11; best
    24), `rows` set inside the highlight `if` (`rankingShown`'s lever, 44),
    no `rows` local (81); the uninitialised ones' order (`y` first or last,
    `rowY` before `y`, `row` last, `i` before `x`): no effect.
    Fourth pass: oracle `pf:19=-2` (rows' profit -3 -> -2, or -1, 0) gives
    the ROM exactly; rows' priori +1 does not (32f and 88f then swap
    fr12), nor does lowering y's profit (dist 2). So the change is
    profit only: rows' clash mean (35 clashes, priori sum 365, mean 10.43)
    must fall below 10, e.g. two more priori-2 values live with it before
    the loop, with its own priori unchanged. No natural form found: a
    `table` local for `screen->table_0x0c` in three places (18, 26, 34),
    a `mode` local (139), the highlight condition's operands swapped (38),
    `>= 16` (24), the two highlight `if`s merged (21), `rows` assigned
    after the declarations (44), `y` first (18), `rowY` set after the
    highlight block (16, not kept: it only moves code), `y += 32.0f` in the
    body (30), `entry++` in the for step (18), `<= 9` (27).
    Combination search (2026-12-02, `naomi_wip/title_combo`): 18 hunk
    moves (a `table` local, `y = 0` before the `for`, `y +=` in the body,
    `entry++` in the step, `break`, `> 9`, the highlight operands swapped,
    the counter incremented as a statement, no `(int)` cast, `rows`,
    `stageSprite` or `entry` assigned after the declarations, the score
    tests as `> 9`/`> 99`, `rowY += 8.0f`, the name test `< 0`, `24.0f *
    i`, the counter reset as its own `if`) score 18-131 alone, and none of
    their 834 pairs and triples goes below 18; dead blocks before the
    loop (empty, a store through `rows` or `entry`): 18-63.
  - `TitleStart`: resolved by Taken 115 (11 -> 0: `var_gameStarted`
    unsigned, `IoApplyVolume`'s `scene` signed). Before it, (11; 20 before Taken 111): `var_loadingStarted`'s zero
    is a copy of r14 (`mov r14,r2`), `var_gameStarted`'s, just before it,
    is r14 itself. Earlier passes: no effect from both chained stores,
    `(int) NULL`, `0u`, the two stores swapped, `var_loadingStarted`
    cleared after `njGarbageTexture`, `FALSE` for the queue counts; worse:
    no `menu` local (40), `menu` set at the top or before `TaskInstall`
    (22). Fourth pass: the rule behind Taken 111 (an int zero right after
    an unsigned zero store gets its own copy) gives the ROM with
    `var_gameStarted` unsigned (`Uint32` or `unsigned int`; 0, the right
    symbols), but that breaks `attract`'s `guideMode` (its `= 1` store
    then shares a 1 register with `IoGetSwitches`' unsigned arguments, 29
    lines), so `var_gameStarted` is signed. `var_loadingStarted` unsigned
    leaves a dead `mov r14,r1` and stores r14 (8, not kept); with the two
    stores swapped it matches modulo symbols only (the copy lands on
    `var_gameStarted`; the test catches it). `Sint32`, `Bool` for
    `var_gameStarted`: no effect; `unsigned short`: worse. Open question:
    what unsigned zero precedes `var_loadingStarted`'s store in NAOMI's
    source.
  - `TitleDrawPrompt` (20 after Taken 124, 40 after Taken 122; 44 before): NAOMI keeps `&anim` in r5 and
    `&var_creditInfo` in r6 from the entry (two-reference values, frame.md
    9) and sets `blink` before the array copies. A `CreditData *credits`
    local as in `TitleDrawCredits`: no effect. Closest (34) was `int
    *status` and `NJS_TEXANIM *tanim` locals, not kept: invented. Third
    pass: `menu`/`blink` and a `credits` local in five declaration orders
    (44, one 48); permuter 5 minutes, nothing (T1 dist 15). Fourth pass:
    r5 and r6 are each read once (`sprite.tanim = &anim`, the switch's
    `status` load); a single reference is not an allocator candidate, so
    something else referenced each before the dead-code pass removed it:
    the retail dead-debug-code fingerprint. A finding for the owner: no
    plain C gives it, a dead `if (0)` would. Probes (not kept): dead
    references to both at the top (71) or the end (74), a dead `njPrint`
    of both at the end (44) or the top (118); the right placement was not
    searched. Fifth pass (owner accepted a dead `if (0)` here; ~580
    variants, 16 placements, nothing kept): best 22, one block before the
    switch or at the top of `case 1:`, `if (0) { njPrintD(NJM_LOCATION(0,
    0), anim.u1, 3); njPrintD(NJM_LOCATION(0, 1),
    var_creditInfo_8c1d8d20.player_0x00[0].status_0x0c, 1); }`: `blink`
    lands in r11 as in the ROM, but `&anim`, `&var_creditInfo` and `blink
    = 0` still load at their uses, not at entry. Any two fields of the
    same two objects give 22; either print alone 44 or 86, one print of
    both 86; an empty `if (0) {}` at the top 95; two blocks 52 at best.
    The entry loads point at dead uses on both sides of the timer
    if/else, which no placement gives: perhaps a different structure
    there (a debug path around the timer). Sweeps:
    `naomi_wip/title_if0_sweeps/`.
    Sixth pass (combination search, `naomi_wip/title_combo`): Taken 122
    (`blink` first, 40). SHC emits a block's initializers in declaration
    order, and puts a frame constant (`&coinPos`, `&startPos`) next to its
    array's copy: NAOMI's `&anim` beside the first copy is that placement,
    so the ROM had `&anim` as an allocator candidate (two address uses
    alive at ranking), which nothing tried gives. No better: dead non-call
    uses (`sprite.tanim = &anim`, the status read into `blink`) at 13
    places, alone and in pairs, under `if (0)` or `if (0u)` (~400; best
    39); an `if (0)` whose 0 is also a hoisted register constant keeps
    its test and body (`tst r9,r9`), while `0u`, `0.0f` or a null pointer
    are removed whole; `tanim`/`credit` pointer locals in 156 declaration
    orders (34 at best: `credit` and `blink` before the arrays put
    `&var_creditInfo` in r6 at entry, `tanim` still lands after the first
    copy); the arrays in an inner block (34-76); the sprite fields set
    before the timer or at the top of `case 1:` (46-60); unused
    initialised locals (`status`, `credit`, `tanim`, `anim.u1`; 40-74);
    with `blink` first, the two dead `njPrintD` before the switch or in
    `case 1:` 20 (not kept: they leave the entry loads they should
    explain), dead uses of `&anim` as an address (`njPrintH`, a dead
    `njDrawSprite2D`) 40-55. Probes: live second and third `&anim` stores
    do not make it a candidate; `&var_creditInfo` is one with a dead read
    (pr 2, no register), forcing it into r6 crashes shcgen.
  - `stopMapTask`: resolved by Taken 128 (36 -> 0). Before (36 after Taken 112; 116 before): NAOMI loads 10.0, 32768.0 and 1 into
    callee-saved registers, and `var_tampered_8c173ca8` into R4, before the switch;
    `rand()`'s quotient goes through FR4 and the int through R4. Locals
    for all of them, assigned after `TaskUninstall`
    (`ten`/`randMax`/`one`/`flag`, `f = rand(); f /= randMax; flag = f *
    ten;`), bring it to 44 (map and the variants pointer swap R12/R13, the
    `showNameEntry` arguments' order); not kept, they are invented. No
    effect or worse: their declaration order, `!(x % 7)`, `> 1` vs `>= 2`,
    a `#pragma inline` helper. Oracle: baseline dist 14 (variants r14, map
    r13, 1 r12). Third pass: `map` declared first, 116 (kept; `map` then
    `variants` before the arrays, the same); an early `return` for the mode
    test, `variants` set at its declaration: no effect. NAOMI also tests
    `% 7` with `tst` (ours `cmp/eq #0`), and its int and float
    intermediates are allocated (fr4, r4), i.e. variables. Fourth pass:
    Taken 112 gives the hoists, fr14/fr15 and the 1 in r14 as NAOMI has
    them. Left: `map`/`variants` (NAOMI r13/r12, ours r12/r13) and case
    1's tail, whose third argument (`mov #0,r6`) ours schedules into the
    join after the ternary, NAOMI before it. Oracle: `order:1,3,2` or
    `pf:3=6` (map above variants) fixes the registers and leaves the tail
    (d3 51 -> 38); variants' priori -1 or map's +1, no. No effect or
    worse: `0u`/`FALSE` for case 1's third argument (36), the ternary as
    `< 2 ? 0 : 1` (41) or `>= 2` (39), an `if`/`else` around the call
    (92), the last `break` dropped (39); the roll as `f = rand(); f /=
    32768.0f;` or `n = f / 32768.0f * 10.0f` (same as kept), no float
    local (76), a comma expression in the `&&` (163); `variants`
    initialised at its declaration, declared first, set in case 0 only
    (84), the locals' order: no effect.
    Combination search (2026-12-02, `naomi_wip/title_combo`): NAOMI sets
    the call's third argument before the first's ternary (`mov #1,r6` in
    the `bf/s` slot), ours at the join after it. No better: 41 spellings
    of both calls (the ternary as `<=`, `>=`, `<`, `!( )`, parenthesised,
    with `1u : 0u`; the third argument `0u`/`1u` or `FALSE`/`TRUE`; the
    rank in a local) 36-107; 14 hunk moves (`variants` set before
    `TaskUninstall`, `freeGroup` or the mode call, the two calls swapped,
    `kind`, `course` and mode-pointer locals, `!(roll % 7)`, the tamper
    test as a flag, `freeGroup(state)`, declaration orders, the last
    `break` dropped) 36-115, and none of the 696 pairs and triples of 16
    of them goes below 36.
- **sh4objtest cannot test the ROM port.** Its memory is one flat buffer, so a
  write to 0xa05f7000 allocates ~2.7 GB and the worker dies; the suite then
  counts the file as 0 files and still passes (as it does for a PHP fatal
  error, e.g. a helper named like a `TestCase` method: check the file count). Only `nlaPFSBDecodeRequest`'s refusal
  is tested; the port tests wait in `~/code/tweaking/naomi_wip/cart_register_tests`
  for P1/P2 addresses to map to physical ones.

- **Left untested: `passenger`'s Ome BGM case** (`stopSceneTask`'s end and
  `skipStopTask`): NAOMI's Ome arm sets no track, so the call passes whatever
  r5 holds; nothing real to assert.
- **Suite-level data in sh4objtest (proposal, 2026-11-30; superseded by
  Taken 99-100: the strings are `input`'s, the copies are gone).** A string NAOMI moves
  out of a unit becomes an import of it, and a test reading it must
  `rellocate` it, so the DC test gets a NAOMI copy. 11 copies: 10 of
  `asset_queues` (`_const_dataEmpty_8c04ef04`,
  `NAOMI_CHANGE_DATA_EMPTY_IN_CABINET`; 74 `rellocate` lines) and
  `IoCheckColdBoot` (`_const_fortyFive_8c04ef10`,
  `NAOMI_CHANGE_FORTY_FIVE_IN_CABINET`). 9 differ from the DC test by that
  line alone; `taskLoadQueuedTexlists` and `taskLoadQueuedPvms` also add
  `NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS` cases and stay. The other 65
  NAOMI copies change behaviour (flags, Rev A), not setup.
  Options:
  - (a) A setup closure in the suite (`'setUp' => function () {
    $this->rellocate(...); }`): open-ended, and `--parallel` sends work
    items as JSON, so workers would have to re-require the suite.
  - (b) A shared trait: the DC tests still call it per test and must know
    when; it collapses into (c) or into an unconditional `rellocate` of a
    NAOMI name in a DC test.
  - (c) Branch on the version: there is no helper (`isAsmObject()` is
    per-file, a path check); NAOMI `if`s in 74 DC test bodies.
  - (d) Build side: define the string in `asset_queues` under
    `UNIT_TESTING`, in the C and the archive. A test-only definition the
    real object lacks.
  - (e) A suite-level `data` map, values as raw bytes:
    `'data' => ['_const_dataEmpty_8c04ef04' => "DATA EMPTY\0"]`. Before each
    test runs, the runner allocates and fills each entry and resolves the
    import to it, unless the object defines the symbol or the test already
    resolved it (after the test method, so the test's allocations keep
    their addresses). It rides to workers like `callBlocklist`.
  Recommended: (e). It says what the NAOMI build does (the rest of the
  program defines these), in naomi/tests.php, with the DC tests untouched;
  sh4objtest gains one suite key and ~20 lines in `Runner`. It removes the 9
  pure copies (the groups list `../tests/` again) and the `rellocate` lines
  from the 2 that stay. No sh4objtest-free option removes them without
  NAOMI knowledge in DC tests or test-only definitions in the build.
- **Rev A test suite.** None exists, so a DC test can fail under Rev A behaviour
  that NAOMI inherits (as `FileSelectIsSaveValid` did).
- **Dead-code `if (0)` guesses** in `render`, `traffic` and `bus_camera`, each
  inside its flag.
- **Inferred names to confirm** (evidence gathered 2026-11-30; nothing renamed):
  - `var_relineMode`: "reline" confirmed, from the ROM's own asset names
    `s_`/`w_reline_bus.dat` (`route`). Only 0 (`title`, `game`'s
    `runStartViewTask`) and 1 (`runPhaseTask`'s off-course phase 7) are ever stored,
    so it is a flag; `Mode` is ours (`var_relining` would fit as well).
    "Reverse beep" confirmed: NAOMI's `BUS.MLT` gains a MIDI bank 2 (one
    program, one 0x60-byte sequence) whose sample is a steady full-scale tone
    (181 cycles per 2000 samples, ~2 kHz at 22 kHz); `bus_input` plays it
    looped on shifting into gear 5 (reverse, docs/gameplay.md) and stops it
    on shifting out.
  - `IoGetSwitches_8c024c7e(edge, mask)`: confirmed; `edge` 0 reads
    `held_0x00`, 1 `pressed_0x04`, and a `mask` above 0xff is player 2's
    byte. `IoVibStart_8c0242f4(pattern)`: confirmed, it indexes
    `init_vibPatterns[motorType]` and a higher one overrides a running one.
    Its asm only accepts 3 to 6 (6 = idle), so the callers' 0, 1 and 2
    (`drive_cue`, `bus_input`, `grading`'s hard brake) do nothing in NAOMI;
    only the knock-back and wall-hit 3 to 5 play.
  - `var_8c173cac`: checksum-fail flag confirmed; only `stopMapLoading`
    sets it (1, when the sum of the 32 bytes read from the cartridge with
    `nlaPFSBDecodeRead` key 0x4891 differs from the stored word) and
    `GameInit` clears it; a name: `var_checksumFailed_8c173cac`.
    `const_dataEmpty_8c04ef04`: confirmed, it is the string "DATA EMPTY"
    (DC's `asset_queues` literal).
  - `njSetPvmTextureList`/`njLoadTexturePvmMemory` (`078cb8`): confirmed.
    `078cb8` is R10.1 `ninja.lib`'s `njLoadTexturePvmFile_` in another
    revision: its 17 exports in the same order, 11 byte-identical with
    relocations masked (`njSetPvmTextureList` at 8C078F9C exactly; its
    twin `Njutil`'s `nuSetPvmTextureList` is ruled out by the neighbours),
    `njLoadTexturePvmMemory` at 8C07A0C8 the same length (0x608) and the
    same bytes but one in-module `bsr` displacement (shifted by 2: the
    revision's `njSetTexListToPvm` is shorter). The other byte-identical
    ones got their names too (Taken 90).
  - `pdGetPeripheral` (`073374`, 8C073870): confirmed. `073374` starts
    with R10.1 `shinobi.lib`'s whole `pdmain_` object (0x6C4 bytes, masked
    relocations, one hit); dcmatch's scan of the ROM labels it the same.
    Its other exports with a label in the unit got their names (Taken 90).
- **StopSetup: revisit the dead `if (0)` placeholder** (Taken 48). NAOMI keeps
  `totalSegments` in R11 and `&var_currentCourseConfig` in R10; without the
  placeholder ours is the other way (priority 7 each, profit 2 vs 1).
  - No DC-neutral respelling was found. The closest, an ungated dead call
    `if (0) { AsqGetRandomInRangeA_8c012178(totalSegments); }`, kept orig
    identical but swapped r4/r5 in Rev A's pick loop.
  - Forcing oracle (batch 9, NAOMI reference): the single changes that match
    are `totalSegments` +1, `extraStopCount`, `activeStopCount` or the
    `segmentHasStop[pick]` CSE temp -1, or constant 44 -1. Forced on DC, each
    breaks Rev A but the 44 one, and 44 counts only as weight-4 loop
    occurrences, so no source gives it -1.
  - SHC 5.1 releases R04 to R13 compile it identically, so the compiler is not
    the cause.
  - Also tried, negative: chained `activeStopCount = totalSegments = 0` (both
    orders), initialisers in the declarations, `while (extraStopCount)`,
    `extraStopCount = extraStopCount - 1`, merged pick `if`s, batch 6's loop
    forms.
- **runPhaseTask: revisit the dead laneB store** (Taken 55). NAOMI wants
  laneB's address constant before laneA's; they tie (priority 2, profit -5)
  in SHC's unstable quicksort.
  - The R10.1-patched forcing oracle: exactly one force, `laneB +1 priori`,
    gives a full match, so NAOMI's source has one more counted reference to
    `&var_laneB` than ours. Where is unknown.
  - About 1,200 measured moves are catalogued in
    `~/code/tweaking/naomi_wip/fleet2` (`README.md`, `ROUND1.md`). No real-code
    move flips the lanes; every parameter form of `task` scores the baseline;
    wins don't stack.
  - A second winning form exists, four dead blocks
    (`WIN_deadconst7_vib_task.patch`).
  - SHC 5.1 R04 to R13 give identical output, so the compiler is not the
    cause.
- **`title` triaged: rewrite.** NAOMI's `title` is the arcade front end: 99
  functions, about 6430 instructions (DC: 2, about 650), with the export
  warning text, "FreePlay", name entry (`name_entry.bin`/`.pvr`), the course
  map (`all_map_*`), `course.bin`/`.pvr`, and the title, menu and practice
  assets in C.
  - `titleTask` (555 instructions): 36 align, all in `FUN_8c028e04` (281);
    replaced.
  - `TitleStart` (97): spread over five functions, at most 27 in
    `TitleShowStopMap_8c02ad5c` (57, the one `results` calls with 1); replaced.
  So it goes to `naomi/src/` (scaffolded as `028ce4_title.c`). Its 26-byte raw block
  (8C0297DA, an unreferenced function) is decoded.
- **Library-side SDK-name sweep, batch 5: left after Taken 108** (Taken 95).
  - Some names end early: a label can stop where the member's own
    relocations land, which may be a static or a field of the export
    (`_kmiTextureRenderParam` 4 of the section's 0x18, `_kmiSystemConfig`
    0x64 of 0x68, `_kdgSystemInfo` 8 of 0x38, `_pdgThOff` 1 of 0x31,
    `_sygMallocFreep` 4 of 0x10). No object carries sizes, and nothing
    found gives these one, so they stay.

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
- Batch 9: attract built from C (`NAOMI_CHANGE_ATTRACT_GUIDE`, `NAOMI_CHANGE_ATTRACT_DEMOS`, `NAOMI_CHANGE_DEMO_QUEUES`).
- Batch 10: globals built from C (`NAOMI_CHANGE_ARCADE_LOADING_SCREEN`; DC `globals` now builds from C too, Taken 36).
- Batch 10: route blocked (one object with `unused_load`, see Open); the bootstrap's game/route/023be8 names fixed (Taken 40).
- Batch 10: game blocked by one instruction in `GameInit` (see Open; WIP in scratchpad).
- Batch 11: route built from C, one object with `unused_load` (`NAOMI_CHANGE_ARCADE_COURSES`, `NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE`, `NAOMI_CHANGE_COMMON_DIR`, `NAOMI_CHANGE_ARCADE_MAC_FILES`, `NAOMI_CHANGE_SEGMENT_REFUND_SETTING`, reused six; Taken 43-47); `requestCourseAssets` untested (struct return).
- Batch 12: stop built from C (`NAOMI_CHANGE_ALL_STOP_CANDIDATES_WAIT`, `NAOMI_CHANGE_NO_EVENT_STOPS`, `NAOMI_CHANGE_STOP_SETUP_SCHEDULE`, `NAOMI_CHANGE_STOP_ARRIVAL_RADIUS_5`, `NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F`, reused `NAOMI_CHANGE_RELINE_BUS`; Taken 48-49, `StopSetup`'s shim).
- Batch 13: game built from C (`NAOMI_CHANGE_ARCADE_SYSTEM` split into `NAOMI_CHANGE_ARCADE_IO`, `NAOMI_CHANGE_COIN_CREDITS`, `NAOMI_CHANGE_BOOT_RANDOM_SEED`, `NAOMI_CHANGE_COURSE_VARIANTS`, `NAOMI_CHANGE_TITLE_ROM_TEXTURE` and reused `NAOMI_CHANGE_MOTOR_STATUS`; added `NAOMI_CHANGE_NO_PAUSE`, `NAOMI_CHANGE_COURSE_START_MANUAL_DRIVE`, `NAOMI_CHANGE_GRAPHICS_MEMORY`, `NAOMI_CHANGE_INIT_PRINT`, `NAOMI_CHANGE_BOOT_ASSETS`; Taken 50-54).
- Batch 14: grading built from C, one object with `drive_msg` (`NAOMI_CHANGE_ARCADE_PENALTIES`, `NAOMI_CHANGE_LATE_DRAIN`, `NAOMI_CHANGE_FIRST_SEGMENT_FREE`, `NAOMI_CHANGE_LOST_POINTS_TALLY`, `NAOMI_CHANGE_BUMP_COOLDOWN`, `NAOMI_CHANGE_NO_BLOCKING_PENALTIES`, `NAOMI_CHANGE_ANNOUNCE_RULE_ALWAYS`, `NAOMI_CHANGE_RUN_PASSED_SPRITE`, `NAOMI_CHANGE_DRIVE_MSG_QUAD_ATTR`, reused six; Taken 55-63, `runPhaseTask`'s shim).
- naomi/src: `check_naming`/`check_private_decls` cover it (Taken 64).
- naomi/src: `quad_sprite` (0275ac) built from C (Taken 65).
- naomi/src: `cart` (0474b0) in C, not built from it (two functions unmatched, see Open; Taken 66).
- naomi/src: `coin` (049b60) in C, not built from it (`CoinUpdate` unmatched, see Open; Taken 67).
- naomi/src: `jvs` (049d8c) in C, not built from it (four functions unmatched, see Open; Taken 68).
- naomi/src: `cabinet` (023be8) in C, not built from it (see Open; Taken 69).
- naomi/src: `title` (028ce4) started in C, file order up to 8C029D40 (Taken 70; misses under Open).
- naomi/src: `title` up to 8C02A490: the name entry's modes and the course layouts (Taken 71; two misses under Open).
- naomi/src: `title` up to 8C02A7A4: the course intro's first part (Taken 72; three misses under Open).
- naomi/src: `title` up to 8C02ADCE: the stop map, `TitleShowStopMap` (Taken 73; one miss under Open).
- naomi/src: `title` up to 8C02B0E8: the course select's first part (Taken 74; no new misses).
- naomi/src: `title` up to 8C02B404: the course select's cursor (Taken 75; one miss under Open).
- naomi/src: `title` up to 8C02B6A4: the course select's modes (Taken 76; no new misses).
- naomi/src: `title` up to 8C02BCF4: the course select's task and init, `TitleShowCourseSelect`, the coin prompts and credits (Taken 77; two misses under Open).
- naomi/src: `title`'s last functions: the title state machine and `TitleStart` (Taken 78; one miss under Open).
- naomi/src: `coin` and `jvs` built from C, from the SDK reconstruction's shapes (Taken 79).
- naomi/asm: `04b1ac` split into `04b1ac`, `04b1e4` (nlajfunc, with the reply-handler table) and `04b554` (nlajmold) (Taken 81).
- naomi: the SDK library units marked `@library` and renamed to the SDK's `nla*` names (Taken 82).
- naomi/src: `0475c4` (libam `nlam`, one object) started in C up to 8C047F20: the CRC, system and user backup, EEPROM records and user EEPROM (Taken 83; six misses under Open).
- naomi/src: `0475c4` up to 8C048C32: the boot ROM services, the cartridge ROM, the MIE firmware upload, the Maple EEPROM and `nlaVersionInfo` (Taken 84; six misses under Open).
- naomi/src: `0475c4`'s code all in C: the system flags and credit settings, the old JAMMA link, the system init, the backups' and credits' API; 24 SDK names, two B aliases folded (Taken 85; four misses under Open, the unit still built from asm).
- naomi/src: `0475c4` misses pass: `FUN_8c0489e2` matches (plain global in the wait loop, `NM_STATIC`), `nlaLoadBootService` 16 -> 8, `nlaCheckCreditEnough` 55 -> 18; fifteen misses left, the unit still built from asm (Taken 86).
- naomi/src: `cabinet` misses pass: seven more match (`ClearMacFiles`, `VibStart`, `VibStep`, `motorSetupStep`, `RecordPlay`, `compareStage`, `compareScore`), `RankInsert` 182 -> 151, `readReplies` 83 -> 55, `GetAxis` 21 -> 9; eight misses left, the unit still built from asm (Taken 87).
- naomi/src: `title` misses pass: seven more match (`drawCursor`, `rankingShown`, `wheelSettle`, `freeGroup`, `requestMap`, `setStateByCredit`, `wheelIdle`), `stopMapLoading` 7 -> 2, `TitleDrawCredits` 103 -> 77; eight misses left, the unit still built from asm (Taken 88).
- Flags named for `game` renamed for `cabinet` (Taken 89).
- naomi/asm: `078cb8` and `073374` marked `@library`; 12 functions named from R10.1's `njLoadTexturePvmFile_` and `pdmain_` (Taken 90).
- naomi/asm: library-side SDK-name sweep, batch 1: 130 labels in nine units named from byte-identical SDK members (`njSystem_`, `syMalloc_`, `syCache_`, `sj_mem`/`sj_rbf`/`sj_uni`, `mw_rna`, `adx_stms`, `gdfs_`, ...), eight more units `@library` (Taken 91).
- naomi/asm: library-side SDK-name sweep, batch 2: 128 labels in seven units named from byte-identical SDK members (`pdvib_`, `kdapi_`, `njCnkShapeS_`, NAOMI kamui's `internal_`/`kmcalbac_`/`kmdevice_`/`kmglobal_`/`kmsurfac_`/`kmtex_`/`kmvtxbuf_`, `kmutil_`), seven units `@library`; four names left under Open (Taken 92).
- naomi/asm: library-side SDK-name sweep, batch 3: 78 labels in four units named from byte-identical SDK members (NAOMI kamui's `fballoc_`/`hwinit_`/`inifile_`/`interupt_`/`kmasm_`/`kmframe_`/`kmimem_`/`tactrl_`/`video_`, `mpapi_`, `mpsmp_`), four units `@library`; three items left under Open (Taken 93).
- naomi/asm: library-side SDK-name sweep, batch 4 (data-only units): 40 labels in eleven CSG/DSG units named from SDK members' data (`pdmain_`, `syMalloc_`, `gdfs_`, `pdvib_`, `kdapi_`, `syMmu_`, `njSystem_`, `adx_stms`, `sj_mem`/`sj_rbf`/`sj_uni`, `njGlobal_`, NAOMI kamui's `internal_`/`kmsurfac_`/`fballoc_`/`tactrl_`), eleven units `@library`; two items left under Open (Taken 94).
- naomi/asm: library-side SDK-name sweep, batch 5 (bss-only units): 61 labels in seven BSG/BSG32 units named from the SDK members that own them (`pdmain_`, `syMalloc_`, `adx_stms`, `sj_mem`/`sj_rbf`/`sj_uni`, `pdvib_`, `kdapi_`, `njGlobal_`, NAOMI kamui's `internal_`/`kmsurfac_`/`kmvtxbuf_`), seven units `@library`; label merges left under Open (Taken 95).
- naomi/src: `0475c4` third misses pass: `FUN_8c048b1c` and `nlaVersionInfo` match (`i * 16` for the block byte, a counted copy loop), `nlaCheckCreditEnough` 18 -> 16; thirteen misses left, the unit still built from asm (Taken 96).
- naomi/src: `cabinet` third misses pass: `CabinetGetAxis` matches (a `max` local, `if ((range = max - min) <= 0)`), `readReplies` 55 -> 53 (the reply read as nlajamma.c reads one); seven misses left, the unit still built from asm (Taken 97).
- naomi/src: `title` third misses pass: `TitleDrawCredits` 77 -> 21 (the free-play test wraps the body; `credits` declared first), `stopMapTask` 121 -> 116; eight misses left, the unit still built from asm (Taken 98).
- naomi/src: `cart` third misses pass: no source change; Request matches when built with SHC 5.0 (`dc_sdk/100j`), Read 71 -> 55 with it; the compiler choice and the `addr` loop counter (Read 58 / 38) are under Open.
- docs: the older-SHC axis for `0475c4`, `cabinet` and `title`: every older compiler only adds misses, so `cart` alone wants SHC 5.0 (under Open, `cart`).
- docs: `0ab094` triaged: Ninja's `njLoadTextureLN_` in a revision we lack (library, not ported); `0fa268` (`sg_sd` stream) and `076b5c` (NAOMI system init) library too.
- src: `asset_queues`' initialized data (`init_dataEmpty`, the four `init_btnRemap*` tables) moved into `input`, layout unchanged in all three builds; NAOMI's `input`+`cabinet` half still to do (Taken 99).
- naomi: `input` and `cabinet` one object (`naomi/023468_input`, built from asm until `cabinet`'s misses are fixed): C, D and B match the ROM's order, the two `*_IN_CABINET` flags gone, `input`'s four B variables public, nine NAOMI test copies deleted (Taken 100).
- naomi/src: `cabinet`'s header renamed to the merged unit's, `023468_input.h` (Taken 100's follow-up).
- naomi/src: `CreditInfo`'s counts `Uint32` as nlam.h has them: `TitleDrawCredits` matches (21 -> 0), `(int)` casts on `rankingTask`'s and `attract`'s signed compares; seven `title` misses left, the unit still built from asm (Taken 101).
- naomi/asm: library-side SDK names, second tier: 39 labels named from table or relocation evidence (`gdfs_`'s 13 table slots, `gdFsOpenRange`, `pdmain_`'s two statics, `mpdrv_init`, seven `sdPstmGet*`, the ADXT and `mw_rna` data), `10a94c` and `112cc0` `@library` (Taken 102).
- naomi/asm: library layout fixes, no byte moved: 8C0B8E60 and 8C0F3F80-8C0F6004 are NAOMI kamui's `kmsrvice_`/`kmasm_` (two R10.1 `kamui2` members out of the layout, their bytes in `0b7238`/`0f0320`), `kmiInitTimer` at 8C0B7240, 163 labels folded into `_kmiDeviceExtension`, `__nj_screen_`, `__nj_texerr_`, `__nj_SystemConfigStruct_`, `_kmiIntStatisticData` (Taken 103).
- build.py: a unit can name the SDK whose SHC compiles its C (`UNIT_SDKS`); `cart` uses 1.00J's SHC 5.0 (`DC_SDK_100J`): Request matches, Read 71 -> 55; still built from asm in the matching build (Taken 104).
- src: `cabinet`'s code in `input`'s source behind `NAOMI_CHANGE_CABINET_IO`, the NAOMI `.c` wrapper gone; NAOMI's `023468_input` compiles the DC source (`build.py`); the C object unchanged, the seven misses as they were (Taken 105).
- src, naomi: `input` -> `io` (`012324_io`, NAOMI `023468_io`), 39 functions `Input*`/`Cabinet*` -> `Io*` (Taken 106).
- scripts: `dcdiff.py` compares every data section, code told by the object's section attribute (`BSG`, `DSG`, `CSG`, ... were skipped), an empty data section is an error; `dcdiff_test.py` (Taken 107).
- naomi/asm: library labels spanning several SDK variables split at the members' exports (`kdapi_`, `njGlobal_`, `njModelGlobal_`, `sd_buffer_`, `sd_global_variable_`/`syCache_`): 16 labels, 69 new, six placeholders renamed; no byte moved (Taken 108).
- naomi: `io`'s seven cabinet misses, fourth pass: about 90 variants measured, nothing moved (the closest, `readReplies` 53 -> 51, takes two spellings of one read; not kept); recorded under Open.
- naomi/src: `title`'s `stopMapLoading` returns no value for a missing buffer, as the ROM does (2 -> 0); six misses left (Taken 109).
- naomi/src: `title`'s name entry tests its held pedals with `== 0`: `nameEntryInput` 20 -> 0, `nameEntryConfirm` 26 -> 0; four misses left (Taken 110).
- src: `MenuState`'s NAOMI word at 0x78 `Uint32`: `TitleStart`'s queue-count zeros as NAOMI passes them (20 -> 11); orig, Rev A and NAOMI match (Taken 111).
- naomi/src: `title`'s `stopMapTask` rolls through `fraction`/`roll` locals and `playMode` is `Uint32`: 116 -> 36 (Taken 112).
- naomi: `title`'s misses, fourth pass recorded under Open: `drawRows`' fix is a profit-only change (oracle), `TitleDrawPrompt` needs dead references (owner), `TitleStart` and `stopMapTask` left with one tie each.
- naomi: `0475c4`'s misses, fourth pass recorded under Open: no change kept (504 lines); the libam revision's bytes equal the ROM's, title's unsigned-zero rule does not reach `nlaCheckCreditEnough`, the `nlaJAMMAAcknowledge2` pair's slot reads as a spill (owner).
- src, naomi: `io`'s system-switch byte is a scalar (the rest of its span a placeholder): `IoUpdateCredits` and `IoReadSwitches` 12 -> 0; five misses left (Taken 113).
- src: `io`'s `warningShown` is `Uint32` and `defaultSettings` sets its range pointers first: 37 -> 0; four misses left (Taken 114).
- naomi/src, src: `title`'s `var_gameStarted` is `Uint32` and `IoApplyVolume`'s `scene` an `int`: `TitleStart` 11 -> 0, `attract` still matches; three `title` misses left (Taken 115).
- naomi: declaration pass on `0475c4`, `title` and `io`'s misses recorded under Open: no global is one object with its neighbours; `var_8c252678` as `Uint8 *` gives the ROM's reload and size grouping but not a match.
- naomi: `io`'s misses, fifth pass recorded under Open: title's levers reach `defaultSettings` (unsigned zero) and the switch byte (a scalar), not `IoApplyVolume`, `readReplies`, `IoSendOutputs` or `IoRankInsert` (about 50 variants).
- naomi/src: `0475c4`'s `var_8c252678` is `Uint8 *` (the CRC length a pointer difference), the CRC functions read the records in the ROM's order: 504 -> 449 (`FUN_8c04778c` 49 -> 6), none reaches 0 (Taken 116; the pass under Open).
- naomi: `title`'s `TitleDrawPrompt`, fifth pass recorded under Open: a dead `if (0)` with two prints before the switch gives 44 -> 22, not a match (about 580 variants); the ROM's entry loads want something no placement gives.
- naomi/src: `IoApplyVolume` 6 -> 0, an empty dead `if (0)` at the head of each arm (Taken 117; found by the combination search in `naomi_wip/io_combo`).
- naomi/src: `IoRankInsert` 151 -> 95, `time` one local (`time -= var_playStart`), so it ranks into r9 as NAOMI's (Taken 118).
- naomi: `readReplies` and `IoSendOutputs`, sixth pass (combination search) recorded under Open: nothing below 51 and 136.
- naomi/src: `0475c4`'s `FUN_8c0478ec` 22 -> 4, dead code between the second copy's two reads of `var_8c2526b4` (Taken 119; combination search in `naomi_wip/lib_combo`); 449 -> 431, the unit still built from asm.
- naomi: `0475c4`'s CRC functions, combination search recorded under Open: `FUN_8c04778c` gets the ROM's forwarded `b` (8, not kept), `FUN_8c04761a` the oracle's dist 2; none reaches 0.
- naomi/src: `0475c4`'s `FUN_8c048a20` 20 -> 12, the frame in a `top` local reread for the second header (Taken 120; combination search in `naomi_wip/lib_combo`); 431 -> 423, the unit still built from asm.
- naomi/src: `0475c4`'s `nlaJAMMAAcknowledge2` pair 25 -> 7 and 17 -> 7, the send loops test an unassigned `ret` (SHC reads it as r15: the ROM's test, no retry) (Taken 121); 423 -> 395, the unit still built from asm.
- naomi: `0475c4`'s small misses, second combination search recorded under Open: `nlaCheckCreditEnough`'s arms as the ROM's (one register swap left, 16), `nlaLoadBootService` 4 only with a read the ROM lacks; neither kept.
- naomi/src: `title`'s `TitleDrawPrompt` declares `blink` first: 44 -> 40, `blink = 0` at entry as in the ROM (Taken 122).
- naomi: `title`'s three misses, combination search recorded under Open (`naomi_wip/title_combo`): only Taken 122 kept; `drawRows` 18, `stopMapTask` 36, `TitleDrawPrompt` 40.
- naomi/src: Taken 121 reverted (not a match; Decided 2026-12-02): the `nlaJAMMAAcknowledge2` pair back at 25 and 17 with the `&top` test; 395 -> 423, the finding under Open.
- src, naomi/asm: `io`'s placeholder after the system-switch byte is `Uint32 var_8c173d60[128]`, the pad byte left to SHC's alignment; same B (Taken 123).
- naomi/src: `title`'s `TitleDrawPrompt` keeps the two dead `njPrintD` before its switch: 40 -> 20, not a match (Taken 124).
- docs: the 2026-12-02 evening decisions recorded (Decided 2026-12-02); Taken 117, 119 and 124 listed to revisit after the 100% match (Open).
- naomi: `0475c4` under every SDK compiler on disk after Taken 116 (R9's new to the sweep): no function closer, the CRC family as under R10.1; recorded under Open.
- naomi: the oracle's scratch-pick tools ported to R10.1's shcgen (`naomi_wip/r10_picks`): `--picks`/`scratch:` work on NAOMI units, `pickstate.py` explains each pick; recorded under Open.
- naomi/src: `0475c4`'s `backupSize` spells the data address as the end of the header, the CRC functions read `b` before the size: four match, `FUN_8c047716` 24 -> 6, 423 -> 351 (Taken 125).
- naomi/src: `0475c4`'s `var_8c2535e0` a one-member struct (a guess, for review): `nlaUpdateTotalTime` 6 -> 0, 351 -> 345 (Taken 126).
- naomi/src: the `nlaJAMMAAcknowledge2` pair matches with the unassigned `ret` back and dead code in the copy loop (guesses, for review): 25, 17 -> 0, 345 -> 303 (Taken 127).
- docs: guesses that match are committed and listed for review (Decided 2026-12-03).
- naomi/src: `title`'s `stopMapTask` reads the course variants directly and keeps the rank in a local: 36 -> 0, title 74 -> 38 (Taken 128); `drawRows`' agent pass recorded under Open.
- naomi/src: `0475c4`'s `FUN_8c048a20` sets the first copy's `src` in two statements: 12 -> 0, 303 -> 291 (Taken 129).
- naomi/src: `0475c4`'s `nlaCheckCreditEnough` matches with an unsequenced `coin` store (a guess, for review): 16 -> 0, 291 -> 275 (Taken 130).
- naomi: `0475c4`'s `nlaLoadBootService` and `FUN_8c047716`, agent pass recorded under Open (creation-order and slot-frequency ties).
- src: `io`'s `IoSendOutputs` casts its `len + k` subscripts, so SHC does not fold them into displacements: 136 -> 0, DC unchanged (Taken 131).
- src: `io`'s `readReplies` reads each reply in three statements with an `offset` local, the counts through `board`: 53 -> 0 (Taken 132).
- src: `io`'s `IoRankInsert` shift loop in NAOMI's shape with a cast `j + 1`: 95 -> 91, not a match (Taken 133).
- src: `io`'s `IoRankInsert` without its `entry` local, the rank loop from 0 with cast indices: 91 -> 0; every `io` function matches (Taken 134).
- naomi: `io` builds from C in the NAOMI matching build, its archive in `naomi/asm/matched/` (Taken 135).
- naomi/src: `0475c4`'s `FUN_8c048492` matches (257 -> 0; `var_8c253350` a one-element array, for review); the unit 275 -> 18 (Taken 136).
- naomi/src: `0475c4`'s `nlaLoadBootService` matches with an empty dead `if (0)` before its compare (a guess, for review): 8 -> 0, the unit 18 -> 10 (Taken 137).
- naomi: `0475c4`'s `FUN_8c047716`, third look recorded under Open (slot frequency).
- naomi/src: `title`'s `drawRows` passes `y + 120.0f` inline: 18 -> 0, `TitleDrawPrompt` the unit's last miss (Taken 138).
- naomi/src: `title`'s `TitleDrawPrompt` matches with an unused `credit` local and a one-element `anim` (guesses, for review; Taken 124's prints gone): every `title` function matches (Taken 139).
- naomi/src: `0475c4`'s `FUN_8c047716` matches with an inline identity helper on `b` (a guess, for review): 6 -> 0, the unit 10 -> 4, `FUN_8c0478ec` its last miss (Taken 140).
- naomi: `0475c4`'s `FUN_8c0478ec`, agent pass recorded under Open (a cache and a profit requirement contradict).
- naomi: `title` builds from C in the NAOMI matching build, its archive in `naomi/asm/matched/`; its data in C, the MenuState types in `menu_state.h` (Taken 141).
- naomi/src: `0475c4`'s `FUN_8c0478ec` matches through a `size` pointer read two ways (guesses, for review; Taken 119's dead store gone): every `0475c4` function matches (Taken 142).
- naomi: `0475c4` builds from C in the NAOMI matching build, its archive in `naomi/asm/matched/`; its uncalled SDK functions kept public for the lint (Taken 143).
- naomi: `cart`'s `nlaPFSBDecodeRead` matches (a `data` local narrowed in its first store, the limit copied in the `for` init) and `cart` builds from C (Taken 144).
- naomi: `04b1e4` (libjamma's `nlajfunc.c`, the JVS reply handlers) builds from C, from Sega's source; its archive in `naomi/asm/matched/` (Taken 145).
- naomi: `0c3510_syMmu` (Shinobi's `syMmu_`, with its CSG from `10dba4`) builds from C, from Sega's leaked source, in PSG/CSG through `#pragma section SG`; its archive in `naomi/asm/matched/` (Taken 146).
- naomi: `0a160c_sh4tmr` (Shinobi's `SH4TMR_`, carved whole out of `0a160c`, `10c824` and `338060`) builds from C, from Sega's leaked source; its archive in `naomi/asm/matched/` (Taken 147).
- naomi: `0a088c_syChain` (Shinobi's `syChain_`, carved out of the middle of `09ff98`, which leaves `syIntCtrl_` and `sySq_` in `0a0d50`) builds from C, from Sega's leaked source; its archive in `naomi/asm/matched/` (Taken 148).
- naomi: `0a0f48_sySq` (Shinobi's `sySq_`, carved off the end of `0a0d50`) builds from C, from Sega's leaked source; its archive in `naomi/asm/matched/` (Taken 149).
- naomi: `0c45e4_mpapi` (Shinobi's `MPAPI_`, carved off the end of `0c3f50`, `10dc28` and `34f164` and the head of `1195c0`, whose rest became `1195c4`) builds from C, from Sega's leaked source; its archive in `naomi/asm/matched/` (Taken 150).
- naomi: `076b5c_gdfsif` (Shinobi's `GDFSIF_`, carved off the head of `076b5c` with its DSG from `1131c4`; the rest became `076d4c`) builds from C, from Sega's leaked source; its archive in `naomi/asm/matched/` (Taken 151).
- naomi: `0a76b0_kdapi` (Shinobi's `Kdapi_`, carved off the end of `0a75f4`, `10d0ac` and `113550` and out of `341b34`, whose tail became `3424fc`) builds from C, from Sega's leaked source; its archive in `naomi/asm/matched/` (Taken 152).
- naomi: `073a38_syMalloc` (Shinobi's `syMalloc_`, carved off the end of `073374`, `10beec` and `3296d8`) builds from C, from Sega's leaked source, the ROM's object the leak's byte for byte; its archive in `naomi/asm/matched/` (Taken 153).
- naomi: `0a0d50_syIntCtrl` (Shinobi's `syIntCtrl_`, what Taken 148-149 left of `0a0d50`) builds from C, from Sega's leaked source, the ROM's object the leak's byte for byte; its archive in `naomi/asm/matched/` (Taken 154).
- naomi: `076d4c_syhw` (Shinobi's `Syhw_`, carved off the head of `076d4c`, whose rest became `076e8c`, and out of `10c080`, whose CSG tail became `10c45c`) builds from C, from Sega's leaked source with NAOMI's three added calls; its archive in `naomi/asm/matched/` (Taken 155).
- naomi: `076e8c_syBt` (NAOMI's "syBtKn" rewrite of Shinobi's `SG_SYBT_`, carved off the head of `076e8c` and `10c45c`) builds from C, written from the ROM; its archive in `naomi/asm/matched/` (Taken 156).
- naomi: `076ea4_syCbl` (NAOMI's "syCblkn" rewrite of Shinobi's `sg_syCbl`, with `sg_syBrd.c`'s `syCblCheck`; carved out of `076e8c`, whose DSG rest became `1131dc`, and `10c45c`) builds from C, written from the ROM; its archive in `naomi/asm/matched/` (Taken 157).
- naomi: `0a6344_pdvib` (Shinobi's `PDVIB_`, carved off the head of `0a6344`, `10cdd4` and `341b34`) builds from C, from Sega's leaked source (Ver 2.01) less 2.01's frequency floor, as NAOMI's Ver 1.02; its archive in `naomi/asm/matched/` (Taken 158).
- naomi: `073374_pdmain` (Shinobi's `PDMAIN_`, `073374`, `10beec` and `3296d8` merged whole) builds from C, from Sega's leaked source as is, the ROM's object the leak's byte for byte (a later build of Ver 1.50); its archive in `naomi/asm/matched/` (Taken 159).
- naomi: `0756d8_gdfs` (Shinobi's `GDFS_`, `0756d8`, `10c080`, `1131c4` and `02113c` merged whole with `32a2c0`'s head, whose rest became `32a2e0`) builds from C, from Sega's leaked Ver 1.09 as NAOMI's "rmFs" 1.07 (no CD-DA or TOC, a drive-less `gdFsReqDrvStatG`); `10c080`'s GUID tail went to `076b5c_gdfsif`; its archive in `naomi/asm/matched/` (Taken 160).
- naomi: `09ff98_syCache` (Shinobi's `syCache_`, with its CSG off the end of `10c824` and BSG off the end of `338060`) stays asm, Sega's hand-written `syCache_.src` (Ver 1.52) byte for byte, labelled with its names (Taken 161).
- naomi: `0c2f6c_sd_sys_set_err_callback`, `0f9f74_sd_drv_midi_set_speed` (with `37bffc`), `0fa0b8_sd_drv_pstm_set_pitch` (with `37c024`) and `09f230_sd_memblk_get_stat` (sg_sd 2.02.01's members) build from C, written from the ROM, with `sg_sd_private.h` for the sound library's private types; their archives in `naomi/asm/matched/` (Taken 162).
- naomi: `0f9d20_sd_memblk_end_transfer_handller` (sg_sd 2.02.01's member) builds from C, written from the ROM; its archive in `naomi/asm/matched/` (Taken 163).
- naomi: `072c18` and `329688` were R10.1's `sd_midi_set_pitch_`/`sd_midi_set_vol_`, now linked from `sg_sd.lib` in their place (Taken 164).
- naomi: eleven R10.1 members linked in place of gap-unit pieces (`asinf`, `njSetFogColor_`, `njSetFogTable_`, `mpsmp_`, `adx_fcch`, `sd_pstm_set_use_slot_num_`, `njGlobal_`, `sd_global_variable_`, `sd_buffer_`, `sy_g2_variable_`, `njModelGlobal_`); Kamui, `kmutil`, `njSystem_` and `sd_version_` refused (Taken 165).
- naomi: `09f7d4_sd_snd_mem_get_bank_stat` (sg_sd 2.02.01's member) builds from C, written from the ROM; `09f434`, `09f600` renamed after their members, still asm (non-matching C kept aside); `1133e0.h` retired for `sg_sd_private.h` (Taken 166).
- naomi: `10a94c` carved into the seven `sdPstmGet*` members (sg_sd 2.02.01), each built from C, written from the ROM; archives in `naomi/asm/matched/` (Taken 167).
- naomi: `1099f0`, `37dfcc`, `10a290` and `0fa268` carved into their sg_sd members; ten `sdPstm*` members (`GetFlg`, `GetCurAdr`, `GetStat`, `SetBasePrm`, `SetDrctLev`, `SetFxCh`, `SetFxLev`, `SetPan`, `SetPitch`, `SetVol`) built from C, written from the ROM; `0fa388_sd_pstm_on_mem_server` still asm (Taken 168).
- naomi: `0a75f4_knG1Smph` (NAOMI's "knG1Smph" lock, in no leak; carved out of `0a75f4`, `10d0ac` and `341b34`'s tail) builds from C, written from the ROM; `0a75f4.h` retired; its archive in `naomi/asm/matched/` (Taken 169).
- naomi: `0a678c_gdRmc` (NAOMI's "gdRmc", the GD controller interface over the ROM board, in no leak; `0a6344`'s rest, `10cdd4`, `113550`, `341b34` merged) builds from C, written from the ROM; `0a6344.h` retired; its archive in `naomi/asm/matched/` (Taken 170).
- naomi: `0fb420` (NAOMI's GD default handler, in no SDK) builds from C, written from the ROM; its archive in `naomi/asm/matched/` (Taken 171).
- naomi: `syChain_`, `syIntCtrl_`, `sySq_`, `sh4tmr_`, `syMmu_` (R10.1 `shinobi.lib`) and `sd_pstm_get_stat_` (1.55J `sg_sd.lib`) linked in place of their ported C (Taken 172).
- naomi: 23 more stock members linked from 1.55J (`njCnkShapeS_`, `njCnkEasyPolygon_`, `pdmain_`, `sd_drv_midi_set_speed_`) and the NAOMI SDK (`syCache_`, `syMalloc_`, `pdvib_`, 16 of `libkamui`'s Kamui members) in place of gap units and ported C; Kamui's `internal_` (other build string) carved into `0b7240_internal` (Taken 173).
- naomi: Kamui's `kmutil` (`0bee00`, `10d5d0`, `119508`) carved into `0bee00_kmutil` and Ninja's `njTexLow_` (`0c525c`, `1195c4`) into `0c525c_njTexLow`, both named from R10.1's members and the Kamui2 leak; both stay asm, C drafts in `naomi_wip` (two register misses and Kamui's own flags and headers; one hand-edited instruction) (Taken 174, 175).
- naomi: `04c9ec` and `04cd50` were 1.55J's `Sh4nlfzn.lib` `_i_atans`, `_i_fmds`, `_in_coss`, now linked in their place (Taken 176).
- naomi: `0c1fbc` and `1195a8` carved into `0c1fbc_sd_memblk_dma_transfer` (sg_sd 2.02.01's member), built from C, written from the ROM; `0c1fbc.h` retired (Taken 177).
- naomi: `04b1ac` (NAOMI's own, `syBtExit`'s routine copier) builds from C, its routine kept as data (Taken 178).
