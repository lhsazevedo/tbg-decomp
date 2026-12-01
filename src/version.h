#ifndef _VERSION_H
#define _VERSION_H

/* Game versions, set by build.py --version. Ordered: a later release
   compares greater. */
#define VERSION_ORIG 0 /* V1.003, 1999-11-24 */
#define VERSION_REVA 1 /* V2.000, 2000-01-06 */
#define VERSION_NAOMI 2 /* epr-23468a, derived from Rev A */

#ifndef VERSION
#define VERSION VERSION_ORIG
#endif

/* One flag per Rev A change; the version only picks the defaults. Units test
   `#if FLAG` (always 0 or 1), never VERSION. Override one with -DFLAG=0/1.
   REV_A_FIX_ = bug fix, REV_A_CHANGE_ = rule or content change; the REV_A_
   (or NAOMI_) prefix says where a change came from, apart from changes of our
   own. */

#if VERSION >= VERSION_REVA
#define VERSION_DEFAULT 1
#else
#define VERSION_DEFAULT 0
#endif

#if VERSION >= VERSION_NAOMI
#define NAOMI_DEFAULT 1
#else
#define NAOMI_DEFAULT 0
#endif

/* RouteInstallLoad / RouteInstallUnusedLoad also NULL var_routeModelIndexes and var_viewParams. */
#ifndef REV_A_FIX_ROUTE_LOAD_STALE_POINTERS
#define REV_A_FIX_ROUTE_LOAD_STALE_POINTERS VERSION_DEFAULT
#endif

/* SystemMenuWriteToVmu copies the run report only when var_gameMode == 0. */
#ifndef REV_A_FIX_VMU_RUN_REPORT_GAME_MODE
#define REV_A_FIX_VMU_RUN_REPORT_GAME_MODE VERSION_DEFAULT
#endif

/* onFadeRunFailed advances the day count only when var_gameMode == 0. */
#ifndef REV_A_FIX_FAILED_RUN_DAY_GAME_MODE
#define REV_A_FIX_FAILED_RUN_DAY_GAME_MODE VERSION_DEFAULT
#endif

/* HudInstall also initializes var_hudMark.displayTimer_0x08. */
#ifndef REV_A_FIX_HUD_MARK_TIMER_INIT
#define REV_A_FIX_HUD_MARK_TIMER_INIT VERSION_DEFAULT
#endif

/* BusInputUpdate turn-signal mirror tests also show the mirror on an odd lane. */
#ifndef REV_A_FIX_MIRROR_ODD_LANE
#define REV_A_FIX_MIRROR_ODD_LANE VERSION_DEFAULT
#endif

/* GameStartSelectedCourse resets var_startStopIndex in non-normal play modes. */
#ifndef REV_A_FIX_START_STOP_INDEX_RESET
#define REV_A_FIX_START_STOP_INDEX_RESET VERSION_DEFAULT
#endif

/* StopSetup re-reads the segment table before the extra-stop pick. */
#ifndef REV_A_FIX_STOP_SETUP_SEGMENT_REREAD
#define REV_A_FIX_STOP_SETUP_SEGMENT_REREAD VERSION_DEFAULT
#endif

/* GameInit no longer touches var_8c226434 / var_8c226438. */
#ifndef REV_A_CHANGE_GAME_INIT_SKIP_UNUSED_VARS
#define REV_A_CHANGE_GAME_INIT_SKIP_UNUSED_VARS VERSION_DEFAULT
#endif

/* FileSelectIsSaveValid clamps a day count above 30 instead of failing. */
#ifndef REV_A_CHANGE_SAVE_DAYS_CLAMP
#define REV_A_CHANGE_SAVE_DAYS_CLAMP VERSION_DEFAULT
#endif

/* drawMirror: the far mirror model at night uses the simple light. */
#ifndef REV_A_CHANGE_FAR_MIRROR_NIGHT_LIGHT
#define REV_A_CHANGE_FAR_MIRROR_NIGHT_LIGHT VERSION_DEFAULT
#endif

/* BusDrawPlaceEntity stores a traffic vehicle's pitch only below 60 km/h. */
#ifndef REV_A_CHANGE_TRAFFIC_PITCH_SPEED_LIMIT
#define REV_A_CHANGE_TRAFFIC_PITCH_SPEED_LIMIT VERSION_DEFAULT
#endif

/* gradeLaneUse: new lane-straddle rule and allowances. */
#ifndef REV_A_CHANGE_LANE_STRADDLE_RULE
#define REV_A_CHANGE_LANE_STRADDLE_RULE VERSION_DEFAULT
#endif

/* Course menu: the unused trial-version dialog (data). */
#ifndef REV_A_CHANGE_TRIAL_VERSION_DIALOG
#define REV_A_CHANGE_TRIAL_VERSION_DIALOG VERSION_DEFAULT
#endif

/* NAOMI changes, on top of Rev A's. */

/* SbInitSystem: the heap runs to 0x8dffffff, the end of NAOMI's 32 MB. */
#ifndef NAOMI_CHANGE_WORK_RAM_32MB
#define NAOMI_CHANGE_WORK_RAM_32MB NAOMI_DEFAULT
#endif

/* MessageBox: a textbox that scrolls sideways and wraps (the attract ticker). */
#ifndef NAOMI_CHANGE_SCROLLING_MESSAGE_BOX
#define NAOMI_CHANGE_SCROLLING_MESSAGE_BOX NAOMI_DEFAULT
#endif

/* CinematicStartTour: the caption textbox is one line (32 px) tall, not two. */
#ifndef NAOMI_CHANGE_TOUR_TEXTBOX_ONE_LINE
#define NAOMI_CHANGE_TOUR_TEXTBOX_ONE_LINE NAOMI_DEFAULT
#endif

/* CurrentCourse gains relineBus_0x50, which ReplayMenuFreeSessionAssets frees;
   while var_relineMode_8c1d8d1c is set, the bus starts at one of its points
   (mode 1 also skips the stop scenes). */
#ifndef NAOMI_CHANGE_RELINE_BUS
#define NAOMI_CHANGE_RELINE_BUS NAOMI_DEFAULT
#endif

/* Vibration goes through a pattern player of NAOMI's own in cabinet: VibClear's
   callers call CabinetVibReset_8c0243a2 instead, driveCueTask starts pattern 0
   (CabinetVibStart_8c0242f4) where it called VibStart and steps it (CabinetVibStep_8c024332) where
   it called VibUpdate, and BusInputUpdate starts pattern 1 where it called
   VibStart(0). */
#ifndef NAOMI_CHANGE_CABINET_VIB_PLAYER
#define NAOMI_CHANGE_CABINET_VIB_PLAYER NAOMI_DEFAULT
#endif

/* The common menu resources (var_menuState.resourceGroupA_0x00) stay loaded:
   ResGroupFreeAll, ProfileFileEnter and AlbumEnter keep them, and the menus
   no longer request them. */
#ifndef NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT
#define NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT NAOMI_DEFAULT
#endif

/* Sprite: SpriteGetQuadSize, for the quad-texture sprite sheets NAOMI's title
   draws. */
#ifndef NAOMI_CHANGE_QUAD_SPRITE_SHEETS
#define NAOMI_CHANGE_QUAD_SPRITE_SHEETS NAOMI_DEFAULT
#endif

/* RenderQueueDrawAlt queues DRAW_CMD_CALL_ALT (7), which render draws as
   DRAW_CMD_CALL; hud uses it. */
#ifndef NAOMI_CHANGE_DRAW_CMD_CALL_ALT
#define NAOMI_CHANGE_DRAW_CMD_CALL_ALT NAOMI_DEFAULT
#endif

/* CourseMenuRequestCommonResources loads arcade_common_parts.dat,
   arcade_common.dat and arcade_common.pvm. */
#ifndef NAOMI_CHANGE_ARCADE_COMMON_RESOURCES
#define NAOMI_CHANGE_ARCADE_COMMON_RESOURCES NAOMI_DEFAULT
#endif

/* fadeOutTask also clears var_sceneVisible_8c226560 when its hold ends, as
   RenderDrawFrame's own fade-out does. */
#ifndef NAOMI_CHANGE_FADE_OUT_HIDES_SCENE
#define NAOMI_CHANGE_FADE_OUT_HIDES_SCENE NAOMI_DEFAULT
#endif

/* initEntryState: a spawn's path seek that runs off the path's end, or into a
   block the script does not enter with opcode 1, restarts at the first block. */
#ifndef NAOMI_FIX_TRAFFIC_SPAWN_PAST_PATH_END
#define NAOMI_FIX_TRAFFIC_SPAWN_PAST_PATH_END NAOMI_DEFAULT
#endif

/* TrafficRunEntryScript: while asset_queues' var_tampered_8c173ca8 is 1, opcode 1 sets
   the cruise speed to 100. */
#ifndef NAOMI_CHANGE_TRAFFIC_SPEED_OVERRIDE
#define NAOMI_CHANGE_TRAFFIC_SPEED_OVERRIDE NAOMI_DEFAULT
#endif

/* driveCueTask: the stop-name ADX starts at 30/8/17 (Wangan/Shinjuku/Ome; DC
   63/40/17), with no practice-lesson offset. */
#ifndef NAOMI_CHANGE_STOP_NAME_ADX
#define NAOMI_CHANGE_STOP_NAME_ADX NAOMI_DEFAULT
#endif

/* DriveCue: a MIDI loop (midiHandles[2], sequence 2) that bus_input starts and
   stops as the bus shifts into and out of reverse. */
#ifndef NAOMI_CHANGE_REVERSE_BEEP
#define NAOMI_CHANGE_REVERSE_BEEP NAOMI_DEFAULT
#endif

/* BusCameraUpdate: the view changes on the cabinet's switch 0x10
   (CabinetGetSwitches_8c024c7e), not the pad's Y, and never in the attract demo. */
#ifndef NAOMI_CHANGE_ARCADE_VIEW_BUTTON
#define NAOMI_CHANGE_ARCADE_VIEW_BUTTON NAOMI_DEFAULT
#endif

/* BusCameraUpdate: the cockpit camera sits 2 + the pitch offset above the
   bus's origin in its own frame (through its world matrix), not straight
   above its position. */
#ifndef NAOMI_CHANGE_COCKPIT_CAMERA_IN_BUS_FRAME
#define NAOMI_CHANGE_COCKPIT_CAMERA_IN_BUS_FRAME NAOMI_DEFAULT
#endif

/* asset_queues: while title's checksum check has failed (var_8c173cac == 1),
   a failed PVM read zeroes two bytes of the buffer at a random offset. */
#ifndef NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS
#define NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS NAOMI_DEFAULT
#endif

/* asset_queues' empty base dir points at cabinet's "DATA EMPTY"; asset_queues
   has no C section. */
#ifndef NAOMI_CHANGE_DATA_EMPTY_IN_CABINET
#define NAOMI_CHANGE_DATA_EMPTY_IN_CABINET NAOMI_DEFAULT
#endif

/* MenuState gains a word at 0x78 (unidentified; title's), which moves
   bupInfo_0x78 to 0x7c. */
#ifndef NAOMI_CHANGE_MENU_STATE_WORD_0X78
#define NAOMI_CHANGE_MENU_STATE_WORD_0X78 NAOMI_DEFAULT
#endif

/* vm_select's draw functions draw nothing and file_select's are gone (NAOMI's
   title never enters either screen). */
#ifndef NAOMI_CHANGE_VM_SCREENS_DRAW_NOTHING
#define NAOMI_CHANGE_VM_SCREENS_DRAW_NOTHING NAOMI_DEFAULT
#endif

/* vmMenuTask's fade out to file select ends without entering it. */
#ifndef NAOMI_CHANGE_VM_SELECT_SKIPS_FILE_SELECT
#define NAOMI_CHANGE_VM_SELECT_SKIPS_FILE_SELECT NAOMI_DEFAULT
#endif

/* FileSelectResetSettingDefaults: the default view is the cockpit (0; DC 2,
   third person near). */
#ifndef NAOMI_CHANGE_DEFAULT_VIEW_COCKPIT
#define NAOMI_CHANGE_DEFAULT_VIEW_COCKPIT NAOMI_DEFAULT
#endif

/* BusTask: outside the attract demo the cabinet drives the bus (bus_input's
   BusInputUpdateCabinet, not BusInputUpdate); switch 4 closes the doors, 8
   requests the stop announcement (DC: the pad's A for both) and 2 plays SFX
   25. bus_input: the pedals, wheel and signal switches, and a reverse lever
   for the gear selector. */
#ifndef NAOMI_CHANGE_ARCADE_BUS_CONTROLS
#define NAOMI_CHANGE_ARCADE_BUS_CONTROLS NAOMI_DEFAULT
#endif

/* BusTask: the demo play mode also takes the bus camera while attract's
   var_8c1d9094.busCamera_0x00 is 1. */
#ifndef NAOMI_CHANGE_DEMO_BUS_CAMERA
#define NAOMI_CHANGE_DEMO_BUS_CAMERA NAOMI_DEFAULT
#endif

/* scene_objects: type-2/3 rows (and their request slots) carry a fifth flag
   byte, the phase their task starts in (DC: 0). */
#ifndef NAOMI_CHANGE_SCENE_OBJECT_START_PHASE
#define NAOMI_CHANGE_SCENE_OBJECT_START_PHASE NAOMI_DEFAULT
#endif

/* results: a run-end screen of NAOMI's own (ResultsShowRunEndScreen, for
   grading): the common sprite 0 for 60 frames, a fade out, then title's
   TitleShowStopMap_8c02ad5c(1). */
#ifndef NAOMI_CHANGE_ARCADE_RUN_END_SCREEN
#define NAOMI_CHANGE_ARCADE_RUN_END_SCREEN NAOMI_DEFAULT
#endif

/* InputCheckColdBoot's "FortyFive" is cabinet's (8C04EF10, after "DATA EMPTY"). */
#ifndef NAOMI_CHANGE_FORTY_FIVE_IN_CABINET
#define NAOMI_CHANGE_FORTY_FIVE_IN_CABINET NAOMI_DEFAULT
#endif

/* var_bootSentinel is 8 bytes: strcpy's "FortyFive" runs 2 bytes into cabinet's
   B. */
#ifndef NAOMI_CHANGE_BOOT_SENTINEL_8_BYTES
#define NAOMI_CHANGE_BOOT_SENTINEL_8_BYTES NAOMI_DEFAULT
#endif

/* The drive input tasks look for no vibration pack (var_vibport is -1 every
   frame) and leave the pad state alone when port 0 has no controller. */
#ifndef NAOMI_CHANGE_NO_PAD_VIB_PORT
#define NAOMI_CHANGE_NO_PAD_VIB_PORT NAOMI_DEFAULT
#endif

/* InputInstall mode 2: a task that copies port 0's held buttons as they are. */
#ifndef NAOMI_CHANGE_INPUT_RAW_TASK
#define NAOMI_CHANGE_INPUT_RAW_TASK NAOMI_DEFAULT
#endif

/* input: the motor board's status check and error prints, for 023be8's motor
   state machine, which GameMain steps. */
#ifndef NAOMI_CHANGE_MOTOR_STATUS
#define NAOMI_CHANGE_MOTOR_STATUS NAOMI_DEFAULT
#endif

/* sound reads manatee.drv and bus.mlt itself (game no longer loads them into
   var_sndDrvData/var_sndBankData, which are gone). */
#ifndef NAOMI_CHANGE_SOUND_LOADS_OWN_FILES
#define NAOMI_CHANGE_SOUND_LOADS_OWN_FILES NAOMI_DEFAULT
#endif

/* SndSetSoundMode and SndGetSoundMode do nothing: no console system config. */
#ifndef NAOMI_CHANGE_NO_SOUND_MODE_CONFIG
#define NAOMI_CHANGE_NO_SOUND_MODE_CONFIG NAOMI_DEFAULT
#endif

/* SndSetMidiVol: the ten SFX volume steps top out at 127 (DC 229). */
#ifndef NAOMI_CHANGE_MIDI_VOL_STEPS
#define NAOMI_CHANGE_MIDI_VOL_STEPS NAOMI_DEFAULT
#endif

/* The only ADXF partition is voice.afs, 50 files (DC: bgm.afs, then
   voice.afs). */
#ifndef NAOMI_CHANGE_VOICE_AFS_ONLY
#define NAOMI_CHANGE_VOICE_AFS_ONLY NAOMI_DEFAULT
#endif

/* hud's bottom panel reaches the screen's edge, x 640 and y 480 (DC 639,
   479). */
#ifndef NAOMI_FIX_HUD_PANEL_SCREEN_EDGE
#define NAOMI_FIX_HUD_PANEL_SCREEN_EDGE NAOMI_DEFAULT
#endif

/* hud: before the first segment of a day or night course, and the second, a
   card of NAOMI's sprite sheet for 180 frames, then a fade out, before the
   drive starts (called from 025bb4's load task). */
#ifndef NAOMI_CHANGE_SEGMENT_START_CARDS
#define NAOMI_CHANGE_SEGMENT_START_CARDS NAOMI_DEFAULT
#endif

/* hud: an overlay task on the first segment (HudInstallOverlay, from route):
   guide prompts picked by the map's cues, with the cabinet's lamps blinking;
   arrows at the HUD's popups; an on-time sign; and points drained every
   second once late. */
#ifndef NAOMI_CHANGE_HUD_OVERLAY
#define NAOMI_CHANGE_HUD_OVERLAY NAOMI_DEFAULT
#endif

/* stopSceneTask: the stop scene ends as soon as its last phase starts; the run
   clock no longer counts up to the schedule time (setCountUpStep is gone). */
#ifndef NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP
#define NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP NAOMI_DEFAULT
#endif

/* stopSceneTask: the BGM after a stop is ADX time of day + 4/1 (Wangan/
   Shinjuku; DC 8/2/5); Ome's case sets no track. */
#ifndef NAOMI_CHANGE_STOP_BGM_ADX
#define NAOMI_CHANGE_STOP_BGM_ADX NAOMI_DEFAULT
#endif

/* skipStopTask plays the route's BGM (as stopSceneTask's end does, Shinjuku's
   attract demo track 2) and leaves the camera mode alone. */
#ifndef NAOMI_CHANGE_SKIP_STOP_PLAYS_BGM
#define NAOMI_CHANGE_SKIP_STOP_PLAYS_BGM NAOMI_DEFAULT
#endif

/* attract plays two demos, demo1 and demo10, from a table of NAOMI's own
   (DC: 10 of its 20 entries). */
#ifndef NAOMI_CHANGE_ATTRACT_DEMOS
#define NAOMI_CHANGE_ATTRACT_DEMOS NAOMI_DEFAULT
#endif

/* AttractStart collects texture memory and sizes the queues for the demo
   and the overlay's three add_demo files (DC: the demo only); the demo's
   load task frees them. */
#ifndef NAOMI_CHANGE_DEMO_QUEUES
#define NAOMI_CHANGE_DEMO_QUEUES NAOMI_DEFAULT
#endif

/* attract: an overlay task over the demo (game installs it): the tour, or
   a guide of scrolling prompts and sprites that pauses the demo; either
   ends on a timeout, the start switch or a credit. */
#ifndef NAOMI_CHANGE_ATTRACT_GUIDE
#define NAOMI_CHANGE_ATTRACT_GUIDE NAOMI_DEFAULT
#endif

/* The loading screen is NAOMI's own (route: load_arcade.pvr/.bin, drawn as
   quad textures); game no longer loads DC's, and var_loadingResourceGroup is
   gone. */
#ifndef NAOMI_CHANGE_ARCADE_LOADING_SCREEN
#define NAOMI_CHANGE_ARCADE_LOADING_SCREEN NAOMI_DEFAULT
#endif

/* route: NAOMI's course tables (segments, stop counts, scene objects, one
   more course), and each course carries three schedules (ukn_0x0c), one
   picked by 023be8's operator setting. */
#ifndef NAOMI_CHANGE_ARCADE_COURSES
#define NAOMI_CHANGE_ARCADE_COURSES NAOMI_DEFAULT
#endif

/* route: RouteFreeVehicleAssets no longer releases the interior's cache
   textures, and segmentReloadTask no longer loads them. */
#ifndef NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE
#define NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE NAOMI_DEFAULT
#endif

/* route: Shinjuku's and Wangan's courses load from \COMMON (DC: \SD_COMMON
   etc.); their PVR directories and Ome's stay. */
#ifndef NAOMI_CHANGE_COMMON_DIR
#define NAOMI_CHANGE_COMMON_DIR NAOMI_DEFAULT
#endif

/* route queues the course's four mac files only in the attract demo;
   otherwise routeLoadTask has 023be8's CabinetLoadMacFiles_8c024012 provide them. */
#ifndef NAOMI_CHANGE_ARCADE_MAC_FILES
#define NAOMI_CHANGE_ARCADE_MAC_FILES NAOMI_DEFAULT
#endif

/* RouteInstallSegmentReload refunds 023be8's CabinetGetSegmentRefund_8c0249b8() driver points
   (an operator setting; DC 30). */
#ifndef NAOMI_CHANGE_SEGMENT_REFUND_SETTING
#define NAOMI_CHANGE_SEGMENT_REFUND_SETTING NAOMI_DEFAULT
#endif

/* pickWaitingPassengers: every candidate spot gets a passenger (up to 16;
   DC: a random 1..candidates). */
#ifndef NAOMI_CHANGE_ALL_STOP_CANDIDATES_WAIT
#define NAOMI_CHANGE_ALL_STOP_CANDIDATES_WAIT NAOMI_DEFAULT
#endif

/* StopSetup: story-event segments no longer force a stop. */
#ifndef NAOMI_CHANGE_NO_EVENT_STOPS
#define NAOMI_CHANGE_NO_EVENT_STOPS NAOMI_DEFAULT
#endif

/* StopSetup: the run clock starts 450 before the current schedule entry and
   the schedule time is entry 1, with no practice-mode case. */
#ifndef NAOMI_CHANGE_STOP_SETUP_SCHEDULE
#define NAOMI_CHANGE_STOP_SETUP_SCHEDULE NAOMI_DEFAULT
#endif

/* StopUpdateArrival: stopping within 5.0 of the stop arrives (DC 3.0). */
#ifndef NAOMI_CHANGE_STOP_ARRIVAL_RADIUS_5
#define NAOMI_CHANGE_STOP_ARRIVAL_RADIUS_5 NAOMI_DEFAULT
#endif

/* stop gains FUN_8c044618, an uncalled copy of StopAdvance that takes the
   headings from atan2f. */
#ifndef NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F
#define NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F NAOMI_DEFAULT
#endif

/* pauseTask and pauseToggleTask neither pause (no pause menu, no Start
   freeze) nor return to the title on a soft reset. */
#ifndef NAOMI_CHANGE_NO_PAUSE
#define NAOMI_CHANGE_NO_PAUSE NAOMI_DEFAULT
#endif

/* GameStartCourse always starts in manual drive mode (DC: the saved
   setting). */
#ifndef NAOMI_CHANGE_COURSE_START_MANUAL_DRIVE
#define NAOMI_CHANGE_COURSE_START_MANUAL_DRIVE NAOMI_DEFAULT
#endif

/* GameInit: 0x2c0000 bytes of texture memory and larger vertex buffers. */
#ifndef NAOMI_CHANGE_GRAPHICS_MEMORY
#define NAOMI_CHANGE_GRAPHICS_MEMORY NAOMI_DEFAULT
#endif

/* GameInit inits njPrint (size 16); DC only in the debug-menu build. */
#ifndef NAOMI_CHANGE_INIT_PRINT
#define NAOMI_CHANGE_INIT_PRINT NAOMI_DEFAULT
#endif

/* GameInit loads the door motion from \\COMMON and NAOMI's warning.* sprite
   sheet (var_8c1d8d8c); its queues are sized for NAOMI's boot requests. */
#ifndef NAOMI_CHANGE_BOOT_ASSETS
#define NAOMI_CHANGE_BOOT_ASSETS NAOMI_DEFAULT
#endif

/* GameInit starts and brings up NAOMI's JVS I/O (023be8, 0475c4, 049b60);
   GameMain runs it every frame. */
#ifndef NAOMI_CHANGE_ARCADE_IO
#define NAOMI_CHANGE_ARCADE_IO NAOMI_DEFAULT
#endif

/* GameMain, once sound is up, takes the credit state and chimes on a coin or
   a service credit. */
#ifndef NAOMI_CHANGE_COIN_CREDITS
#define NAOMI_CHANGE_COIN_CREDITS NAOMI_DEFAULT
#endif

/* GameInit seeds the random numbers from a system word (0475c4). */
#ifndef NAOMI_CHANGE_BOOT_RANDOM_SEED
#define NAOMI_CHANGE_BOOT_RANDOM_SEED NAOMI_DEFAULT
#endif

/* GameInit starts every course over from its first object layout. */
#ifndef NAOMI_CHANGE_COURSE_VARIANTS
#define NAOMI_CHANGE_COURSE_VARIANTS NAOMI_DEFAULT
#endif

/* bootTask reads a texture of title's from cartridge ROM before TitleStart. */
#ifndef NAOMI_CHANGE_TITLE_ROM_TEXTURE
#define NAOMI_CHANGE_TITLE_ROM_TEXTURE NAOMI_DEFAULT
#endif

/* grading: NAOMI's penalty points (most between -10 and -30; DC up to
   -200), each banner printing its number. */
#ifndef NAOMI_CHANGE_ARCADE_PENALTIES
#define NAOMI_CHANGE_ARCADE_PENALTIES NAOMI_DEFAULT
#endif

/* grading: running late drains 023be8's CabinetGetLateDrain_8c0249ac() points every 30
   frames (DC 1, and only with a drive mark up) and blinks msgSet 0x1d's
   banner until the bus is back on time. */
#ifndef NAOMI_CHANGE_LATE_DRAIN
#define NAOMI_CHANGE_LATE_DRAIN NAOMI_DEFAULT
#endif

/* adjustPoints leaves the points alone on a day course's first segment
   (the guided one). */
#ifndef NAOMI_CHANGE_FIRST_SEGMENT_FREE
#define NAOMI_CHANGE_FIRST_SEGMENT_FREE NAOMI_DEFAULT
#endif

/* adjustPoints also hands each penalty to 023be8's CabinetSubtractTally_8c0246ea tally. */
#ifndef NAOMI_CHANGE_LOST_POINTS_TALLY
#define NAOMI_CHANGE_LOST_POINTS_TALLY NAOMI_DEFAULT
#endif

/* handleBump: a pedestrian near miss counts only once the collision
   cooldown has run out, and arms the cooldowns (DC: every frame, and it
   blocks collision penalties for good). */
#ifndef NAOMI_CHANGE_BUMP_COOLDOWN
#define NAOMI_CHANGE_BUMP_COOLDOWN NAOMI_DEFAULT
#endif

/* grading: no INSTR_BLOCK_INTERSECTION penalties, neither for stopping in a
   junction nor for idling 60s before moving off. */
#ifndef NAOMI_CHANGE_NO_BLOCKING_PENALTIES
#define NAOMI_CHANGE_NO_BLOCKING_PENALTIES NAOMI_DEFAULT
#endif

/* gradeFrame docks a missed announcement in every play mode (DC: not in a
   practice drill without rule bit 0). */
#ifndef NAOMI_CHANGE_ANNOUNCE_RULE_ALWAYS
#define NAOMI_CHANGE_ANNOUNCE_RULE_ALWAYS NAOMI_DEFAULT
#endif

/* driveMsgDraw: a passed run shows the common sprite 2 at (160, 160) (DC:
   the mark sheet's 0x78 at the origin). */
#ifndef NAOMI_CHANGE_RUN_PASSED_SPRITE
#define NAOMI_CHANGE_RUN_PASSED_SPRITE NAOMI_DEFAULT
#endif

/* driveMsgDraw's banners use quad texture attribute 0x0a8f (DC 0x0a8d). */
#ifndef NAOMI_CHANGE_DRIVE_MSG_QUAD_ATTR
#define NAOMI_CHANGE_DRIVE_MSG_QUAD_ATTR NAOMI_DEFAULT
#endif

#endif // _VERSION_H
