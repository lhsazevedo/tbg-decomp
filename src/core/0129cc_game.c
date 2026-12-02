/* @unit Game */
#include <shinobi.h>
#include <njdef.h>
#include "0129cc_game.h"
#include "0100bc_sound.h"
#include "014f54_sprite.h"
#include "015034_text.h"
#include "01fa78_hud.h" /* HudInstall_8c02018c, var_8c226434, var_8c226438 */
#include "01614c_replay_menu.h"
#include "028258_signal.h"
#include "0289ac_pedestrians.h" /* PedestriansInstallGroups_8c0296d6 */
#include "029868_route_arrows.h"
#include "029acc_scene_objects.h"
#include "02a9fc_message_box.h"
#include "024b4c_bus_camera.h"
#include "1ba1c8_globals.h"
#include "includes.h"
#include "serial_debug.h"
#include "version.h"
#include "014a9c_tasks.h"
#include "015ab8_title.h"
#include "scif.h"
#include "011120_asset_queues.h"
#include "013ae8_route.h"
#include "02b2f0_grading.h" /* GradeInstall_8c02c46a */
#include "020214_drive_cue.h" /* DriveCueInit_8c020528 */
#include "014b8c_backup.h"
#include "018644_file_select.h"
#include "01a148_option.h"
#include "01bb48_vm_game.h"
#include "01c980_profile_file.h"
#include "235ca0_nj_buffers.h"
#include "02171c_tile_stream.h"
#include "023310_bus_init.h"
#include "025870_cinematic.h"
#include "02d19c_passenger.h"
#include "021b9c_tile_draw.h" /* TileDrawInstall_8c0222dc */
#include "02c884_stop.h"
#include "016d2c_course_menu.h"
#include "01e27c_practice_menu.h"
#include "02239c_render_queue.h"
#include "022464_render.h"
#include "023468_input.h"
#include "028ce4_title.h"
#include "0475c4.h"
#include "049b60_coin.h"
#include "01594c_attract.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

#define RENDER_X        256
#define RENDER_Y        512

/* marks from var_markTexlist_8c1bc418 */
#define MARK_BASE          0x74
#define MARK_CONTINUE      0x75
#define MARK_RETIRE        0x7a
#define MARK_CONFIRM_YES   0x76
#define MARK_CONFIRM_NO    0x77

#define MARK_Z_ARROW       -1.09f
#define MARK_Z_BASE        -1.1f

/* the stick deflection that counts as a dpad press */
#define STICK_THRESHOLD    0x40

#define RETIRE_PHASE_IDLE      0
#define RETIRE_PHASE_CONFIRM   1
#define RETIRE_PHASE_FADING    2

#define CONFIRM_YES        0
#define CONFIRM_NO         1

/* Attract demo marks and phases */
#define MARK_DEMO          0x7b
#define MARK_DEMO_BLINK    0x7c

#define DEMO_END_PLAYING   0
#define DEMO_END_SKIPPED   1
#define DEMO_END_TIMED_OUT 2

#define DEMO_END_TIMEOUT   0x708 /* 1800 frames, 30s */

/* =================
 * Type Declarations
 * =================
 */

/* Task layout as seen by attractDemoTask_8c012d5a. */
typedef struct {
    TaskAction action;
    void *state;
    int phase_0x08;      /* DEMO_END_* */
    int counter_0x0c;    /* frames */
    int field_0x10;
    int field_0x14;
    void *queuedItem_0x18;
    int field_0x1c;
} AttractDemoTaskData;

/* ==========================
 * Non-initialized Globals
 * ==========================
 */

NJS_TEXMEMLIST var_tex_8c157af8[TEX_NUM];
STATIC NJS_FOG_TABLE var_fogTable_8c18aaf8;
STATIC NJS_TEXNAME var_renderTexname_8c18acf8[1];

STATIC int var_pauseSettle_8c18ad04;
STATIC int var_retirePhase_8c18ad08;
STATIC int var_confirmChoice_8c18ad0c;
STATIC int var_onRetire_8c18ad10;

STATIC int var_gdErr_8c18ad14;

/* ======================
 * Initialized Globals
 * ======================
 */

/* Offscreen render target for the mirror view. */
NJS_TEXLIST init_renderTexlist_8c03bf44 = {var_renderTexname_8c18acf8, 1};

/* Half-black full-screen quad behind the pause marks. */
STATIC NJS_POLYGON_VTX init_pauseDimQuad_8c03bf4c[4] = {
    {   0.0f,   0.0f, 0.8695652484893799f, ARGB(0x7f, 0x00, 0x00, 0x00) },
    {   0.0f, 480.0f, 0.8695652484893799f, ARGB(0x7f, 0x00, 0x00, 0x00) },
    { 640.0f,   0.0f, 0.8695652484893799f, ARGB(0x7f, 0x00, 0x00, 0x00) },
    { 640.0f, 480.0f, 0.8695652484893799f, ARGB(0x7f, 0x00, 0x00, 0x00) },
};

/* Nothing reads it, and it points at itself. Probably a library stub the
 * linker pulled in; kept so section D keeps its shape. */
STATIC int init_8c03bf8c[7];
STATIC int init_8c03bf8c[] = {
    0,
    (int) &"DUMMY",
    1,
    (int) &init_8c03bf8c,
    (int) &"",
    0,
    0,
};

/* A gdFsReqDrvStat request is in flight. */
STATIC int init_drvStatPending_8c03bfa8 = 0;

/* ==========
 * Functions
 * ==========
 */

#if !NAOMI_CHANGE_NO_PAUSE
/* CONTINUE / RETIRE, RETIRE guarded by a YES/NO confirm. Returns nonzero
 * while closed. */
STATIC int pauseUpdate_8c0129cc(void)
{
    int i;

    /* Start opens the menu -- so does losing the controller. A message box on
       screen blocks it. */
    if (!var_pauseActive_8c1bb8cc) {
        if (((var_peripheral_8c1ba358->press & PDD_DGT_ST) != 0 || var_activeCtrlType_8c157a70 == -1)
            && var_messageBoxActive_8c22847c == 0) {
            var_pauseActive_8c1bb8cc = TRUE;
            var_pauseSettle_8c18ad04 = 0;
            var_onRetire_8c18ad10 = 0;
            SndSetPaused_8c0107d2(1);
            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
            if (var_vibport_8c1ba354 != -1) {
                pdVibMxStop(var_vibport_8c1ba354);
            }
            LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: menu opened\n"))
        }
        return 1;
    } else {
        /* Only case 0 is live: nothing in the image ever stores a nonzero here. */
        switch (var_pauseSettle_8c18ad04) {
        case 0:
            RenderDrawFrame_8c022560();
            if ((var_peripheral_8c1ba358->press & PDD_DGT_ST) != 0) {
                var_pauseActive_8c1bb8cc = 0;
                SndSetPaused_8c0107d2(0);
                LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: menu closed (Start)\n"))
            } else if (var_onRetire_8c18ad10 == 0) {
                if ((var_peripheral_8c1ba358->press & PDD_DGT_TA) != 0) {
                    var_pauseActive_8c1bb8cc = 0;
                    SndSetPaused_8c0107d2(0);
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
                    LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: resumed (A)\n"))
                } else if ((var_peripheral_8c1ba358->press & PDD_DGT_KD) != 0
                    || var_peripheral_8c1ba358->y1 > STICK_THRESHOLD) {
                    var_onRetire_8c18ad10 = 1;
                    var_retirePhase_8c18ad08 = RETIRE_PHASE_IDLE;
                    var_confirmChoice_8c18ad0c = CONFIRM_NO;
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 3, 0);
                    LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: cursor -> RETIRE\n"))
                }
                SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_ARROW, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_CONTINUE);
            } else {
                switch (var_retirePhase_8c18ad08) {
                case RETIRE_PHASE_IDLE:
                    if ((var_peripheral_8c1ba358->press & PDD_DGT_TA) != 0) {
                        var_retirePhase_8c18ad08 = RETIRE_PHASE_CONFIRM;
                        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
                    } else if ((var_peripheral_8c1ba358->press & PDD_DGT_KU) != 0
                        || var_peripheral_8c1ba358->y1 < -STICK_THRESHOLD) {
                        var_onRetire_8c18ad10 = 0;
                        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 3, 0);
                        LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: cursor -> CONTINUE\n"))
                    }
                    SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_ARROW, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_RETIRE);
                    break;

                case RETIRE_PHASE_CONFIRM:
                    if ((var_peripheral_8c1ba358->press & PDD_DGT_TB) != 0) {
                        var_retirePhase_8c18ad08 = RETIRE_PHASE_IDLE;
                        SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_ARROW, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_RETIRE);
                        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 1, 0);
                    } else if (var_confirmChoice_8c18ad0c == CONFIRM_YES) {
                        /* No mark this frame. */
                        if ((var_peripheral_8c1ba358->press & PDD_DGT_TA) != 0) {
                            var_retirePhase_8c18ad08 = RETIRE_PHASE_FADING;
                            RenderStartFadeOut_8c022b60(10);
                            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
                            LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: retire committed, fading out\n"))
                            break;
                        } else if ((var_peripheral_8c1ba358->press & PDD_DGT_KR) != 0
                            || var_peripheral_8c1ba358->x1 > STICK_THRESHOLD) {
                            var_confirmChoice_8c18ad0c = CONFIRM_NO;
                            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 3, 0);
                            LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: confirm choice -> NO\n"))
                        }
                        SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_ARROW, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_CONFIRM_YES);
                    } else {
                        if ((var_peripheral_8c1ba358->press & PDD_DGT_TA) != 0) {
                            var_retirePhase_8c18ad08 = RETIRE_PHASE_IDLE;
                            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
                        } else if ((var_peripheral_8c1ba358->press & PDD_DGT_KL) != 0
                            || var_peripheral_8c1ba358->x1 < -STICK_THRESHOLD) {
                            var_confirmChoice_8c18ad0c = CONFIRM_YES;
                            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 3, 0);
                            LOG_DEBUG(("[PAUSE] pauseUpdate_8c0129cc: confirm choice -> YES\n"))
                        }
                        SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_ARROW, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_CONFIRM_NO);
                    }
                    break;

                case RETIRE_PHASE_FADING:
                    if (var_isFading_8c226568 == 0) {
                        var_runSucceeded_8c1bb8dc = 0;
                        var_runReportPending_8c1bb8b8 = 0;
                        var_runWasPractice_8c1bb8bc = 0;
                        ReplayMenuFreeSessionAssets_8c016182();
                        if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
                            for (i = 0; i < 5; i++) {
                                var_progress_8c1ba1cc.eventProgressFlags_0x04[i] = var_eventFlagsSnapshot_8c1ba2b8[i];
                                var_progress_8c1ba1cc.profileProgressFlags_0x18[i] = var_profileFlagsSnapshot_8c1ba2cc[i];
                            }
                            CourseMenuReturn_8c017ef2();
                            LOG_INFO(("[PAUSE] pauseUpdate_8c0129cc: retire complete, leaving drive (course menu)\n"))
                        } else {
                            var_menuState_8c1bc7a8.selected_0x38 = var_practiceLesson_8c22640c;
                            PracticeMenuReturn_8c01f21c();
                            LOG_INFO(("[PAUSE] pauseUpdate_8c0129cc: retire complete, leaving drive (practice)\n"))
                        }
                        return 0;
                    }
                    SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_ARROW, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_CONFIRM_YES);
                    njDrawPolygon(init_pauseDimQuad_8c03bf4c, 4, 1);
                    return 0;
                }
            }

            SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_BASE, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_BASE);
            njDrawPolygon(init_pauseDimQuad_8c03bf4c, 4, 1);
            return 0;

        case 1:
            if (++var_pauseSettle_8c18ad04 > 4) {
                var_runSucceeded_8c1bb8dc = 0;
                var_runReportPending_8c1bb8b8 = 0;
                var_runWasPractice_8c1bb8bc = 0;
                ReplayMenuFreeSessionAssets_8c016182();
                if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
                    CourseMenuReturn_8c017ef2();
                } else {
                    var_menuState_8c1bc7a8.selected_0x38 = var_practiceLesson_8c22640c;
                    PracticeMenuReturn_8c01f21c();
                }
            }
            break;
        }
    }
    return 0;
}
#endif

/* Root task of a normal drive. */
STATIC void pauseTask_8c012cbc()
{
    LOG_TRACE(("[PAUSE] pauseTask_8c012cbc\n"))

#if !NAOMI_CHANGE_NO_PAUSE
    if (var_resetRequested_8c157a78 != 0 && var_vmBusy_8c157a7c == 0
        && var_queuesAreInitialized_8c157a60 == 0) {
        ReplayMenuFreeSessionAssets_8c016182();
        TitleStart_8c015fd6(1);
        LOG_DEBUG(("[PAUSE] pauseTask_8c012cbc: reset requested, returning to title\n"))
        return;
    }

    if (pauseUpdate_8c0129cc() != 0)
#endif
    {
        RenderQueueReset_8c02239c();
        TaskRunGroup_8c014b42(var_tasks_8c1ba5e8);
        RenderDrawFrame_8c022560();
    }
}

/* Root task of VMU replay playback: no menu, Start only freezes the replay. */
STATIC void pauseToggleTask_8c012d06()
{
    LOG_TRACE(("[PAUSE] pauseToggleTask_8c012d06\n"))

#if !NAOMI_CHANGE_NO_PAUSE
    if (var_resetRequested_8c157a78 != 0 && var_vmBusy_8c157a7c == 0
        && var_queuesAreInitialized_8c157a60 == 0) {
        ReplayMenuFreeSessionAssets_8c016182();
        TitleStart_8c015fd6(1);
        LOG_DEBUG(("[PAUSE] pauseToggleTask_8c012d06: reset requested, returning to title\n"))
        return;
    }

    if ((var_peripheral_8c1ba358->press & PDD_DGT_ST) != 0) {
        var_pauseActive_8c1bb8cc ^= 1;
    }
#endif

    if (var_pauseActive_8c1bb8cc == 0) {
        RenderQueueReset_8c02239c();
        TaskRunGroup_8c014b42(var_tasks_8c1ba5e8);
    }

    RenderDrawFrameMainOnly_8c022910();
}

#if !NAOMI_CHANGE_ATTRACT_GUIDE
/* Root task of the attract demo. Back on the title, Start skips the FortyFive
 * logo; a timeout replays it. */
STATIC void attractDemoTask_8c012d5a(AttractDemoTaskData *task)
{
    LOG_TRACE(("[PAUSE] attractDemoTask_8c012d5a\n"))

    if (var_resetRequested_8c157a78 != 0 && var_vmBusy_8c157a7c == 0
        && var_queuesAreInitialized_8c157a60 == 0) {
        ReplayMenuFreeSessionAssets_8c016182();
        init_adxPlaying_8c03bd80 = 1;
        init_soundOk_8c03bd84 = 0;
        LOG_DEBUG(("[PAUSE] attractDemoTask_8c012d5a: reset requested\n"))
        return;
    }

    SndUpdateAdxVolFade_8c010a40();

    switch (task->phase_0x08) {
    case DEMO_END_PLAYING:
        if ((var_peripherals_8c1ba35c.press & PDD_DGT_ST) != 0) {
            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
            task->phase_0x08 = DEMO_END_SKIPPED;
            LOG_DEBUG(("[PAUSE] attractDemoTask_8c012d5a: demo skipped (Start), fading out\n"))
            SND_FADE_OUT_ADX();
            RenderStartFadeOut_8c022b60(0x1e);
        } else if (++task->counter_0x0c > DEMO_END_TIMEOUT) {
            task->phase_0x08 = DEMO_END_TIMED_OUT;
            LOG_DEBUG(("[PAUSE] attractDemoTask_8c012d5a: demo timed out, fading out\n"))
            SND_FADE_OUT_ADX();
            RenderStartFadeOut_8c022b60(0x1e);
        }
        break;

    case DEMO_END_SKIPPED:
        if (var_isFading_8c226568 == 0) {
            if (init_adxPlaying_8c03bd80 == 0) {
                ReplayMenuFreeSessionAssets_8c016182();
                TitleStart_8c015fd6(1);
                LOG_INFO(("[PAUSE] attractDemoTask_8c012d5a: demo skipped, returning to title\n"))
            }
            return;
        }
        task->counter_0x0c++;
        break;

    case DEMO_END_TIMED_OUT:
        if (var_isFading_8c226568 == 0) {
            if (init_adxPlaying_8c03bd80 == 0) {
                ReplayMenuFreeSessionAssets_8c016182();
                TitleStart_8c015fd6(0);
                LOG_INFO(("[PAUSE] attractDemoTask_8c012d5a: demo timed out, returning to title\n"))
            }
            return;
        }
        task->counter_0x0c++;
        break;
    }

    RenderQueueReset_8c02239c();
    TaskRunGroup_8c014b42(var_tasks_8c1ba5e8);
    RenderDrawFrameMainOnly_8c022910();
    SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_BASE, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_DEMO);
    if ((task->counter_0x0c & 0x18) != 0) {
        SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_BASE, (ResourceGroup *)&var_markTexlist_8c1bc418, MARK_DEMO_BLINK);
    }
}
#endif

void GameSoftResetTask_8c012f44()
{
    if ((var_resetRequested_8c157a78 != 0) && (var_vmBusy_8c157a7c == 0)) {
        SndStopAdx_8c010ca6(0);
        sdMidiStopAll();
        if (var_vibport_8c1ba354 != -1) {
            pdVibMxStop(var_vibport_8c1ba354);
        }
        ReplayMenuFreeSessionAssets_8c016182();
        /* Already on the title: quit instead, by arming the pair
         * GameMain_8c01392e reads as "return -1". */
        if (var_titleActive_8c1bb8c4 != 0) {
            init_adxPlaying_8c03bd80 = 1;
            init_soundOk_8c03bd84 = 0;
        } else {
            TitleStart_8c015fd6(1);
        }
    }
}

/* Drops the view a run starts in (MIRROR_DOOR, arrival overlay up) once the
 * doors shut or the bus pulls away. */
STATIC void runStartViewTask_8c012f9c(Task *task, void* state) {
    Bool omeStart;

    if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE && var_route_8c18ad1c == ROUTE_OME && var_currentSegment_8c228708 == 0) {
        omeStart = TRUE;
    } else {
        omeStart = FALSE;
    }

    if (var_busState_8c1bb9d0.base.speed_0x27c == 0) {
        switch (task->field_0x08) {
            case 0:
                if (var_busState_8c1bb9d0.doorState_0x3c0 == 0) {
                    var_viewLayout_8c22655c = 0;
#if NAOMI_CHANGE_RELINE_BUS
                    /* A reline start ends the reline. */
                    if (omeStart == FALSE && var_relining_8c1d8d1c == 0) {
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_RIGHT;
                    } else {
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                        var_relining_8c1d8d1c = 0;
                    }
#else
                    if (omeStart == FALSE) {
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_RIGHT;
                    } else {
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                    }
#endif

                    task->field_0x08 = 1;
                } else {
                    if (var_busState_8c1bb9d0.base.mirror_0x268 != MIRROR_DOOR) {
                        var_viewLayout_8c22655c = 0;
                        TaskUninstall_8c014b66(task);
                    }
                }
                break;

            case 1:
            default:
                break;
        }
    } else {
        var_viewLayout_8c22655c = 0;
        if (omeStart == FALSE) {
            var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
        }

        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;

        TaskUninstall_8c014b66(task);
    }

    njControl3D(0);
}

void GameEnterDrive_8c01306e(void)
{
    Task *installed_task;
    void* installed_state;

    njInitMatrix(var_matrix_8c2f8ca0, 16, 0);
    njSetBackColor(0,0,0);
    njSetFogColor(ARGB(
        var_viewParams_8c18ad28->fogAlpha_0x0b,
        var_viewParams_8c18ad28->fogRed_0x0a,
        var_viewParams_8c18ad28->fogGreen_0x09,
        var_viewParams_8c18ad28->fogBlue_0x08
    ));

    njGenerateFogTable3(var_fogTable_8c18aaf8, var_viewParams_8c18ad28->fogN_0x0c, var_viewParams_8c18ad28->fogF_0x10);
    njFogEnable();
    njSetCheapShadowMode(0x80);
    njSetFogTable(var_fogTable_8c18aaf8);

    TaskInitGroup_8c014a9c(var_tasks_8c1ba5e8, 0x10);
    TaskInitGroup_8c014a9c(var_tasks_8c1ba808, 0x20);
    TaskInitGroup_8c014a9c(var_tasks_8c1bac28, 0x40);
    TaskInitGroup_8c014a9c(var_tasks_8c1bb448, 0x20);

    njRandomSeed(var_seed_8c157a64);
    AsqSetSeedA_8c012160(var_seed_8c157a64);
    AsqSetSeedB_8c0121a2(var_seed_8c157a64);

    InputInstall_8c0128cc(1);

    if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
        TaskInstall_8c014ae8(var_tasks_8c1ba3c8, &pauseTask_8c012cbc, &installed_task, &installed_state, 0);
        TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &ReplayMenuDemoRecordTask_8c01677e, &installed_task, &installed_state, 0);
    } else {
#if NAOMI_CHANGE_ATTRACT_GUIDE
        if (var_isAttractDemo_8c1bb8d4 == 0) {
            TaskInstall_8c014ae8(var_tasks_8c1ba3c8, &pauseToggleTask_8c012d06, &installed_task, &installed_state, 0);
            TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &ReplayMenuDemoPlayTask_8c016bf4, &installed_task, &installed_state, 0);
            CinematicStartTour_8c025af4();
        } else {
            AttractInstallGuide_8c028bd0();
        }
#else
        if (var_isAttractDemo_8c1bb8d4 == 0) {
            TaskInstall_8c014ae8(var_tasks_8c1ba3c8, &pauseToggleTask_8c012d06, &installed_task, &installed_state, 0);
        } else {
            TaskInstall_8c014ae8(var_tasks_8c1ba3c8, &attractDemoTask_8c012d5a, &installed_task, &installed_state, 0);
            installed_task->field_0x08 = 0;
            installed_task->field_0x0c = (void*) 0;
        }
        TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &ReplayMenuDemoPlayTask_8c016bf4, &installed_task, &installed_state, 0);
        CinematicStartTour_8c025af4();
#endif
    }

    var_pauseActive_8c1bb8cc = 0;
    var_messageBoxActive_8c22847c = 0;

    BusInitStart_8c023610();
    SignalInit_8c02845a();

    if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
        RouteArrowsInstall_8c029920();
    }

    PedestriansInstallGroups_8c0296d6();
    TrafficInit_8c02769e();
    TileDrawInstall_8c0222dc();
    SceneObjectsInstall_8c02a6ac();
    GradeInstall_8c02c46a();
    HudInstall_8c02018c();
    PassengerStopSceneInit_8c02d968();
    DriveCueInit_8c020528();
    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &runStartViewTask_8c012f9c, &installed_task, &installed_state, 0);
    installed_task->field_0x08 = 0;
    RenderStartRunFade_8c0228a2();
#if NAOMI_CHANGE_RELINE_BUS
    if (var_relining_8c1d8d1c != 0) {
        GradeRestoreReline_8c044042();
    }
#endif
#if NAOMI_CHANGE_HUD_OVERLAY
    if (var_currentSegment_8c228708 == 0 && var_currentCourseConfig_8c18ad18->timeOfDay_0x04 == TIME_OF_DAY_DAY
        && var_isAttractDemo_8c1bb8d4 == 0) {
        HudInstallOverlay_8c036d0e(var_route_8c18ad1c);
    }
#endif
}

void GameStartSelectedCourse_8c01328c() {
    Task *installed_task;
    void* installed_state;
  
    if (var_playMode_8c1bb8d0 == PLAY_MODE_NORMAL) {
        var_currentCourse_8c1bb868.courseId_0x00 = var_replayMenuCourseSel_8c1bc824->courseId_0x00;
        var_startStopIndex_8c228704 = var_replayMenuCourseSel_8c1bc824->startStopIndex_0x04;
        var_driveMode_8c1bb8c8 = var_replayMenuCourseSel_8c1bc824->driveMode_0x08;
        var_seed_8c157a64 = AsqGetRandomA_8c012166();
    } else {
#if REV_A_FIX_START_STOP_INDEX_RESET
        var_startStopIndex_8c228704 = 0;
#endif
        if ((var_playMode_8c1bb8d0 == PLAY_MODE_DEMO) && (var_isAttractDemo_8c1bb8d4 != 0)) {
            var_demoShotId_8c227dd4 = init_demoFirstShot_8c0460b0[var_currentCourse_8c1bb868.courseId_0x00 - 0x26];
            FileSelectResetNewGame_8c01895e();
        } else {
            var_demoShotId_8c227dd4 = 0;
        }
    }

    njRandomSeed(var_seed_8c157a64);
    AsqSetSeedA_8c012160(var_seed_8c157a64);
    AsqSetSeedB_8c0121a2(var_seed_8c157a64);
    AsqApplyButtonConfig_8c0121e8();
    var_savedCameraMode_8c227da0 = var_progress_8c1ba1cc.defaultView_0xc6;
    var_savedCameraCueState_8c227da8 = 0;

    RouteInstallLoad_8c0144fc();
}

void GameStartCourse_8c013310(int courseId) {
    Task *installed_task;
    void* installed_state;
  
    if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
        var_currentCourse_8c1bb868.courseId_0x00 = courseId;
        var_startStopIndex_8c228704 = 0;
#if NAOMI_CHANGE_COURSE_START_MANUAL_DRIVE
        var_driveMode_8c1bb8c8 = 0;
#else
        var_driveMode_8c1bb8c8 = var_progress_8c1ba1cc.driveMode_0xc5;
#endif
        var_seed_8c157a64 = AsqGetRandomA_8c012166();
    } else if (var_playMode_8c1bb8d0 == PLAY_MODE_DEMO && var_isAttractDemo_8c1bb8d4 != 0) {
        var_demoShotId_8c227dd4 = init_demoFirstShot_8c0460b0[var_currentCourse_8c1bb868.courseId_0x00 - 0x26];
    } else {
        var_demoShotId_8c227dd4 = 0;
    }

    njRandomSeed(var_seed_8c157a64);
    AsqSetSeedA_8c012160(var_seed_8c157a64);
    AsqSetSeedB_8c0121a2(var_seed_8c157a64);
    AsqApplyButtonConfig_8c0121e8();
    var_savedCameraMode_8c227da0 = var_progress_8c1ba1cc.defaultView_0xc6;
    var_savedCameraCueState_8c227da8 = 0;

    RouteInstallLoad_8c0144fc();
}

/* Waits for GameInit_8c0134ec's asset load, loads the sound driver, then
 * hands over to the title. */
STATIC void bootTask_8c013388(Task *task, void *state) {
    switch (task->field_0x08) {
        case 0: {
            if (RouteGetLatch_8c01432a() != 0) {
                task->field_0x08++;
                var_fuuLastFrame_8c1bc450 = (Float) var_fuuNjm_8c1bc448->nbFrame - 1;

#if NAOMI_CHANGE_SOUND_LOADS_OWN_FILES
                /* Nothing more to load: hand over now. */
#if NAOMI_CHANGE_TITLE_ROM_TEXTURE
                TitleLoadPromptTexture_8c02b8a4();
#endif
                TaskUninstall_8c014b66(task);
                SndInit_8c010e18("\\SOUND");
                var_lcdAnimActive_8c2260a8 = 1;
                TitleStart_8c015fd6(0);
#else
                AsqResetQueues_8c011f6c();
                AsqRequestDat_8c011182("\\SOUND", "manatee.drv", &var_sndDrvData_8c0fcd48);
                AsqRequestDat_8c011182("\\SOUND", "bus.mlt", &var_sndBankData_8c0fcd4c);
                RouteClearLatch_8c014322();
                AsqProcessQueues_8c011fe0(&AsqNop_8c011120, 0, 0, 0, &RouteSetLatch_8c014330);
#endif
            }
            break;
        }
        case 1: {
            if (RouteGetLatch_8c01432a() != 0) {
                AsqFreeQueues_8c011f7e();
                TaskUninstall_8c014b66(task);
                SndInit_8c010e18("\\SOUND");
                var_lcdAnimActive_8c2260a8 = 1;
#ifdef DEBUG_MENU
                /* The debug menu, compiled out of retail. Course entries
                 * work; *_EVENT / REPLAY / VISUAL_MEMORY hang on the loading
                 * screen. */
                ReplayMenuOpen_8c01673a(0);
#else
                TitleStart_8c015fd6(0);
#endif
            }
            break;
        }
        default:
            break;
    }
}

STATIC void usrGdErrFunc_8c0134d6(void *obj, Sint32 errcode) {
  if (errcode == GDD_ERR_TRAYOPEND || errcode == GDD_ERR_UNITATTENT) {
    var_gdErr_8c18ad14 = 1;
  }
}

void GameInit_8c0134ec() {
    NJS_TEXINFO info;
    Task *installed_task;
    void *installed_state;

#ifdef SERIAL_DEBUG
    scif_init(57600);
#endif

#if NAOMI_CHANGE_ARCADE_IO
    CabinetInit_8c024e8e();
#endif

#if NAOMI_CHANGE_GRAPHICS_MEMORY
    njSetTextureMemorySize(0x2c0000);
#else
    njSetTextureMemorySize(0x100000);
#endif

    if (syCblCheckCable() == SYE_CBL_CABLE_VGA) {
        SbInitSystem_8c0149b0(NJD_RESOLUTION_VGA, NJD_FRAMEBUFFER_MODE_RGB565, 2);
    } else {
        SbInitSystem_8c0149b0(NJD_RESOLUTION_640x480_NTSCNI, NJD_FRAMEBUFFER_MODE_RGB565, 2);
        njSetAspect(1, 0.91);
    }

    njInitMatrix(var_matrix_8c2f8ca0, 16, 0);
    njInit3D(var_vbuf_8c255ca0, 2048);
#if NAOMI_CHANGE_GRAPHICS_MEMORY
    njInitVertexBuffer(960000, 320000, 320000, 480000, 30000);
#else
    njInitVertexBuffer(800000, 320000, 320000, 320000, 20000);
#endif
    njInitTextureBuffer(var_texbuf_8c277ca0, TEX_BUFSIZE);
    njInitTexture(var_tex_8c157af8, TEX_NUM);
    njInitCacheTextureBuffer(var_cachebuf_8c235ca0, CACHE_BUFSIZE);
    njInitShape(var_shapebuf_8c2f84a0);
    syRtcInit();

#ifdef DEBUG_MENU
    /* Retail never inits njPrint. */
    njInitPrint(NULL, 0, 0);
#endif

    if ((var_soundMode_8c226070 = SndGetSoundMode_8c010924()) >= 0) {
        SndSetSoundMode_8c0108c0(var_soundMode_8c226070);
    } else {
        SndSetSoundMode_8c0108c0(SYD_CFG_STEREO);
    }

#if NAOMI_CHANGE_CABINET_VIB_PLAYER
    CabinetVibReset_8c0243a2();
#else
    VibClear_8c010fbe();
#endif
    BupInit_8c014b8c();
#if NAOMI_CHANGE_INIT_PRINT
    njInitPrint(NULL, 0x80, 0);
    njPrintSize(16);
#endif

    njSetTextureInfo(&info, (Uint16 *) var_texbuf_8c277ca0, NJD_TEXFMT_STRIDE | NJD_TEXFMT_RGB_565, RENDER_X, RENDER_Y);

    njSetTextureName(&var_renderTexname_8c18acf8[0], &info, 999, NJD_TEXATTR_TYPE_MEMORY|NJD_TEXATTR_GLOBALINDEX);
    njSetRenderWidth(256);
    njLoadTexture(&init_renderTexlist_8c03bf44);

    TaskInitGroup_8c014a9c(var_tasks_8c1ba3c8, 0x10);
    TaskInitGroup_8c014a9c(var_tasks_8c1ba5e8, 0x10);
    TaskInitGroup_8c014a9c(var_tasks_8c1ba808, 0x20);
    TaskInitGroup_8c014a9c(var_tasks_8c1bac28, 0x40);
    TaskInitGroup_8c014a9c(var_tasks_8c1bb448, 0x20);

    var_currentCourse_8c1bb868.atariBus_0x04 = (void *) -1;

    RouteClearModelSlots_8c013bbc(var_routeModelSlots_8c1bbddc, 0x20);
    RouteClearModelSlots_8c013bbc(var_pedestrianAssets_8c1bbfdc, 0x41);

    var_routeModels_8c1bc3ec = (LoadedModel *) -1;
    var_segmentModels_8c1bc3f0 = (LoadedModel *) -1;
    var_trafficModels_8c1bc3f4 = (LoadedModel *) -1;

    TileStreamClearSlots_8c02171c();
    SceneObjectsClearAssetRequestTable_8c029acc();
    MessageBoxClearAssets_8c02aa28();

    var_messageTextBoxes_8c1bc404[0] = (TextBox *) -1;
#if !REV_A_CHANGE_GAME_INIT_SKIP_UNUSED_VARS
    var_8c226434 = (void *) -1;
    var_8c226438 = (void *) -1;
#endif
    var_pedGroupCount_8c228234 = -1;
    var_trafficSignalTasks_8c227e20 = (void *) -1;
    var_trafficSignalFrames_8c227e24 = (void *) -1;
    var_stopTaskGroup_8c2288f8 = (void *) -1;
    var_interiorTexlist_8c1bc438 = (NJS_TEXLIST *) -1;
    var_menuState_8c1bc7a8.resourceGroupA_0x00.tlist_0x00 = (void*) -1;
    var_menuState_8c1bc7a8.resourceGroupB_0x0c.tlist_0x00 = (void*) -1;
    var_resourceGroup_8c2263a8.tlist_0x00 = (void *) -1;
    var_saveBuf_8c1ba2e0 = (void *) -1;
    var_backupFileImageBuf_8c1ba348 = (void *) -1;
    var_vmuIconFileBuf_8c1ba344 = (void *) -1;
    var_currentSysResGroupInfo_8c225fb0 = (void *) -1;
    var_demoBuf_8c1ba3c4 = (void *) -1;
    var_vmGameBuf_8c1bc454 = (void *) -1;
    var_selectedVm_8c1ba34c = -1;

    var_titleActive_8c1bb8c4 = 0;

    /* Past the end of init_demos_8c044154, so the first
     * AttractStart_8c0159ac wraps to demo 0. */
    var_demoIndex_8c1bb8d8 = 100;
    var_loadScreenActive_8c157a6c = 0;

    VmGameResetLcdAnims_8c01c8dc();
    FileSelectResetOptionDefaults_8c0189d2();
    njSetBorderColor(0);
    VmGameSetLcdAnim_8c01c8fc(3);
    VmGameUpdateLcd_8c01c910();

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, &bootTask_8c013388, &installed_task, &installed_state, 0);
    installed_task->field_0x08 = 0;

#if NAOMI_CHANGE_BOOT_ASSETS
    AsqInitQueues_8c011f36(19, 8, 1, 9);
#else
    AsqInitQueues_8c011f36(16, 8, 0, 8);
#endif
    AsqResetQueues_8c011f6c();

    AsqRequestDat_8c011182("\\SYSTEM", "mark_parts.dat", &var_markPartsDat_8c1bc41c);
    AsqRequestDat_8c011182("\\SYSTEM", "mark.dat", &var_markDat_8c1bc420);
    AsqRequestDat_8c011182("\\SYSTEM", "busstop_parts.dat", &var_busstopPartsDat_8c1bc428);
    AsqRequestDat_8c011182("\\SYSTEM", "busstop.dat", &var_busstopDat_8c1bc42c);

#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    AsqRequestPvm_8c011ac0("\\SYSTEM", "loading.pvm", &var_loadingResourceGroup_8c1bc3f8.tlist_0x00, 1, 0x80000000);
    AsqRequestDat_8c011182("\\SYSTEM", "load_parts.dat", &var_loadingResourceGroup_8c1bc3f8.tanim_0x04);
    AsqRequestDat_8c011182("\\SYSTEM", "loading.dat", &var_loadingResourceGroup_8c1bc3f8.contents_0x08);
#endif

    AsqRequestDat_8c011182("\\SYSTEM", "bus_font.fff", &var_busFont_8c1ba1c8);
    AsqRequestDat_8c011182("\\SYSTEM", "vm_bus.lcd", &var_lcdAnimBus_8c2260ac);
    AsqRequestDat_8c011182("\\SYSTEM", "vm_danger.lcd", &var_lcdAnimDanger_8c2260b8);
    AsqRequestDat_8c011182("\\SYSTEM", "now_loading.lcd", &var_lcdAnimLoading_8c2260c4);

    AsqRequestPvm_8c011ac0("\\SYSTEM", "fuu.pvm", &var_fuuTexlist_8c1bc440, 1, 0);
    AsqRequestNj_8c011492("\\SYSTEM", "fuu.njd", &var_fuuNj_8c1bc444, 0);
    AsqRequestNj_8c011492("\\SYSTEM", "fuu.njm", &var_fuuNjm_8c1bc448, 0);

#if NAOMI_CHANGE_BOOT_ASSETS
    AsqRequestNj_8c011492("\\COMMON","3s_bus_m2.njm", &var_busDoorMotion_8c1bc410, 0);
    AsqRequestNj_8c011492("\\COMMON","3s_bus_m2.njs", &var_busDoorShape_8c1bc414, 0);

    AsqRequestDat_8c011182("\\SYSTEM", "warning_parts.dat", &var_8c1d8d8c.tanim_0x04);
    AsqRequestDat_8c011182("\\SYSTEM", "warning.dat", &var_8c1d8d8c.contents_0x08);
    AsqRequestPvm_8c011ac0("\\SYSTEM", "warning.pvm", &var_8c1d8d8c.tlist_0x00, 1, 0);
#else
    AsqRequestNj_8c011492("\\SD_COMMON","3s_bus_m2.njm", &var_busDoorMotion_8c1bc410, 0);
    AsqRequestNj_8c011492("\\SD_COMMON","3s_bus_m2.njs", &var_busDoorShape_8c1bc414, 0);
#endif
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    RouteRequestLoadingScreen_8c026b54();
#endif
#if NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT
    CourseMenuRequestCommonResources_8c01852c();
#endif

    RouteClearLatch_8c014322();
    AsqProcessQueues_8c011fe0(&AsqNop_8c011120, 0, 0, 0, &RouteSetLatch_8c014330);
    var_gdErr_8c18ad14 = 0;
    gdFsEntryErrFuncAll(&usrGdErrFunc_8c0134d6, (void *) 0);
#if NAOMI_CHANGE_ARCADE_IO
    CabinetStart_8c024e4c();
#endif
#if NAOMI_CHANGE_ATTRACT_GUIDE
    AttractClearBusCamera_8c0281ba();
#endif
#if NAOMI_CHANGE_COURSE_VARIANTS
    TitleResetCourseVariants_8c02a2ce();
#endif
#if NAOMI_CHANGE_BOOT_RANDOM_SEED
    njRandomSeed(nlaGetTotalTime());
#endif
#if NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS
    var_checksumFailed_8c173cac = 0;
    var_8c173cb4 = NULL;
#endif
}

int GameMain_8c01392e(void) {
    Sint32 stat;
#if NAOMI_CHANGE_ARCADE_IO
    /* Unused: the frame NAOMI's GameMain reserves (removed debug code?). */
    char unused[0xe0];

    nlaVblankFunction();
    CabinetReadSwitches_8c024dd4();
#endif
#if NAOMI_CHANGE_COIN_CREDITS
    if (var_midiHandles_8c0fcd28[0] != NULL) {
        CabinetUpdateCredits_8c024ba0();
    }
#endif
#if NAOMI_CHANGE_ARCADE_IO
    CabinetCheckLink_8c023d52();
    CabinetSendOutputs_8c0245a0();
    nlaUpdateSystemBackup();
#endif

    if (init_adxPlaying_8c03bd80 != 0) {
        if (init_soundOk_8c03bd84 != 0) {
            TaskRunGroup_8c014b42(var_tasks_8c1ba3c8);
#if NAOMI_CHANGE_MOTOR_STATUS
            if (CabinetGetMotorType_8c0249b2() < 3) {
                CabinetMotorUpdate_8c023d34();
            }
#endif
            return 0;
        }

        if (var_vibport_8c1ba354 != -1) {
            pdVibMxStop(var_vibport_8c1ba354);
        }

        return -1;
    } else if (var_queuesAreInitialized_8c157a60 == 0) {
        if (init_drvStatPending_8c03bfa8 == 0) {
            if (!gdFsReqDrvStat()) {
                init_drvStatPending_8c03bfa8 = 1;
            }
        } else {
            if (gdFsGetStat(gdFsGetSysHn()) != GDD_STAT_BUSY) {
                init_drvStatPending_8c03bfa8 = 0;
            }
        }
    }

    if (gdFsGetDrvStat() == GDD_DRVSTAT_OPEN) {
        if (var_vibport_8c1ba354 != -1) {
            pdVibMxStop(var_vibport_8c1ba354);
        }

        return -1;
    }

    stat = gdFsGetDrvStat();
    if ((stat == GDD_DRVSTAT_OPEN) || (stat == GDD_DRVSTAT_BUSY)) {
        gdFsReqDrvStat();
    }

    if (var_gdErr_8c18ad14 != 0) {
        if (var_vibport_8c1ba354 != -1) {
            pdVibMxStop(var_vibport_8c1ba354);
        }

        return -1;
    };

    TaskRunGroup_8c014b42(var_tasks_8c1ba3c8);
#if NAOMI_CHANGE_MOTOR_STATUS
    if (CabinetGetMotorType_8c0249b2() < 3) {
        CabinetMotorUpdate_8c023d34();
    }
#endif
    return 0;
}

void GameExit_8c0139d4(void) {
  njExitTexture();
  SbExitSystem_8c014a24();
  syBtExit();
}
