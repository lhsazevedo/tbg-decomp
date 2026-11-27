#ifndef _VERSION_H
#define _VERSION_H

/* Game versions, set by build.py --version. Ordered: a later release
   compares greater. */
#define VERSION_ORIG 0 /* V1.003, 1999-11-24 */
#define VERSION_REVA 1 /* V2.000, 2000-01-06 */

#ifndef VERSION
#define VERSION VERSION_ORIG
#endif

/* One flag per Rev A change; the version only picks the defaults. Units test
   `#if FLAG` (always 0 or 1), never VERSION. Override one with -DFLAG=0/1.
   FIX_ = bug fix, CHANGE_ = rule or content change. */

#if VERSION >= VERSION_REVA
#define VERSION_DEFAULT 1
#else
#define VERSION_DEFAULT 0
#endif

/* RouteInstallLoad / UnusedLoadInstall also NULL var_routeModelIndexes and var_viewParams. */
#ifndef FIX_ROUTE_LOAD_STALE_POINTERS
#define FIX_ROUTE_LOAD_STALE_POINTERS VERSION_DEFAULT
#endif

/* SystemMenuWriteToVmu copies the run report only when var_gameMode == 0. */
#ifndef FIX_VMU_RUN_REPORT_GAME_MODE
#define FIX_VMU_RUN_REPORT_GAME_MODE VERSION_DEFAULT
#endif

/* onFadeRunFailed advances the day count only when var_gameMode == 0. */
#ifndef FIX_FAILED_RUN_DAY_GAME_MODE
#define FIX_FAILED_RUN_DAY_GAME_MODE VERSION_DEFAULT
#endif

/* HudInstall also initializes var_hudMark.displayTimer_0x08. */
#ifndef FIX_HUD_MARK_TIMER_INIT
#define FIX_HUD_MARK_TIMER_INIT VERSION_DEFAULT
#endif

/* BusInputUpdate turn-signal mirror tests also show the mirror on an odd lane. */
#ifndef FIX_MIRROR_ODD_LANE
#define FIX_MIRROR_ODD_LANE VERSION_DEFAULT
#endif

/* GameStartSelectedCourse resets var_startStopIndex in non-normal play modes. */
#ifndef FIX_START_STOP_INDEX_RESET
#define FIX_START_STOP_INDEX_RESET VERSION_DEFAULT
#endif

/* StopSetup re-reads the segment table before the extra-stop pick. */
#ifndef FIX_STOP_SETUP_SEGMENT_REREAD
#define FIX_STOP_SETUP_SEGMENT_REREAD VERSION_DEFAULT
#endif

/* GameInit no longer touches var_8c226434 / var_8c226438. */
#ifndef CHANGE_GAME_INIT_SKIP_UNUSED_VARS
#define CHANGE_GAME_INIT_SKIP_UNUSED_VARS VERSION_DEFAULT
#endif

/* FileSelectIsSaveValid clamps a day count above 30 instead of failing. */
#ifndef CHANGE_SAVE_DAYS_CLAMP
#define CHANGE_SAVE_DAYS_CLAMP VERSION_DEFAULT
#endif

/* drawMirror: the far mirror model at night uses the simple light. */
#ifndef CHANGE_FAR_MIRROR_NIGHT_LIGHT
#define CHANGE_FAR_MIRROR_NIGHT_LIGHT VERSION_DEFAULT
#endif

/* BusDrawPlaceEntity stores a traffic vehicle's pitch only below 60 km/h. */
#ifndef CHANGE_TRAFFIC_PITCH_SPEED_LIMIT
#define CHANGE_TRAFFIC_PITCH_SPEED_LIMIT VERSION_DEFAULT
#endif

/* gradeLaneUse: new lane-straddle rule and allowances. */
#ifndef CHANGE_LANE_STRADDLE_RULE
#define CHANGE_LANE_STRADDLE_RULE VERSION_DEFAULT
#endif

/* Course menu: the unused trial-version dialog (data). */
#ifndef CHANGE_TRIAL_VERSION_DIALOG
#define CHANGE_TRIAL_VERSION_DIALOG VERSION_DEFAULT
#endif

#endif // _VERSION_H
