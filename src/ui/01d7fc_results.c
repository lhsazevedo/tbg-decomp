/* @unit Results */
#include <shinobi.h>

#include "01d7fc_results.h"
#include "0100bc_sound.h"
#include "011120_asset_queues.h"
#include "012324_input.h"
#include "0129cc_game.h"
#include "013ae8_route.h"
#include "014b8c_backup.h"
#include "014f54_sprite.h"
#include "01614c_replay_menu.h"
#include "015ab8_title.h"
#include "028ce4_title.h"
#include "016c58_prompt.h"
#include "016d2c_course_menu.h"
#include "018644_file_select.h"
#include "0193c8_vm_select.h"
#include "01b19c_system_menu.h"
#include "01bb48_vm_game.h"
#include "01f3c0_ending.h"
#include "02a9fc_message_box.h"
#include "02b2f0_grading.h"
#include "022464_render.h"
#include "014a9c_tasks.h"
#include "1ba1c8_globals.h"
#include "includes.h" /* STATIC */
#include "serial_debug.h"
#include "strings.h"
#include "version.h"

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC int var_scoreFinishBonus_8c2263ec; /* BONUS "finish" row; passed runs only */
STATIC int var_scoreFirstRunBonus_8c2263f0; /* BONUS "first run" row */
STATIC int var_scoreDriverPointsBonus_8c2263f4;
STATIC int var_scoreBadgeBonus_8c2263f8;
STATIC int var_scorePassengerBonus_8c2263fc;
STATIC int var_scoreEventBonus_8c226400;
STATIC int var_scoreTotal_8c226404;
STATIC int var_runFailed_8c226408;

#if NAOMI_CHANGE_ARCADE_RUN_END_SCREEN
typedef struct {
    int phase_0x00;
    int timer_0x04;
} RunEndScreenState;

STATIC RunEndScreenState var_runEndScreen_8c242d6c;
#endif

/* ====================
 * Initialized Globals
 * ====================
 */

/* Indexed by route * 3 + time of day. */
STATIC Uint16 init_finishBonusTable_8c0451a0[10] = {
    240, 320, 340, 200, 280, 300, 200, 220, 260, 0,
};

#if NAOMI_CHANGE_ARCADE_RUN_END_SCREEN
STATIC void runEndScreenHold_8c0344f2(Task *task, void *state);
STATIC void runEndScreenExit_8c0344ba(Task *task, void *state);

/* By var_runEndScreen_8c242d6c.phase_0x00. */
STATIC TaskAction init_runEndScreenPhases_8c0630f8[] = {
    runEndScreenHold_8c0344f2,
    runEndScreenExit_8c0344ba,
    0,
};
#endif

/* ====================
 * Functions
 * ====================
 */

STATIC void drawScoreDigits_8c01d7fc(float y, int value)
{
    float x = 464.0f;
    int digit;

    do {
        digit = value % 10;
        SpriteDraw_8c014f54(x, y, -3.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, digit + 0x1f);
        value /= 10;
        x -= 18.0f;
    } while (value != 0);
}

STATIC void drawPrompt_8c01d864(void)
{
    SpriteDraw_8c014f54(224.0f, 300.0f, -5.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, var_menuState_8c1bc7a8.selected_0x38 + 2);

    if (MessageBoxDrawText_8c02af1c(0xff) == 0) {
        return;
    }

    SpriteDraw_8c014f54(0.0f, 0.0f, -4.3f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 1);
}

STATIC void resultsTask_8c01d8e0(void)
{
    int vmuStatus;

    switch (var_menuState_8c1bc7a8.state_0x18) {
    case 0:
        if (var_selectedVm_8c1ba34c != -1) {
            VmSelectUpdateStatus_8c01967c(var_selectedVm_8c1ba34c, init_saveNames_8c044d50[var_saveSlot_8c1ba350], 3);
        }
        if (RouteGetLatch_8c01432a() != 0) {
            return;
        }
        AsqFreeQueues_8c011f7e();
        if (var_runFailed_8c226408 == 0) {
            var_menuState_8c1bc7a8.state_0x18 = 1;
            SndMidiResetFxAndPlay_8c010846(0, var_runSucceeded_8c1bb8dc != 0 ? 5 : 6);
            RenderStartFadeIn_8c022a9c(10);
            return;
        } else {
            /* A failed run has no score: straight into the save flow. */
            var_isFading_8c226568 = 0;
            var_menuState_8c1bc7a8.selected_0x38 = 0;
        }
        goto saveFlow;

    case 1:
        if (var_isFading_8c226568 == 0) {
            var_menuState_8c1bc7a8.state_0x18 = 2;
            var_menuState_8c1bc7a8.counter_0x64 = 0;
            var_menuState_8c1bc7a8.timer_0x68 = 0;
        }
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0x1b);
        break;

    case 2:
        if (++var_menuState_8c1bc7a8.timer_0x68 > 10) {
            var_menuState_8c1bc7a8.counter_0x64++;
            var_menuState_8c1bc7a8.timer_0x68 = 0;
            sdMidiPlay(var_midiHandles_8c0fcd28[4], 1, 6, 0);
        }
        switch (var_menuState_8c1bc7a8.counter_0x64) {
        case 7:
            switch (var_award_8c1bb8f8) {
            case AWARD_TIER_GOLD:
                SndMidiResetFxAndPlay_8c010846(5, 2);
                break;
            case AWARD_TIER_SILVER:
                SndMidiResetFxAndPlay_8c010846(5, 3);
                break;
            case AWARD_TIER_BRONZE:
                SndMidiResetFxAndPlay_8c010846(5, 4);
                break;
            }
            var_menuState_8c1bc7a8.state_0x18 = 3;
            drawScoreDigits_8c01d7fc(312.0f, var_scoreTotal_8c226404);
            /* fallthrough */
        case 6:
            drawScoreDigits_8c01d7fc(266.0f, var_scoreEventBonus_8c226400);
            /* fallthrough */
        case 5:
            drawScoreDigits_8c01d7fc(232.0f, var_scorePassengerBonus_8c2263fc);
            /* fallthrough */
        case 4:
            drawScoreDigits_8c01d7fc(198.0f, var_scoreBadgeBonus_8c2263f8);
            /* fallthrough */
        case 3:
            drawScoreDigits_8c01d7fc(164.0f, var_scoreDriverPointsBonus_8c2263f4);
            /* fallthrough */
        case 2:
            drawScoreDigits_8c01d7fc(130.0f, var_scoreFirstRunBonus_8c2263f0);
            /* fallthrough */
        case 1:
            drawScoreDigits_8c01d7fc(96.0f, var_scoreFinishBonus_8c2263ec);
            /* fallthrough */
        case 0:
            break;
        }
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0x1b);
        break;

    case 3:
        if (var_peripherals_8c1ba35c.press & PDD_DGT_TA) {
            /* Nothing to save: no VM picked, free run, or the last day done. */
            if (var_selectedVm_8c1ba34c != -1 && var_gameMode_8c1bb8fc == 0 &&
                var_progress_8c1ba1cc.days_0x00 <= 0x1e) {
                var_menuState_8c1bc7a8.state_0x18 = 4;
            } else {
                var_menuState_8c1bc7a8.state_0x18 = 0xd;
            }
            RenderStartFadeOut_8c022b60(10);
        }
        drawScoreDigits_8c01d7fc(312.0f, var_scoreTotal_8c226404);
        drawScoreDigits_8c01d7fc(266.0f, var_scoreEventBonus_8c226400);
        drawScoreDigits_8c01d7fc(232.0f, var_scorePassengerBonus_8c2263fc);
        drawScoreDigits_8c01d7fc(198.0f, var_scoreBadgeBonus_8c2263f8);
        drawScoreDigits_8c01d7fc(164.0f, var_scoreDriverPointsBonus_8c2263f4);
        drawScoreDigits_8c01d7fc(130.0f, var_scoreFirstRunBonus_8c2263f0);
        drawScoreDigits_8c01d7fc(96.0f, var_scoreFinishBonus_8c2263ec);
        if (var_award_8c1bb8f8) {
            SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0x1f - var_award_8c1bb8f8);
        }
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0x1b);
        break;

    case 4:
    saveFlow:
        VmSelectUpdateStatus_8c01967c(var_selectedVm_8c1ba34c, init_saveNames_8c044d50[var_saveSlot_8c1ba350], 3);
        vmuStatus = var_vmuStatus_8c226048[var_selectedVm_8c1ba34c];
        if (var_isFading_8c226568 == 0) {
            /* Cached status; state 5 falls back here when it changes. */
            var_menuState_8c1bc7a8.selectedVmuSlot_0x6c = vmuStatus;
            switch (vmuStatus) {
            case VMU_STATUS_SAVING_POSSIBLE:
                MessageBoxSetText_8c02aefc(MSG_CONFIRM_CREATE_FILE);
                var_menuState_8c1bc7a8.state_0x18 = 8;
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
                break;
            case VMU_STATUS_SAVE_EXISTS_NO_SPACE:
            case VMU_STATUS_SAVE_EXISTS:
                MessageBoxSetText_8c02aefc(MSG_CONFIRM_OVERWRITE);
                var_menuState_8c1bc7a8.state_0x18 = 8;
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
                break;
            case VMU_STATUS_NOT_ENOUGH_SPACE:
                MessageBoxSetText_8c02aefc(MSG_SAVE_NEED_3_BLOCKS);
                var_menuState_8c1bc7a8.state_0x18 = 5;
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 2, 0);
                break;
            case VMU_STATUS_NOT_AVAILABLE:
                MessageBoxSetText_8c02aefc(MSG_VM_CANT_SAVE);
                var_menuState_8c1bc7a8.state_0x18 = 5;
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 2, 0);
                break;
            case VMU_STATUS_NOT_CONNECTED:
                MessageBoxSetText_8c02aefc(MSG_VM_NOT_CONN_SAVE);
                var_menuState_8c1bc7a8.state_0x18 = 5;
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 2, 0);
                break;
            }
            RenderStartFadeIn_8c022a9c(10);
            return;
        }
        break;

    case 5:
        VmSelectUpdateStatus_8c01967c(var_selectedVm_8c1ba34c, init_saveNames_8c044d50[var_saveSlot_8c1ba350], 3);
        vmuStatus = var_vmuStatus_8c226048[var_selectedVm_8c1ba34c];
        if (var_isFading_8c226568 == 0) {
            if (vmuStatus != var_menuState_8c1bc7a8.selectedVmuSlot_0x6c) {
                var_menuState_8c1bc7a8.state_0x18 = 4;
            } else if (var_peripherals_8c1ba35c.press & PDD_DGT_TA) {
                MessageBoxSetText_8c02aefc(MSG_RESULT_CANCEL_SAVE);
                var_menuState_8c1bc7a8.state_0x18 = 6;
                var_menuState_8c1bc7a8.selected_0x38 = 1;
            }
        }
        if (MessageBoxDrawText_8c02af1c(0xff) != 0) {
            SpriteDraw_8c014f54(0.0f, 0.0f, -4.3f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 1);
        }
        break;

    case 6:
        VmSelectUpdateStatus_8c01967c(var_selectedVm_8c1ba34c, init_saveNames_8c044d50[var_saveSlot_8c1ba350], 3);
        switch (PromptHandleBinary_8c016caa(&var_menuState_8c1bc7a8.selected_0x38)) {
        case 1:
            var_menuState_8c1bc7a8.state_0x18 = 0xd;
            RenderStartFadeOut_8c022b60(10);
            break;
        case 2:
            var_menuState_8c1bc7a8.state_0x18 = 7;
            break;
        }
        drawPrompt_8c01d864();
        break;

    case 7:
        if (var_isFading_8c226568 == 0) {
            var_menuState_8c1bc7a8.state_0x18 = 4;
            RenderStartFadeIn_8c022a9c(10);
            return;
        }
        drawPrompt_8c01d864();
        break;

    case 8:
        if (var_isFading_8c226568 == 0) {
            var_menuState_8c1bc7a8.state_0x18 = 9;
            var_menuState_8c1bc7a8.subState_0x1c = 0;
            var_menuState_8c1bc7a8.selected_0x38 = 0;
        }
        drawPrompt_8c01d864();
        break;

    case 9:
        switch (var_menuState_8c1bc7a8.subState_0x1c) {
        case 0: {
            int vmuStatus;

            VmSelectUpdateStatus_8c01967c(var_selectedVm_8c1ba34c, init_saveNames_8c044d50[var_saveSlot_8c1ba350], 3);
            vmuStatus = var_vmuStatus_8c226048[var_selectedVm_8c1ba34c];
            switch (PromptHandleBinary_8c016caa(&var_menuState_8c1bc7a8.selected_0x38)) {
            case 1:
                if (var_runFailed_8c226408 == 1) {
                    FileSelectResetProgress_8c01890a();
                }
                SystemMenuWriteToVmu_8c01b26c();
                var_menuState_8c1bc7a8.subState_0x1c = 1;
                MessageBoxSetText_8c02aefc(MSG_SAVING_NO_POWER_OFF);
                VmGameSetLcdAnim_8c01c8fc(1);
                break;
            case 2:
                var_menuState_8c1bc7a8.state_0x18 = 0xd;
                RenderStartFadeOut_8c022b60(10);
                break;
            default:
                if (vmuStatus != VMU_STATUS_SAVING_POSSIBLE && vmuStatus != VMU_STATUS_SAVE_EXISTS_NO_SPACE &&
                    vmuStatus != VMU_STATUS_SAVE_EXISTS) {
                    var_menuState_8c1bc7a8.state_0x18 = 4;
                    var_isFading_8c226568 = 0;
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 2, 0);
                }
                break;
            }
            break;
        }
        case 1:
            BupGetInfo_8c014bba(var_selectedVm_8c1ba34c);
            switch (buStat(var_selectedVm_8c1ba34c)) {
            case BUD_STAT_READY:
                if (buGetLastError(var_selectedVm_8c1ba34c) == BUD_ERR_OK) {
                    MessageBoxSetText_8c02aefc(MSG_SAVE_DONE);
                    var_menuState_8c1bc7a8.state_0x18 = 0xd;
                } else {
                    MessageBoxSetText_8c02aefc(MSG_SAVE_FAILED);
                    var_menuState_8c1bc7a8.state_0x18 = 10;
                }
                var_vmBusy_8c157a7c = 0;
                syFree(var_backupFileImageBuf_8c1ba348);
                var_backupFileImageBuf_8c1ba348 = (void *) -1;
                VmGameSetLcdAnim_8c01c8fc(0);
                break;
            }
            break;
        }
        drawPrompt_8c01d864();
        break;

    case 10:
        if (var_peripherals_8c1ba35c.press & PDD_DGT_TA) {
            MessageBoxSetText_8c02aefc(MSG_RESULT_CANCEL_SAVE);
            var_menuState_8c1bc7a8.state_0x18 = 6;
            var_menuState_8c1bc7a8.selected_0x38 = 1;
        }
        drawPrompt_8c01d864();
        break;

    case 0xb:
        /* No path here sets 0xb, so neither it nor 0xc ever runs. */
        if (var_isFading_8c226568 == 0) {
            var_menuState_8c1bc7a8.state_0x18 = 0xc;
        }
        drawPrompt_8c01d864();
        break;

    case 0xc:
        if (var_peripherals_8c1ba35c.press & PDD_DGT_TA) {
            var_menuState_8c1bc7a8.state_0x18 = 0xd;
            RenderStartFadeOut_8c022b60(10);
        }
        drawPrompt_8c01d864();
        break;

    case 0xd:
        if (var_isFading_8c226568 == 0) {
            ReplayMenuFreeSessionAssets_8c016182();
            if (var_runFailed_8c226408 == 0) {
                if (var_progress_8c1ba1cc.days_0x00 <= 0x1e) {
                    CourseMenuReturn_8c017ef2();
                } else {
                    CourseMenuBuildCourseUnlockList_8c0172dc();
                    CourseMenuApplyUnlocks_8c0173e6();
                    EndingStart_8c01f954();
                }
            } else {
                TitleStart_8c015fd6(0);
            }
            return;
        }
        if (MessageBoxDrawText_8c02af1c(0xff) != 0) {
            SpriteDraw_8c014f54(0.0f, 0.0f, -4.3f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 1);
        }
        break;
    }

    njSetBackColor(0xff418dff, 0xff418dff, 0xff418dff);
}

STATIC void installResults_8c01df8e(void)
{
    Task *installed_task;
    void *installed_state;

    InputInstall_8c0128cc(0);
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, GameSoftResetTask_8c012f44, &installed_task, &installed_state, 0);
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, resultsTask_8c01d8e0, &installed_task, &installed_state, 0);
    var_menuState_8c1bc7a8.state_0x18 = 0;
    njGarbageTexture(var_tex_8c157af8, 0xc00);
    MessageBoxOpenTextbox_8c02ae3e(0x20, 0x180, -2.0f, 0x240, 0x40, 0, 0, -1);
    AsqInitQueues_8c011f36(8, 0, 0, 8);
    AsqResetQueues_8c011f6c();
    CourseMenuRequestSysResgrp_8c018568(&var_menuState_8c1bc7a8.resourceGroupB_0x0c, &init_titleResourceGroup_8c044254);
#if !NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT
    CourseMenuRequestCommonResources_8c01852c();
#endif
    AsqRequestDat_8c011182("\\SYSTEM", "bus_mem.VMI", &var_vmuIconFileBuf_8c1ba344);
    RouteSetLatch_8c014330();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteClearLatch_8c014322);
}

void ResultsShowPassedRun_8c01e0b4(void)
{
    int courseIndex;

    if (var_runSucceeded_8c1bb8dc != 0) {
        var_scoreFinishBonus_8c2263ec =
            init_finishBonusTable_8c0451a0[var_route_8c18ad1c * 3 + var_timeOfDay_8c18ad20];
    } else {
        var_scoreFinishBonus_8c2263ec = 0;
    }
    if (var_firstRunOfCourse_8c1bb8e0 != 0) {
        var_scoreFirstRunBonus_8c2263f0 = 100;
    } else {
        var_scoreFirstRunBonus_8c2263f0 = 0;
    }
    var_scoreDriverPointsBonus_8c2263f4 = var_runState_8c2285c4.driverPoints_0x0c * 10;
    /* courses_0x44 orders routes Wangan, Shinjuku, Ome; ROUTE_* and the
     * score table are Shinjuku, Wangan, Ome. The original leaves courseIndex
     * unset for any other route. */
    switch (var_route_8c18ad1c) {
    case ROUTE_SHINJUKU:
        courseIndex = 1;
        break;
    case ROUTE_WANGAN:
        courseIndex = 0;
        break;
    case ROUTE_OME:
        courseIndex = 2;
        break;
    }
    courseIndex *= 3;
    courseIndex += var_timeOfDay_8c18ad20;
    if (var_runState_8c2285c4.driverPoints_0x0c >= 90) {
        var_award_8c1bb8f8 = AWARD_TIER_GOLD;
    } else if (var_runState_8c2285c4.driverPoints_0x0c >= 80) {
        var_award_8c1bb8f8 = AWARD_TIER_SILVER;
    } else if (var_runState_8c2285c4.driverPoints_0x0c >= 70) {
        var_award_8c1bb8f8 = AWARD_TIER_BRONZE;
    } else {
        var_award_8c1bb8f8 = AWARD_TIER_NONE;
    }
    if (var_progress_8c1ba1cc.courses_0x44[courseIndex].storyAward_0x03 < var_award_8c1bb8f8) {
        switch (var_award_8c1bb8f8) {
        case AWARD_TIER_GOLD:
            var_scoreBadgeBonus_8c2263f8 = 200;
            break;
        case AWARD_TIER_SILVER:
            var_scoreBadgeBonus_8c2263f8 = 100;
            break;
        case AWARD_TIER_BRONZE:
            var_scoreBadgeBonus_8c2263f8 = 50;
            break;
        }
        var_progress_8c1ba1cc.courses_0x44[courseIndex].storyAward_0x03 = var_award_8c1bb8f8;
        if (var_progress_8c1ba1cc.courses_0x44[courseIndex].freeRunAward_0x04 < var_award_8c1bb8f8) {
            var_progress_8c1ba1cc.courses_0x44[courseIndex].freeRunAward_0x04 = var_award_8c1bb8f8;
        }
    } else {
        var_award_8c1bb8f8 = AWARD_TIER_NONE;
        var_scoreBadgeBonus_8c2263f8 = 0;
    }
    var_scorePassengerBonus_8c2263fc = var_passengerCount_8c1bb8e4 * 5;
    var_scoreEventBonus_8c226400 = var_eventCount_8c1bb8e8 * 0x32;
    var_scoreTotal_8c226404 = var_scoreFinishBonus_8c2263ec + var_scoreFirstRunBonus_8c2263f0 + var_scoreDriverPointsBonus_8c2263f4 + var_scoreBadgeBonus_8c2263f8 + var_scorePassengerBonus_8c2263fc +
                   var_scoreEventBonus_8c226400;
    var_progress_8c1ba1cc.exp_0x90 += var_scoreTotal_8c226404;
    if (99999 < var_progress_8c1ba1cc.exp_0x90) {
        var_progress_8c1ba1cc.exp_0x90 = 99999;
    }
    var_runFailed_8c226408 = 0;
    installResults_8c01df8e();
}

void ResultsShowFailedRun_8c01e24e(void)
{
    var_runFailed_8c226408 = 1;
    installResults_8c01df8e();
}

#if NAOMI_CHANGE_ARCADE_RUN_END_SCREEN
STATIC void runEndScreenExit_8c0344ba(Task *task, void *state)
{
    if (var_isFading_8c226568 == 0) {
        TaskUninstall_8c014b66(task);
        ReplayMenuFreeSessionAssets_8c016182();
        TitleShowStopMap_8c02ad5c(1);
    } else {
        SpriteDraw_8c014f54(160.0f, 160.0f, 1.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0);
    }
}

STATIC void runEndScreenHold_8c0344f2(Task *task, void *state)
{
    if (++var_runEndScreen_8c242d6c.timer_0x04 > 60) {
        var_runEndScreen_8c242d6c.phase_0x00 = 1;
        RenderStartFadeOut_8c022b60(20);
    }
    SpriteDraw_8c014f54(160.0f, 160.0f, 1.0f, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0);
}

STATIC void runEndScreenTask_8c034524(Task *task, void *state)
{
    init_runEndScreenPhases_8c0630f8[var_runEndScreen_8c242d6c.phase_0x00](task, state);
}

void ResultsShowRunEndScreen_8c034580(void)
{
    Task *task;
    void *state;

    memset(&var_runEndScreen_8c242d6c, 0, sizeof(RunEndScreenState));
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, runEndScreenTask_8c034524, &task, &state, 0);
    var_runEndScreen_8c242d6c.phase_0x00 = 0;
}
#endif
