# NAOMI build

Draft unit map of the NAOMI arcade build against the Rev A (V2.000) objects.
Analysis only; nothing here is built. Positions are from exact masked-code
matching (dcmatch) and the delinker; "cut" confidence is stated per row.

## Facts

| | |
|---|---|
| Binary | `epr-23468a.ic22`, ROM bytes 0x0-0xF9B00 (the test-mode program after it is ignored) |
| Load | 8C020000 (entry 8C021000); 8C020000-8C021000 is the cart header |
| SDK | Katana R10.1 (R10 is the runner-up; the DC game used Sega Library 1.55J) |
| User code | **8C02117C-8C04AB7C** (0x29A00), one range |
| Origin | Rev A (35/71 P sections whole vs 33/71 for the original; see Rev A flags) |

## Method

```sh
dcmatch build-db build/output_matching_reva/src build/output_matching_reva/asm --sdk "TBG RevA" -o reva.json
dcmatch scan naomi.bin --base 0x8c020000 --db reva.json        # whole objects
dcmatch scan naomi.bin --base 0x8c020000 --db db.json --sdk "Katana R10.1"
python3 delink.py naomi.bin --base 8c020000 --range 8C02117C-8C04AB7C
```

Per-function matching: each Rev A P section is cut at its exports (the
`(head)` chunk is everything before the first one), its relocation fields are
masked, and the longest unmasked run is searched in NAOMI and verified over the
whole chunk. "Exact" means all unmasked bytes agree. A chunk that is not exact
can still be the same code: PC-relative displacements shift with pool layout
(`FileSelectIsSaveValid` differs from Rev A in two such words). A "near" status
means a chunk was located with the bulk of its bytes agreeing, or the unit was
placed by its neighbours; it is not a match.

## Rev A vs original

| | Rev A | Original |
|---|---|---|
| P sections matched whole (of 71) | 35 | 33 |
| Chunks exact (of 318) | 180 | 177 |
| Exact chunk bytes (of ~130 KB) | 65,926 | 61,730 |

The only units that match whole against Rev A and not against the original are
`01b19c_system_menu` and `02786c_bus_draw`: NAOMI derives from Rev A or later,
not from V1.003. Whole-object matching verifies code only.

## Layout

NAOMI order, with the DC (Rev A) address of each unit. `moved`: the block
`system_menu`, `vm_game`, `profile_file`, `album` sits between `replay_menu`
and `prompt` (DC: after `option`); every other unit keeps the DC order.
Statuses: whole = P section identical modulo relocations, partial = some
functions exact, near = see Method, none = nothing recognised (position and
extent inferred from neighbours, sizes and delinker cuts).

| NAOMI | Unit | DC (Rev A) | Status | Notes |
|---|---|---|---|---|
| 8C021000-8C02117C | strt1 (SDK startup) | - | sdk | R10.1 strt1 DSGLH at 8c0210dc; "Lib Handle Start/End" strings; not user code |
| 8C02117C-8C0211B8 | 010080_main | 8C010080 | whole | 1/1 chunks exact |
| 8C0211B8-8C021F0C | 0100bc_sound | 8C0100BC | partial | 6/23 functions exact; size 0xd54 (DC 0xdd4) |
| 8C021F0C-8C022064 | 010e90_vibration | 8C010E90 | whole | 4/4 chunks exact |
| 8C022064-8C02219C | 010fe8_heap | 8C010FE8 | whole | 3/3 chunks exact |
| 8C02219C-8C023468 | 011120_asset_queues | 8C011120 | partial | 2/20 exact; AsqRequestNj, AsqApplyButtonConfig near (24 and 31 bytes differ); end from the next open place |
| 8C023468-8C023BE8 | 012324_input | 8C012324 | none | position only: between asset_queues and game; no function recognised; end uncertain (open places 8c023648/8c023ab8/8c023be8) |
| 8C023BE8-8C024EEC | 0129cc_game | 8C0129CC | none | no function recognised; cut at REQUIRED 8c024eec (grew; DC 0x1114) |
| 8C024EEC-8C025BB4 | 013ae8_route | 8C013AE0 | none | no function recognised; REQUIRED both ends; 0xcc8 vs DC 0xe60 |
| 8C025BB4-8C026E68 | new | - | none | REQUIRED 8c025bb4 (15 pools); 0x12b4 bytes before unused_load/sbinit; possibly part of route |
| 8C026E68-8C026EF8 | 014934_unused_load | 8C014940 | none | position only (0x90 before sbinit); no cut place there; low confidence |
| 8C026EF8-8C026FE4 | 0149b0_sbinit | 8C0149D0 | partial | SbExitSystem near (2 bytes differ); size 0xec = DC |
| 8C026FE4-8C0270D4 | 014a9c_tasks | 8C014ABC | whole | 5/6 chunks exact (the others are not exact on their own) |
| 8C0270D4-8C02749C | 014b8c_backup | 8C014BAC | whole | 9/11 chunks exact (the others are not exact on their own) |
| 8C02749C-8C0275AC | 014f54_sprite | 8C014F74 | none | position only (between backup and text); open place 8c0275ac |
| 8C0275AC-8C0276D8 | new | - | none | between sprite and text; open place 8c0275ac; low confidence |
| 8C0276D8-8C027FF0 | 015034_text | 8C015054 | whole | 7/7 chunks exact |
| 8C027FF0-8C028CE4 | 01594c_attract | 8C01596C | none | position only (after text); REQUIRED 8c028ce4; low confidence |
| 8C028CE4-8C02C87C | 015ab8_title | 8C015AD8 | none | position only; 0x3b98 vs DC 0x650, so most of it is new or attract/title grew; open places 8c02a138 8c02b8a4 8c02c6cc |
| 8C02C87C-8C02C8B4 | 016108_resgrp_free | 8C016128 | none | position only; open place 8c02c87c, REQUIRED 8c02c8b4 (jsr rule) |
| 8C02C8B4-8C02D3D0 | 01614c_replay_menu | 8C01616C | partial | 5/7 exact; ReplayMenuFreeSessionAssets differs (473 bytes); REQUIRED start |
| 8C02D3D0-8C02DD88 | 01b19c_system_menu | 8C01B1C0 | whole (moved) | 3/3 chunks exact |
| 8C02DD88-8C02EBC0 | 01bb48_vm_game | 8C01BB78 | whole (moved) | 5/5 chunks exact |
| 8C02EBC0-8C02F4C8 | 01c980_profile_file | 8C01C9B0 | partial (moved) | 1/2 exact; REQUIRED both ends |
| 8C02F4C8-8C02FA28 | 01d290_album | 8C01D2C0 | near (moved) | head chunk differs by 16 bytes, no other function; REQUIRED both ends; moved with system_menu/vm_game/profile_file |
| 8C02FA28-8C02FAFC | 016c58_prompt | 8C016C78 | whole | 2/2 chunks exact |
| 8C02FAFC-8C031410 | 016d2c_course_menu | 8C016D4C | partial | 7/10 exact; CourseMenuApplyUnlocks near (2 bytes), CourseMenuReturn 199 bytes differ; Rev A trial dialog strings present |
| 8C031410-8C031DB0 | 018644_file_select | 8C018664 | partial | 4/11 exact; ApplySoundSettings (0x938 in DC) not recognised, so the unit shrank to 0x9a0; FileSelectIsSaveValid is Rev A form (identical but 2 pool displacements) |
| 8C031DB0-8C032768 | 0193c8_vm_select | 8C0193EC | partial | 6/8 exact; size 0x9b8 (DC 0xad0); saveFileExists not recognised; REQUIRED both ends |
| 8C032768-8C032A18 | 019e98_main_menu | 8C019EBC | whole | 2/2 chunks exact |
| 8C032A18-8C033A6C | 01a148_option | 8C01A16C | whole | 2/2 chunks exact |
| 8C033A6C-8C0345C4 | 01d7fc_results | 8C01D82C | near | head chunk differs by 89 bytes, ResultsShowPassedRun by 11; 0xb58 vs DC 0xa80 |
| 8C0345C4-8C0356FC | 01e27c_practice_menu | 8C01E2AC | partial | 2/3 exact; REQUIRED both ends |
| 8C0356FC-8C035DAC | 01f3c0_ending | 8C01F3F0 | partial | 1/2 exact; REQUIRED both ends |
| 8C035DAC-8C036580 | 01fa78_hud | 8C01FAA8 | near | head chunk differs by 524 bytes (grew); HudInstall at ~8c0364e8 is Rev A form; end estimated from the HudInstall pool (8c036550) |
| 8C036580-8C036DC0 | new | - | none | between hud and drive_cue; open place 8c036b08 inside |
| 8C036DC0-8C03712C | 020214_drive_cue | 8C02024C | none | position only; REQUIRED start, 0x36c vs DC 0x380; no function recognised |
| 8C03712C-8C037288 | 020594_vehicle_model | 8C0205CC | whole | 2/2 chunks exact |
| 8C037288-8C03736C | 0206f0_intersect | 8C020728 | whole | 1/1 chunks exact |
| 8C03736C-8C0373B4 | 0207d4_vec_xz | 8C02080C | whole | 2/2 chunks exact |
| 8C0373B4-8C0374AC | 02081c_geom | 8C020854 | whole | 2/2 chunks exact |
| 8C0374AC-8C037704 | 020914_ground_query | 8C02094C | whole | 1/1 chunks exact |
| 8C037704-8C0382B4 | 020b6c_ground_probe | 8C020BA4 | whole | 4/4 chunks exact |
| 8C0382B4-8C038734 | 02171c_tile_stream | 8C021754 | whole | 7/7 chunks exact |
| 8C038734-8C038F34 | 021b9c_tile_draw | 8C021BD4 | whole | 2/2 chunks exact |
| 8C038F34-8C039030 | 02239c_render_queue | 8C0223D4 | none | position only; open place 8c039030; 0xfc vs DC 0xc8 |
| 8C039030-8C0397B8 | 022464_render | 8C02249C | partial | 1/6 exact (8c039476); RenderDrawFrame near (6 bytes differ); open place both ends |
| 8C0397B8-8C039F4C | 022bdc_bus | 8C022C14 | none | position only; open place start, REQUIRED end; 0x794 vs DC 0x734 |
| 8C039F4C-8C03A5B0 | 023310_bus_init | 8C023348 | none | head 212 bytes differ; REQUIRED both ends; 0x664 vs DC 0x628 |
| 8C03A5B0-8C03ADA4 | 023938_bus_drive | 8C023970 | whole | 4/4 chunks exact |
| 8C03ADA4-8C03AEF8 | 02412c_bus_line | 8C024164 | whole | 1/1 chunks exact |
| 8C03AEF8-8C03B818 | 024280_bus_input | 8C0242B8 | near | BusInputUpdate at 8c03b362 is Rev A form (6 differing words, 2 are `mov #0/#1,r4`); BusInputCapMirrorTraffic differs by 153 bytes; start from the previous unit end |
| 8C03B818-8C03C0A4 | new | - | none | between bus_input and bus_camera; no cut place; may be bus_input tail |
| 8C03C0A4-8C03CDD4 | 024b4c_bus_camera | 8C024BA0 | partial | 4/6 exact; REQUIRED start; 0xd30 vs DC 0xd24 |
| 8C03CDD4-8C03D0FC | 025870_cinematic | 8C0258C4 | partial | 2/3 exact; 0x328 = DC |
| 8C03D0FC-8C03DC74 | 025b98_traffic_drive | 8C025BEC | whole | 2/2 chunks exact |
| 8C03DC74-8C03EE18 | 026710_traffic | 8C026764 | partial | 9/11 exact; REQUIRED start; 0x11a4 vs DC 0x115c |
| 8C03EE18-8C03F798 | 02786c_bus_draw | 8C0278C0 | whole | 4/4 chunks exact |
| 8C03F798-8C03F844 | 0281ac_signal_draw | 8C028240 | whole | 2/2 chunks exact |
| 8C03F844-8C03FF98 | 028258_signal | 8C0282EC | whole | 11/11 chunks exact |
| 8C03FF98-8C040E54 | 0289ac_pedestrians | 8C028A40 | whole | 5/5 chunks exact |
| 8C040E54-8C0410B8 | 029868_route_arrows | 8C0298FC | whole | 2/2 chunks exact |
| 8C0410B8-8C041FF4 | 029acc_scene_objects | 8C029B60 | partial | 1/5 exact; REQUIRED both ends; 0xf3c vs DC 0xf30 |
| 8C041FF4-8C042648 | 02a9fc_message_box | 8C02AA90 | partial | 6/9 exact; 0x654 vs DC 0x57c |
| 8C042648-8C0429C0 | 02af78_event | 8C02B00C | whole | 5/5 chunks exact |
| 8C0429C0-8C042B34 | 02b2f0_drive_msg | 8C02B384 | none | position only (REQUIRED 8c0429c0 follows event); end from DC size; no cut place before grading |
| 8C042B34-8C044174 | 02b464_grading | 8C02B4F8 | none | no function recognised; no cut place between it and drive_msg; REQUIRED end |
| 8C044174-8C044A00 | 02c884_stop | 8C02C958 | none | no function recognised; REQUIRED start; 0x88c vs DC 0x800 |
| 8C044A00-8C044B30 | 02d06c_stop_draw | 8C02D158 | whole | 3/3 chunks exact |
| 8C044B30-8C04589C | 02d19c_passenger | 8C02D288 | none | position only (between stop_draw and traffic_lookahead); head chunk shares ~1/3 of its bytes; 0xd6c vs DC 0xda0 |
| 8C04589C-8C045C3C | 02df3c_traffic_lookahead | 8C02E028 | whole | 2/2 chunks exact |
| 8C045C3C-8C045D60 | 02e2dc_bus_collision | 8C02E3C8 | whole | 2/2 chunks exact |
| 8C045D60-8C045E7C | 02e400_collision | 8C02E4EC | whole | 4/4 chunks exact |
| 8C045E7C-8C046A28 | 02e51c_attr_query | 8C02E608 | whole | 5/5 chunks exact |
| 8C046A28-8C046C7E | 02f0c8_traffic_path_scan | 8C02F1B4 | whole | 3/3 chunks exact |
| 8C046C80-8C0474B0 | 02f320_replay_codec | 8C02F40C | whole | 3/3 chunks exact |
| 8C0474B0-8C0475C4 | new | - | none | REQUIRED both ends |
| 8C0475C4-8C049B60 | new | - | none | REQUIRED both ends; 0x259c |
| 8C049B60-8C049D8C | new | - | none | REQUIRED both ends; open place 8c049cec may split it (0x18c + 0xa0) |
| 8C049D8C-8C04AB7C | new | - | none | REQUIRED start; ends at __divls |
| 8C04AB7C-8C04EC1E | SHC runtime (sh4nlfzn) | - | sdk | __divls .. _mvsto2b, matches R10.1 sh4nlfzn/sh4nlfzz |

`new` rows have no Rev A counterpart.

After the SHC runtime (inferred, not scanned): the user `C` section is about
8C04EC20-8C058010, ending where `sh4nlfzn` `C` begins, then the user `D` up to
the SDK at 8C071558.

## Gaps and candidate units

Delinker on 8C02117C-8C04AB7C (base 8C020000): 2004 places, 100 legal, 44
REQUIRED, 1 FORBIDDEN, 55 open. The user range is 61% covered by exact chunk
hits (about 40 KB unmatched). Candidate units, by confidence:

High (REQUIRED cut at both ends, plausible size):

- 8C0474B0-8C0475C4 (0x114)
- 8C0475C4-8C049B60 (0x259C)
- 8C049B60-8C049D8C (0x22C; open place 8C049CEC could split it)
- 8C049D8C-8C04AB7C (0xDF0)

These four follow `replay_codec` and have no DC counterpart: arcade-only code
linked at the end of the game objects, before the SHC runtime.

Medium:

- 8C025BB4-8C026E68 (0x12B4): REQUIRED start (15 pools), end unmarked; either a
  new unit or the rest of `route` (the `route` extent above is the REQUIRED-REQUIRED span 8C024EEC-8C025BB4).
- 8C036580-8C036DC0 (0x840): between `hud` and `drive_cue`; `hud` grew, so this may belong to it.
- 8C03B818-8C03C0A4 (0x88C): between `bus_input` and `bus_camera`; no cut inside.
- 8C0275AC-8C0276D8 (0x12C): after `sprite`; open place.
- 8C028CE4-8C02C87C (0x3B98): after `attract`; sized 6x `title`, so the DC
  `attract`/`title` pair is probably replaced by larger arcade attract code;
  open places 8C02A138, 8C02B8A4, 8C02C6CC are the candidate cuts.

Low: `input` / `game` (8C023468-8C024EEC, REQUIRED at the end only; open places
8C023648, 8C023AB8, 8C023BE8 are the candidate cuts), `unused_load`,
`drive_msg`/`grading` (no cut between them), `passenger`.

## SDK range

- 8C021000-8C02117C: `strt1` (R10.1; `DSGLH` at 8C0210DC).
- 8C04AB7C-8C04EC1E: SHC runtime (`__divls` first, `_mvsto2b` last); its `C` follows at 8C058010.
- 8C071558 on: Katana libs (`ninja`, `sg_sd`, `shinobi`, `sofdec`, `sofdecfx`,
  `cri_adxs`, `sg_mw*`, `kamui2`, `kmutil`), PSG up to ~8C10B4C8. On DC the
  same libs sit in PSG after the game `D`, so the layout order is unchanged.
- 852 of the 3585 R10.1 objects are placed.

## Rev A flags in NAOMI

| Flag | Function | NAOMI |
|---|---|---|
| `REV_A_FIX_ROUTE_LOAD_STALE_POINTERS` | `RouteSpawnLoadTask`, `UnusedLoadSpawnTask` | unknown: `route`/`unused_load` not recognised |
| `REV_A_FIX_VMU_RUN_REPORT_GAME_MODE` | `SystemMenuWriteToVmu` | **Rev A**: exact at 8C02D4A0 (original: 221 bytes differ) |
| `REV_A_CHANGE_FAR_MIRROR_NIGHT_LIGHT` | `drawMirror` | **Rev A**: `BusDrawUpdateModels` exact at 8C03EF04, 0x358 bytes (original 0x2E4) |
| `REV_A_FIX_HUD_MARK_TIMER_INIT` | `HudSpawnTask` | **Rev A**: the extra `mov.l @(pc),r2` for `var_hudMark+8` is present (8C0364E8), rest identical bar PC displacements |
| `REV_A_FIX_MIRROR_ODD_LANE` | `BusInputUpdate` | **Rev A**: 0x4B6 bytes at 8C03B362 (original 0x49A); two `mov #0/#1,r4` immediates differ, so it is not byte-identical |
| `REV_A_CHANGE_LANE_STRADDLE_RULE` | `gradeLaneUse` | unknown: `grading` not recognised |
| `REV_A_FIX_FAILED_RUN_DAY_GAME_MODE` | `onFadeRunFailed` | unknown: `grading` not recognised |
| `REV_A_CHANGE_GAME_INIT_SKIP_UNUSED_VARS` | `GameInit` | unknown: `game` not recognised |
| `REV_A_FIX_START_STOP_INDEX_RESET` | `GameStartSelectedCourse` | unknown: `game` not recognised |
| `REV_A_CHANGE_SAVE_DAYS_CLAMP` | `FileSelectIsSaveValid` | **Rev A**: identical to Rev A (0x62 bytes at 8C0315D0, two PC displacements differ); original is 0x5E |
| `REV_A_FIX_STOP_SETUP_SEGMENT_REREAD` | `StopSetup` | unknown: `stop` not recognised |
| `REV_A_CHANGE_TRAFFIC_PITCH_SPEED_LIMIT` | `BusDrawPlaceEntity` | **Rev A**: exact at 8C03F25C |
| `REV_A_CHANGE_TRIAL_VERSION_DIALOG` | `course_menu` data | **Rev A**: both trial-version lines are in NAOMI's C (8C054B44, 8C054B84), absent from the original |

Seven of the thirteen are Rev A; none is the original form; six are in units
NAOMI rewrote (no seed of 6 bytes or more finds `input`, `game`, `route`,
`stop`, `grading`, `unused_load`), so they cannot be told apart without
reading the code.
