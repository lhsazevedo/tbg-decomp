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

/* One flag per Rev A or NAOMI change, defined for the versions that have it.
   Units test `#ifdef FLAG`, never VERSION. REV_A_FIX_/NAOMI_FIX_ = bug fix,
   else the change, verb first; the REV_A_ (or NAOMI_) prefix says where a
   change came from, apart from changes of our own. */

#if VERSION >= VERSION_REVA

/* RouteInstallLoad / RouteInstallUnusedLoad also NULL var_routeModelIndexes and var_viewParams. */
#define REV_A_FIX_ROUTE_LOAD_STALE_POINTERS

/* SystemMenuWriteToVmu copies the run report only when var_gameMode == 0. */
#define REV_A_FIX_VMU_RUN_REPORT_GAME_MODE

/* onFadeRunFailed advances the day count only when var_gameMode == 0. */
#define REV_A_FIX_FAILED_RUN_DAY_GAME_MODE

/* HudInstall also initializes var_hudMark.displayTimer_0x08. */
#define REV_A_FIX_HUD_MARK_TIMER_INIT

/* BusInputUpdate turn-signal mirror tests also show the mirror on an odd lane. */
#define REV_A_FIX_MIRROR_ODD_LANE

/* GameStartSelectedCourse resets var_startStopIndex in non-normal play modes. */
#define REV_A_FIX_START_STOP_INDEX_RESET

/* StopSetup re-reads the segment table before the extra-stop pick. */
#define REV_A_FIX_STOP_SETUP_SEGMENT_REREAD

/* GameInit no longer touches var_8c226434 / var_8c226438. */
#define REV_A_SKIP_GAME_INIT_UNUSED_VARS

/* FileSelectIsSaveValid clamps a day count above 30 instead of failing. */
#define REV_A_CLAMP_SAVE_DAYS

/* drawMirror: the far mirror model at night uses the simple light. */
#define REV_A_SIMPLIFY_FAR_MIRROR_NIGHT_LIGHT

/* BusDrawPlaceEntity stores a traffic vehicle's pitch only below 60 km/h. */
#define REV_A_LIMIT_TRAFFIC_PITCH_SPEED

/* gradeLaneUse: new lane-straddle rule and allowances. */
#define REV_A_REVISE_LANE_STRADDLE_RULE

/* Course menu: the unused trial-version dialog (data). */
#define REV_A_ADD_TRIAL_VERSION_DIALOG

#endif /* VERSION >= VERSION_REVA */

#if VERSION >= VERSION_NAOMI

/* NAOMI changes, on top of Rev A's. */

/* SbInitSystem: the heap runs to 0x8dffffff, the end of NAOMI's 32 MB. */
#define NAOMI_USE_WORK_RAM_32MB

/* MessageBox: a textbox that scrolls sideways and wraps (the attract ticker). */
#define NAOMI_ADD_SCROLLING_MESSAGE_BOX

/* CinematicStartTour: the caption textbox is one line (32 px) tall, not two. */
#define NAOMI_SHRINK_TOUR_TEXTBOX_ONE_LINE

/* CurrentCourse gains relineBus_0x50, which ReplayMenuFreeSessionAssets frees;
   while var_relining_8c1d8d1c is set, the bus starts at one of its points
   (mode 1 also skips the stop scenes). */
#define NAOMI_ADD_RELINE_BUS

/* Vibration goes through a pattern player of NAOMI's own in cabinet: VibClear's
   callers call IoVibReset_8c0243a2 instead, driveCueTask starts pattern 0
   (IoVibStart_8c0242f4) where it called VibStart and steps it (IoVibStep_8c024332) where
   it called VibUpdate, and BusInputUpdate starts pattern 1 where it called
   VibStart(0). */
#define NAOMI_ADD_CABINET_VIB_PLAYER

/* The common menu resources (var_menuState.resourceGroupA_0x00) stay loaded:
   ResGroupFreeAll, ProfileFileEnter and AlbumEnter keep them, and the menus
   no longer request them. */
#define NAOMI_KEEP_COMMON_RESOURCES_RESIDENT

/* Sprite: SpriteGetQuadSize, for the quad-texture sprite sheets NAOMI's title
   draws. */
#define NAOMI_ADD_QUAD_SPRITE_SHEETS

/* RenderQueueDrawAlt queues DRAW_CMD_CALL_ALT (7), which render draws as
   DRAW_CMD_CALL; hud uses it. */
#define NAOMI_ADD_DRAW_CMD_CALL_ALT

/* CourseMenuRequestCommonResources loads arcade_common_parts.dat,
   arcade_common.dat and arcade_common.pvm. */
#define NAOMI_LOAD_ARCADE_COMMON_RESOURCES

/* fadeOutTask also clears var_sceneVisible_8c226560 when its hold ends, as
   RenderDrawFrame's own fade-out does. */
#define NAOMI_HIDE_SCENE_ON_FADE_OUT

/* initEntryState: a spawn's path seek that runs off the path's end, or into a
   block the script does not enter with opcode 1, restarts at the first block. */
#define NAOMI_FIX_TRAFFIC_SPAWN_PAST_PATH_END

/* TrafficRunEntryScript: while asset_queues' var_tampered_8c173ca8 is 1, opcode 1 sets
   the cruise speed to 100. */
#define NAOMI_OVERRIDE_TRAFFIC_SPEED

/* driveCueTask: the stop-name ADX starts at 30/8/17 (Wangan/Shinjuku/Ome; DC
   63/40/17), with no practice-lesson offset. */
#define NAOMI_RENUMBER_STOP_NAME_ADX

/* DriveCue: a MIDI loop (midiHandles[2], sequence 2) that bus_input starts and
   stops as the bus shifts into and out of reverse. */
#define NAOMI_ADD_REVERSE_BEEP

/* BusCameraUpdate: the view changes on the cabinet's switch 0x10
   (IoGetSwitches_8c024c7e), not the pad's Y, and never in the attract demo. */
#define NAOMI_USE_ARCADE_VIEW_BUTTON

/* BusCameraUpdate: the cockpit camera sits 2 + the pitch offset above the
   bus's origin in its own frame (through its world matrix), not straight
   above its position. */
#define NAOMI_PLACE_COCKPIT_CAMERA_IN_BUS_FRAME

/* asset_queues: while title's checksum check has failed (var_checksumFailed_8c173cac == 1),
   a failed PVM read zeroes two bytes of the buffer at a random offset. */
#define NAOMI_CORRUPT_LOADS_ON_CHECKSUM_FAIL

/* MenuState gains a word at 0x78 (unidentified; title's), which moves
   bupInfo_0x78 to 0x7c. */
#define NAOMI_ADD_MENU_STATE_WORD_0X78

/* vm_select's draw functions draw nothing and file_select's are gone (NAOMI's
   title never enters either screen). */
#define NAOMI_DROP_VM_SCREENS_DRAW

/* vmMenuTask's fade out to file select ends without entering it. */
#define NAOMI_SKIP_FILE_SELECT

/* FileSelectResetSettingDefaults: the default view is the cockpit (0; DC 2,
   third person near). */
#define NAOMI_DEFAULT_TO_COCKPIT_VIEW

/* BusTask: outside the attract demo the cabinet drives the bus (bus_input's
   BusInputUpdateCabinet, not BusInputUpdate); switch 4 closes the doors, 8
   requests the stop announcement (DC: the pad's A for both) and 2 plays SFX
   25. bus_input: the pedals, wheel and signal switches, and a reverse lever
   for the gear selector. */
#define NAOMI_USE_ARCADE_BUS_CONTROLS

/* BusTask: the demo play mode also takes the bus camera while attract's
   var_8c1d9094.busCamera_0x00 is 1. */
#define NAOMI_ENABLE_DEMO_BUS_CAMERA

/* scene_objects: type-2/3 rows (and their request slots) carry a fifth flag
   byte, the phase their task starts in (DC: 0). */
#define NAOMI_ADD_SCENE_OBJECT_START_PHASE

/* results: a run-end screen of NAOMI's own (ResultsShowRunEndScreen, for
   grading): the common sprite 0 for 60 frames, a fade out, then title's
   TitleShowStopMap_8c02ad5c(1). */
#define NAOMI_ADD_ARCADE_RUN_END_SCREEN

/* var_bootSentinel is 8 bytes: strcpy's "FortyFive" runs 2 bytes into cabinet's
   B. */
#define NAOMI_SIZE_BOOT_SENTINEL_8_BYTES

/* The drive input tasks look for no vibration pack (var_vibport is -1 every
   frame) and leave the pad state alone when port 0 has no controller. */
#define NAOMI_DROP_PAD_VIB_PORT

/* IoInstall mode 2: a task that copies port 0's held buttons as they are. */
#define NAOMI_ADD_INPUT_RAW_TASK

/* io: the motor board's status check and error prints, for the motor state
   machine (NAOMI_ADD_CABINET_IO), which GameMain steps. */
#define NAOMI_ADD_MOTOR_STATUS

/* io also carries the cabinet's I/O (NAOMI's from 8c023be8): the switches
   and axes, lamps, the motor board and its vibration patterns, the mac files,
   operator settings, rankings and credits. */
#define NAOMI_ADD_CABINET_IO

/* sound reads manatee.drv and bus.mlt itself (game no longer loads them into
   var_sndDrvData/var_sndBankData, which are gone). */
#define NAOMI_LOAD_SOUND_FILES_IN_SOUND

/* SndSetSoundMode and SndGetSoundMode do nothing: no console system config. */
#define NAOMI_DROP_SOUND_MODE_CONFIG

/* SndSetMidiVol: the ten SFX volume steps top out at 127 (DC 229). */
#define NAOMI_LOWER_MIDI_VOL_STEPS

/* The only ADXF partition is voice.afs, 50 files (DC: bgm.afs, then
   voice.afs). */
#define NAOMI_DROP_BGM_AFS

/* hud's bottom panel reaches the screen's edge, x 640 and y 480 (DC 639,
   479). */
#define NAOMI_FIX_HUD_PANEL_SCREEN_EDGE

/* hud: before the first segment of a day or night course, and the second, a
   card of NAOMI's sprite sheet for 180 frames, then a fade out, before the
   drive starts (called from 025bb4's load task). */
#define NAOMI_ADD_SEGMENT_START_CARDS

/* hud: an overlay task on the first segment (HudInstallOverlay, from route):
   guide prompts picked by the map's cues, with the cabinet's lamps blinking;
   arrows at the HUD's popups; an on-time sign; and points drained every
   second once late. */
#define NAOMI_ADD_HUD_OVERLAY

/* stopSceneTask: the stop scene ends as soon as its last phase starts; the run
   clock no longer counts up to the schedule time (setCountUpStep is gone). */
#define NAOMI_DROP_STOP_CLOCK_CATCH_UP

/* stopSceneTask: the BGM after a stop is ADX time of day + 4/1 (Wangan/
   Shinjuku; DC 8/2/5); Ome's case sets no track. */
#define NAOMI_RENUMBER_STOP_BGM_ADX

/* skipStopTask plays the route's BGM (as stopSceneTask's end does, Shinjuku's
   attract demo track 2) and leaves the camera mode alone. */
#define NAOMI_PLAY_BGM_ON_SKIP_STOP

/* attract plays two demos, demo1 and demo10, from a table of NAOMI's own
   (DC: 10 of its 20 entries). */
#define NAOMI_REPLACE_ATTRACT_DEMOS

/* AttractStart collects texture memory and sizes the queues for the demo
   and the overlay's three add_demo files (DC: the demo only); the demo's
   load task frees them. */
#define NAOMI_RESIZE_DEMO_QUEUES

/* attract: an overlay task over the demo (game installs it): the tour, or
   a guide of scrolling prompts and sprites that pauses the demo; either
   ends on a timeout, the start switch or a credit. */
#define NAOMI_ADD_ATTRACT_GUIDE

/* The loading screen is NAOMI's own (route: load_arcade.pvr/.bin, drawn as
   quad textures); game no longer loads DC's, and var_loadingResourceGroup is
   gone. */
#define NAOMI_USE_ARCADE_LOADING_SCREEN

/* route: NAOMI's course tables (segments, stop counts, scene objects, one
   more course), and each course carries three schedules (ukn_0x0c), one
   picked by io's operator setting. */
#define NAOMI_USE_ARCADE_COURSES

/* route: RouteFreeVehicleAssets no longer releases the interior's cache
   textures, and segmentReloadTask no longer loads them. */
#define NAOMI_DROP_INTERIOR_TEXTURE_CACHE

/* route: Shinjuku's and Wangan's courses load from \COMMON (DC: \SD_COMMON
   etc.); their PVR directories and Ome's stay. */
#define NAOMI_USE_COMMON_DIR

/* route queues the course's four mac files only in the attract demo;
   otherwise routeLoadTask has io's IoLoadMacFiles_8c024012 provide them. */
#define NAOMI_LOAD_ARCADE_MAC_FILES

/* RouteInstallSegmentReload refunds io's IoGetSegmentRefund_8c0249b8() driver points
   (an operator setting; DC 30). */
#define NAOMI_READ_SEGMENT_REFUND_SETTING

/* pickWaitingPassengers: every candidate spot gets a passenger (up to 16;
   DC: a random 1..candidates). */
#define NAOMI_FILL_ALL_STOP_CANDIDATES

/* StopSetup: story-event segments no longer force a stop. */
#define NAOMI_DROP_EVENT_STOPS

/* StopSetup: the run clock starts 450 before the current schedule entry and
   the schedule time is entry 1, with no practice-mode case. */
#define NAOMI_REVISE_STOP_SETUP_SCHEDULE

/* StopUpdateArrival: stopping within 5.0 of the stop arrives (DC 3.0). */
#define NAOMI_WIDEN_STOP_ARRIVAL_RADIUS_5

/* stop gains FUN_8c044618, an uncalled copy of StopAdvance that takes the
   headings from atan2f. */
#define NAOMI_ADD_UNUSED_STOP_ADVANCE_ATAN2F

/* pauseTask and pauseToggleTask neither pause (no pause menu, no Start
   freeze) nor return to the title on a soft reset. */
#define NAOMI_DROP_PAUSE

/* GameStartCourse always starts in manual drive mode (DC: the saved
   setting). */
#define NAOMI_START_COURSE_IN_MANUAL_DRIVE

/* GameInit: 0x2c0000 bytes of texture memory and larger vertex buffers. */
#define NAOMI_GROW_GRAPHICS_MEMORY

/* GameInit inits njPrint (size 16); DC only in the debug-menu build. */
#define NAOMI_INIT_PRINT

/* GameInit loads the door motion from \\COMMON and NAOMI's warning.* sprite
   sheet (var_8c1d8d8c); its queues are sized for NAOMI's boot requests. */
#define NAOMI_LOAD_BOOT_ASSETS

/* GameInit starts and brings up NAOMI's JVS I/O (io, 0475c4, 049b60);
   GameMain runs it every frame. */
#define NAOMI_RUN_ARCADE_IO

/* GameMain, once sound is up, takes the credit state and chimes on a coin or
   a service credit. */
#define NAOMI_TAKE_COIN_CREDITS

/* GameInit seeds the random numbers from a system word (0475c4). */
#define NAOMI_SEED_RANDOM_AT_BOOT

/* GameInit starts every course over from its first object layout. */
#define NAOMI_RESET_COURSE_VARIANTS

/* bootTask reads a texture of title's from cartridge ROM before TitleStart. */
#define NAOMI_READ_TITLE_ROM_TEXTURE

/* grading: NAOMI's penalty points (most between -10 and -30; DC up to
   -200), each banner printing its number. */
#define NAOMI_USE_ARCADE_PENALTIES

/* grading: running late drains io's IoGetLateDrain_8c0249ac() points every 30
   frames (DC 1, and only with a drive mark up) and blinks msgSet 0x1d's
   banner until the bus is back on time. */
#define NAOMI_DRAIN_LATE_POINTS

/* adjustPoints leaves the points alone on a day course's first segment
   (the guided one). */
#define NAOMI_FREE_FIRST_SEGMENT

/* adjustPoints also hands each penalty to io's IoSubtractTally_8c0246ea tally. */
#define NAOMI_TALLY_LOST_POINTS

/* handleBump: a pedestrian near miss counts only once the collision
   cooldown has run out, and arms the cooldowns (DC: every frame, and it
   blocks collision penalties for good). */
#define NAOMI_COOL_DOWN_BUMPS

/* grading: no INSTR_BLOCK_INTERSECTION penalties, neither for stopping in a
   junction nor for idling 60s before moving off. */
#define NAOMI_DROP_BLOCKING_PENALTIES

/* gradeFrame docks a missed announcement in every play mode (DC: not in a
   practice drill without rule bit 0). */
#define NAOMI_ENFORCE_ANNOUNCE_RULE_ALWAYS

/* driveMsgDraw: a passed run shows the common sprite 2 at (160, 160) (DC:
   the mark sheet's 0x78 at the origin). */
#define NAOMI_REPLACE_RUN_PASSED_SPRITE

/* driveMsgDraw's banners use quad texture attribute 0x0a8f (DC 0x0a8d). */
#define NAOMI_SET_DRIVE_MSG_QUAD_ATTR

#endif /* VERSION >= VERSION_NAOMI */

#endif /* _VERSION_H */
