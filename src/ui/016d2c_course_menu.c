/* @unit CourseMenu */
#include <shinobi.h>
#include <sg_sd.h>
#include <njdef.h>
#include <sg_xpt.h>
#include "012324_input.h"
#include "0129cc_game.h"
#include "013ae8_route.h"
#include "015ab8_title.h"
#include "014a9c_tasks.h"
#include "011120_asset_queues.h"
#include "016c58_prompt.h"
#include "019e98_main_menu.h"
#include "016d2c_course_menu.h"
#include "0100bc_sound.h"
#include "01d290_album.h"
#include "01b19c_system_menu.h"
#include "01c980_profile_file.h"
#include "01e27c_practice_menu.h"
#include "02a9fc_message_box.h"
#include "014f54_sprite.h"
#include "022464_render.h"
#include "01614c_replay_menu.h"
#include "1ba1c8_globals.h"
#include "includes.h" /* STATIC */
#include "serial_debug.h"
#include "strings.h"
#include "version.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* 3 rows x 5 columns; columns 0-1 are the side buttons, 2-4 the course grid. */
#define COURSE_BUTTON_ROWS 3
#define COURSE_BUTTON_COLS 5
#define COURSE_COUNT 9

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    int enabled_0x00;
    int unlocked_0x04;
    float x_0x08;
    float y_0x0c;
    int spriteNo_0x10;
    void (*onSelect_0x14)(Task *task);
    int courseId_0x18;
} CourseMenuButton;

typedef struct {
    int state_0x00;
    InstructorLine *dialog_0x04;
    int charCount_0x08;
    int revealedCharCount_0x0c;
    int charRevealTimer_0x10;
    int bobAngle_0x14;
    /* Unused; the voice cues live in InstructorDialogTask.voiceCuePtr_0x18. */
    int *field_0x18;
} InstructorDialogState;

typedef struct {
    TaskAction action;
    void *state;
    int field_0x08;
    void* field_0x0c;
    int field_0x10;
    int field_0x14;
    int *voiceCuePtr_0x18;
    int field_0x1c;
} InstructorDialogTask;

enum {
    COURSE_MENU_STATE_INIT = 0,
    COURSE_MENU_STATE_FADE_IN = 1,
    COURSE_MENU_STATE_DIALOG = 2,
    COURSE_MENU_STATE_IDLE = 3,
    COURSE_MENU_STATE_ANIMATING = 4,
    COURSE_MENU_STATE_COURSE_SELECTED = 5,
    COURSE_MENU_STATE_FADE_OUT = 6,
    COURSE_MENU_STATE_FADE_OUT_TO_MAIN_MENU = 7
};

enum {
    COURSE_CONFIRM_STATE_INIT = 0,
    COURSE_CONFIRM_STATE_FADE_IN = 1,
    COURSE_CONFIRM_STATE_PROMPT = 2,
    COURSE_CONFIRM_STATE_FADE_OUT = 3,
    COURSE_CONFIRM_STATE_ROUTE_INFO_FADE_IN = 4,
    COURSE_CONFIRM_STATE_ROUTE_INFO_DISPLAY = 5,
    COURSE_CONFIRM_STATE_START_LOADING = 6,
    COURSE_CONFIRM_STATE_FADE_OUT_TO_COURSE_MENU = 7
};

/* ====================
 * Non-initialized Globals
 * ====================
 */

void* var_currentSysResGroupInfo_8c225fb0;
int var_instructorDialogActive_8c225fb4;
int var_menuTextboxCharLimit_8c225fb8;
int var_dialogQueue_8c225fbc[6];
STATIC Uint8 var_coursesToUnlock_8c225fd4[12];

/* ====================
 * Forward Declarations
 * ====================
 */

/* Defined after the functions so the shared "" literal is first seen in code
   and lands at the head of the constant pool. */
STATIC CourseMenuButton init_courseMenuButtons_8c04442c[COURSE_BUTTON_ROWS][COURSE_BUTTON_COLS];
STATIC ResourceGroupInfo init_courseResourceGroup_8c044d40;

int CourseMenuRequestSysResgrp_8c018568(ResourceGroup* dds, ResourceGroupInfo* rg);
STATIC void courseMenuConfirmInit_8c0184cc(Task *task);
void CourseMenuFreeResourceGroup_8c0185c4(ResourceGroup *res_group);
STATIC void freeRunMenuTask_8c017ada(Task * task, void *state);
void CourseMenuRequestCommonResources_8c01852c(void);
InstructorLine *init_instructorDialogs_8c044c08[INSTR_COUNT];
STATIC Uint8 init_courseVariants_8c044d10[30];
STATIC Uint8 init_routeInfoTime_8c044d2e[3 * 3 * 2];

/* ====================
 * Functions
 * ====================
 */

/* Returns 1 once the cursor reaches its target. */
int CourseMenuInterpolateCursor_8c016d2c()
{
    var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.x += var_menuState_8c1bc7a8.cursorVelocity_0x30.x;
    var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.y += var_menuState_8c1bc7a8.cursorVelocity_0x30.y;

    if (var_menuState_8c1bc7a8.cursorVelocity_0x30.x != 0) {
        if ((var_menuState_8c1bc7a8.cursorVelocity_0x30.x < 0
             && var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.x <= var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28.x)
            || (var_menuState_8c1bc7a8.cursorVelocity_0x30.x > 0
             && var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.x > var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28.x)) {
            var_menuState_8c1bc7a8.pos.cursor.cursor_0x20 = var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28;
            return 1;
        }
    } else if (var_menuState_8c1bc7a8.cursorVelocity_0x30.y != 0) {
        if ((var_menuState_8c1bc7a8.cursorVelocity_0x30.y < 0
             && var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.y <= var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28.y)
            || (var_menuState_8c1bc7a8.cursorVelocity_0x30.y > 0
             && var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.y > var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28.y)) {
            var_menuState_8c1bc7a8.pos.cursor.cursor_0x20 = var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28;
            return 1;
        }
    } else {
        return 1;
    }

    return 0;
}

STATIC int startCursorMove_8c016dc6()
{
    float y;
    float x;

    x = init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].x_0x08;
    y = init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].y_0x0c;
    if (
        (var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.x == x)
        && (var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.y == y)
    ) {
        return 0;
    }
    var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28.x = x;
    var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28.y = y;
    var_menuState_8c1bc7a8.cursorVelocity_0x30.x = (x - var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.x) / 6.0;
    var_menuState_8c1bc7a8.cursorVelocity_0x30.y = (y - var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.y) / 6.0;
    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 3, 0);
    MessageBoxSetText_8c02aefc("");
    return 1;
}

STATIC void drawInteger_8c016e6c(float x, int value, float y)
{
    int digit;

    do {
        digit = value % 10;
        SpriteDraw_8c014f54(x, y, -4.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 15 + digit);
        value /= 10;
        x -= 10.0;
    } while (value != 0);
}

STATIC unsigned int getWeekDayIndex_8c016ed2()
{
    return (var_progress_8c1ba1cc.days_0x00 + 1) % 7u;
}

void CourseMenuDrawDateAndExp_8c016ee6()
{
    if (var_progress_8c1ba1cc.days_0x00 < 10) {
        drawInteger_8c016e6c(84.0, var_progress_8c1ba1cc.days_0x00, 82.0);
    } else {
        drawInteger_8c016e6c(95.0, var_progress_8c1ba1cc.days_0x00, 82.0);
    }

    /* The story runs through September; sprites 13 and 14 mark the two public
       holidays in it, in place of the weekday glyph. */
    switch (var_progress_8c1ba1cc.days_0x00) {
        case 15:
            SpriteDraw_8c014f54(112.0, 82.0, -4.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 13);
            break;
        case 23:
            SpriteDraw_8c014f54(112.0, 82.0, -4.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 14);
            break;
        default:
            SpriteDraw_8c014f54(112.0, 82.0, -4.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 6 + getWeekDayIndex_8c016ed2());
            break;
    }

    drawInteger_8c016e6c(534.0, var_progress_8c1ba1cc.exp_0x90, 82.0);
}

STATIC void instructorDialogTask_8c016f98(InstructorDialogTask *task, InstructorDialogState *state)
{
    switch(state->state_0x00) {
        case 0: {
            int *cue;

            if (*(state->dialog_0x04->text_0x00) == 0) {
                var_instructorDialogActive_8c225fb4 = 0;
                TaskUninstall_8c014b66((void *) task);
                return;
            }

            cue = task->voiceCuePtr_0x18;
            if (cue && *cue) {
                SndPlayAdx_8c010cd6(2, *cue++);
                task->voiceCuePtr_0x18 = cue;
            }

            state->charCount_0x08 = MessageBoxSetText_8c02aefc(state->dialog_0x04->text_0x00);
            var_menuState_8c1bc7a8.instructorSprite_0x60 = state->dialog_0x04->spriteNo_0x04;
            state->revealedCharCount_0x0c = 1;
            state->charRevealTimer_0x10 = 0;
            state->state_0x00 = 1;
            break;
        }

        case 1: {
            if (var_peripherals_8c1ba35c.press & PDD_DGT_TA) {
                state->charRevealTimer_0x10 = 99;
                state->state_0x00 = 2;
                SndStopAdx_8c010ca6(1);
            }

            if (++state->charRevealTimer_0x10 > 2) {
                if (++state->revealedCharCount_0x0c < state->charCount_0x08) {
                    state->charRevealTimer_0x10 = 0;
                } else {
                    state->state_0x00 = 3;
                }
            }
            break;
        }

        case 2: {
            if (var_peripherals_8c1ba35c.on & PDD_DGT_TA) {
                if ((state->revealedCharCount_0x0c += 2) >= state->charCount_0x08) {
                    state->state_0x00 = 3;
                }
            } else {
                state->state_0x00 = 1;
            }
            break;
        }

        case 3: {
            if (var_peripherals_8c1ba35c.press & PDD_DGT_TA) {
                state->dialog_0x04++;
                state->state_0x00 = 0;
            }

            state->bobAngle_0x14 += 0x1111;
            SpriteDraw_8c014f54(
                32.0,
                -16.0 + 8 * njCos(state->bobAngle_0x14),
                -3.0,
                &var_menuState_8c1bc7a8.resourceGroupA_0x00,
                44
            );

            break;
        }
    }

    var_menuTextboxCharLimit_8c225fb8 = state->revealedCharCount_0x0c;
}

void CourseMenuInstallDialog_8c0170c6(int dialog_index, int *voice_cues)
{
    InstructorDialogTask *task;
    InstructorDialogState *state;

    TaskInstall_8c014ae8(
        var_tasks_8c1ba3c8,
        &instructorDialogTask_8c016f98,
        &task,
        &state,
        0x18
    );

    task->voiceCuePtr_0x18 = voice_cues;
    state->state_0x00 = 0;
    state->dialog_0x04 = init_instructorDialogs_8c044c08[dialog_index];
    var_instructorDialogActive_8c225fb4 = 1;
}

STATIC void swapDialogMessageBox_8c017108(int sequence)
{
    var_menuTextboxCharLimit_8c225fb8 = MessageBoxSetText_8c02aefc(
        init_instructorDialogs_8c044c08[sequence]->text_0x00
    );
}

STATIC void handleCourseMenuInput_8c017126()
{
    if (var_peripherals_8c1ba35c.press & PDD_DGT_TA) {
        if (init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].unlocked_0x04 != 0) {
            SND_FADE_OUT_ADX();
            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0, 0);
            var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_COURSE_SELECTED;
            var_menuState_8c1bc7a8.timer_0x68 = 0;
        } else {
            sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 2, 0);
            swapDialogMessageBox_8c017108(INSTR_COURSE_LOCKED);
        }
    }

    if (var_peripherals_8c1ba35c.press & PDD_DGT_KU) {
        do {
            var_menuState_8c1bc7a8.cursorRow_0x40--;
            if (var_menuState_8c1bc7a8.cursorRow_0x40 < 0) {
                var_menuState_8c1bc7a8.cursorRow_0x40 = 2;
            }
        } while (
            init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].enabled_0x00 == 0
        );

        if (startCursorMove_8c016dc6()) {
            var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_ANIMATING;
        }
    } else if (var_peripherals_8c1ba35c.press & PDD_DGT_KD) {
        do {
            var_menuState_8c1bc7a8.cursorRow_0x40++;
            if (var_menuState_8c1bc7a8.cursorRow_0x40 >= 3) {
                var_menuState_8c1bc7a8.cursorRow_0x40 = 0;
            }
        } while (
            init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].enabled_0x00 == 0
        );

        if (startCursorMove_8c016dc6()) {
            var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_ANIMATING;
        }
    } else if (var_peripherals_8c1ba35c.press & PDD_DGT_KL) {
        do {
            var_menuState_8c1bc7a8.cursorCol_0x3c--;
            if (var_menuState_8c1bc7a8.cursorCol_0x3c < 0) {
                var_menuState_8c1bc7a8.cursorCol_0x3c = 4;
            }
        } while (
            init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].enabled_0x00 == 0
        );

        if (startCursorMove_8c016dc6()) {
            var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_ANIMATING;
        }
    } else if (var_peripherals_8c1ba35c.press & PDD_DGT_KR) {
        do {
            var_menuState_8c1bc7a8.cursorCol_0x3c++;
            if (var_menuState_8c1bc7a8.cursorCol_0x3c >= 5) {
                var_menuState_8c1bc7a8.cursorCol_0x3c = 0;
            }
        } while (
            init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].enabled_0x00 == 0
        );

        if (startCursorMove_8c016dc6()) {
            var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_ANIMATING;
        }
    }
}

int CourseMenuBuildCourseUnlockList_8c0172dc()
{
    int i;
    int j = 0;

    for (i = 0; i < 9; i++) {
        if (var_progress_8c1ba1cc.courses_0x44[i].unlocked_0x00)
            continue;

        switch (i) {
            case 0:
            case 6:
                break;
            case 1:
                if (var_progress_8c1ba1cc.days_0x00 >= 8 && var_progress_8c1ba1cc.exp_0x90 >= 4000) {
                    var_coursesToUnlock_8c225fd4[j++] = i;
                }
                break;
            case 2:
                if (var_progress_8c1ba1cc.days_0x00 >= 9 && var_progress_8c1ba1cc.exp_0x90 >= 5500) {
                    var_coursesToUnlock_8c225fd4[j++] = i;
                }
                break;
            case 3:
                if (var_progress_8c1ba1cc.days_0x00 >= 5 && var_progress_8c1ba1cc.exp_0x90 >= 2000) {
                    var_coursesToUnlock_8c225fd4[j++] = i;
                }
                break;
            case 4:
                if (var_progress_8c1ba1cc.days_0x00 >= 11 && var_progress_8c1ba1cc.exp_0x90 >= 8000) {
                    var_coursesToUnlock_8c225fd4[j++] = i;
                }
                break;
            case 5:
                if (var_progress_8c1ba1cc.days_0x00 >= 13 && var_progress_8c1ba1cc.exp_0x90 >= 12000) {
                    var_coursesToUnlock_8c225fd4[j++] = i;
                }
                break;
            case 7:
                if (var_progress_8c1ba1cc.days_0x00 >= 3 && var_progress_8c1ba1cc.exp_0x90 >= 500) {
                    var_coursesToUnlock_8c225fd4[j++] = i;
                }
                break;
            case 8:
                if (var_progress_8c1ba1cc.days_0x00 >= 6 && var_progress_8c1ba1cc.exp_0x90 >= 3000) {
                    var_coursesToUnlock_8c225fd4[j++] = i;
                }
                break;
        }
    }

    var_coursesToUnlock_8c225fd4[j] = -1;
    return j;
}

void CourseMenuApplyUnlocks_8c0173e6(void)
{
    int i = 0;
    int j;

    while ((j = var_coursesToUnlock_8c225fd4[i]) != 0xff) {
        var_progress_8c1ba1cc.courses_0x44[j].unlocked_0x00 = 1;
        var_progress_8c1ba1cc.courses_0x44[j].new_0x01 = 1;
        i++;
    }
}

STATIC void buildStoryDialogQueue_8c017420(void)
{
    int cur = 0;
    int done = 0;
    int step;

    for (step = 0; step < 5 && !done; step++) {
        switch (step) {
            case 0:
                if (var_runReportPending_8c1bb8b8 == 0) {
                    var_dialogQueue_8c225fbc[cur++] = INSTR_STORY_CHOOSE_COURSE;
                    done = 1;
                } else if (var_progress_8c1ba1cc.days_0x00 == 1) {
                    var_dialogQueue_8c225fbc[cur++] = INSTR_STORY_INTRO;
                    var_dialogQueue_8c225fbc[cur++] = INSTR_STORY_CHOOSE_COURSE;
                    done = 1;
                } else if (var_runWasPractice_8c1bb8bc) {
                    var_dialogQueue_8c225fbc[cur++] = INSTR_GOOD_PRACTICE;
                    var_dialogQueue_8c225fbc[cur++] = INSTR_STORY_CHOOSE_COURSE;
                    done = 1;
                    break;
                } else if (var_runSucceeded_8c1bb8dc) {
                    switch (var_award_8c1bb8f8) {
                        case AWARD_TIER_NONE:
                            var_dialogQueue_8c225fbc[cur++] = INSTR_SUCCESS;
                            break;
                        case AWARD_TIER_BRONZE:
                            var_dialogQueue_8c225fbc[cur++] = INSTR_AWARD_BADGE_BRONZE;
                            break;
                        case AWARD_TIER_SILVER:
                            var_dialogQueue_8c225fbc[cur++] = INSTR_AWARD_BADGE_SILVER;
                            break;
                        case AWARD_TIER_GOLD:
                            var_dialogQueue_8c225fbc[cur++] = INSTR_AWARD_BADGE_GOLD;
                            break;
                    }
                } else {
                    var_dialogQueue_8c225fbc[cur++] = INSTR_FAILURE_RETRY;
                }
                break;

            case 1:
                break;

            case 2:
                if (CourseMenuBuildCourseUnlockList_8c0172dc() != 0) {
                    var_dialogQueue_8c225fbc[cur++] = INSTR_COURSE_UNLOCKED;
                }
                break;

            case 3:
                /* Every seventh day, one of the six letters at random -- and
                   none at all if that one is already held. */
                if ((var_progress_8c1ba1cc.days_0x00 + 1) % 7 == 0) {
                    int r = AsqGetRandomInRangeB_8c0121be(6);
                    if (var_progress_8c1ba1cc.letters_0x2c[r] == 0) {
                        var_progress_8c1ba1cc.letters_0x2c[r] = 1;
                        var_dialogQueue_8c225fbc[cur++] = INSTR_PASSENGER_LETTER;
                    }
                }
                break;

            case 4:
                var_dialogQueue_8c225fbc[cur++] = INSTR_STORY_CHOOSE_COURSE;
                break;
        }
    }

    var_dialogQueue_8c225fbc[cur] = -1;
}

STATIC void drawCourseButtons_8c017590()
{
    int row;
    int col;
    int spriteNo;
    float x;
    float y;

    if (var_menuState_8c1bc7a8.cursorVisible_0x48) {
        SpriteDraw_8c014f54(
            var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.x,
            var_menuState_8c1bc7a8.pos.cursor.cursor_0x20.y,
            -3.0,
            &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
            0x18
        );
    }

    for (row = 0; row < COURSE_BUTTON_ROWS; row++) {
        for (col = 0; col < COURSE_BUTTON_COLS; col++) {
            if (init_courseMenuButtons_8c04442c[row][col].unlocked_0x04 != 0
                && (spriteNo = init_courseMenuButtons_8c04442c[row][col].spriteNo_0x10) != 0) {
                SpriteDraw_8c014f54(0.0, 0.0, -4.0, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, spriteNo);
            }
        }
    }

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            x = 240.0 + col * 93.0;
            y = 106.0 + row * 74.0;
            if (var_gameMode_8c1bb8fc == 0) {
                if (var_progress_8c1ba1cc.courses_0x44[row * 3 + col].storyAward_0x03 != 0) {
                    SpriteDraw_8c014f54(
                        x,
                        y,
                        -3.5,
                        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
                        0x18 - var_progress_8c1ba1cc.courses_0x44[row * 3 + col].storyAward_0x03
                    );
                }
            } else {
                if (var_progress_8c1ba1cc.courses_0x44[row * 3 + col].freeRunAward_0x04 != 0) {
                    SpriteDraw_8c014f54(
                        x,
                        y,
                        -3.5,
                        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
                        0x18 - var_progress_8c1ba1cc.courses_0x44[row * 3 + col].freeRunAward_0x04
                    );
                }
            }
        }
    }
}

STATIC void storyMenuTask_8c017718(Task * task, void *state)
{
    switch (var_menuState_8c1bc7a8.state_0x18) {
        case COURSE_MENU_STATE_INIT: {
            if (RouteGetLatch_8c01432a())
                return;

            AsqFreeQueues_8c011f7e();
            var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_FADE_IN;
            SndStopBgm_8c010d8a();
            SndPlayAdx_8c010cd6(0, 15);
            RenderStartFadeIn_8c022a9c(10);
            return;
        }

        case COURSE_MENU_STATE_FADE_IN: {
            if (var_isFading_8c226568 == 0) {
                CourseMenuInstallDialog_8c0170c6(var_dialogQueue_8c225fbc[0], 0);
                var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_DIALOG;
            }
            break;
        }

        case COURSE_MENU_STATE_DIALOG: {
            if (!var_instructorDialogActive_8c225fb4) {
                if (var_dialogQueue_8c225fbc[task->field_0x08] == INSTR_COURSE_UNLOCKED) {
                    int row;
                    int col;

                    CourseMenuApplyUnlocks_8c0173e6();
                    for (row = 0; row < 3; row++) {
                        for (col = 0; col < 3; col++) {
                            init_courseMenuButtons_8c04442c[row][2 + col].unlocked_0x04 =
                                var_progress_8c1ba1cc.courses_0x44[row * 3 + col].unlocked_0x00;
                        }
                    }
                    sdMidiPlay(var_midiHandles_8c0fcd28[5], 1, 0x16, 0);
                }

                /* field_0x08 is this task's cursor into var_dialogQueue_8c225fbc. */
                task->field_0x08++;

                if (var_dialogQueue_8c225fbc[task->field_0x08] != -1) {
                    CourseMenuInstallDialog_8c0170c6(var_dialogQueue_8c225fbc[task->field_0x08], 0);
                    if (var_dialogQueue_8c225fbc[task->field_0x08] == INSTR_COURSE_UNLOCKED) {
                        SndMidiResetFxAndPlay_8c010846(0, 0);
                    }
                } else {
                    var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_IDLE;
                    MessageBoxSetText_8c02aefc("");
                }
            }
            break;
        }

        case COURSE_MENU_STATE_IDLE: {
            handleCourseMenuInput_8c017126();
            break;
        }

        case COURSE_MENU_STATE_ANIMATING: {
            if (CourseMenuInterpolateCursor_8c016d2c()) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_IDLE;
            }
            break;
        }

        case COURSE_MENU_STATE_COURSE_SELECTED: {
            if (++var_menuState_8c1bc7a8.timer_0x68 > 10) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_FADE_OUT;
                RenderStartFadeOut_8c022b60(10);
            }
            var_menuState_8c1bc7a8.cursorVisible_0x48 = var_menuState_8c1bc7a8.timer_0x68 & 1;
            break;
        }

        case COURSE_MENU_STATE_FADE_OUT: {
            if (var_isFading_8c226568 == 0) {
                if (init_adxPlaying_8c03bd80 != 0)
                    return;

                if (var_menuState_8c1bc7a8.cursorCol_0x3c != 1 || var_menuState_8c1bc7a8.cursorRow_0x40 != 0) {
                    CourseMenuFreeResourceGroup_8c0185c4(&var_menuState_8c1bc7a8.resourceGroupB_0x0c);
                    var_currentSysResGroupInfo_8c225fb0 = (void *) -1;
                }

                var_menuState_8c1bc7a8.selected_0x38 = 0;
                var_menuState_8c1bc7a8.courseId_0x50 =
                    init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].courseId_0x18;

                var_runSucceeded_8c1bb8dc = 1;
                var_runReportPending_8c1bb8b8 = 0;
                var_runWasPractice_8c1bb8bc = 1;

                init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].onSelect_0x14(task);
                return;
            }

            var_menuState_8c1bc7a8.timer_0x68++;
            var_menuState_8c1bc7a8.cursorVisible_0x48 = var_menuState_8c1bc7a8.timer_0x68 & 1;
            break;
        }

        case COURSE_MENU_STATE_FADE_OUT_TO_MAIN_MENU: {
            if (var_isFading_8c226568 == 0) {
                if (init_adxPlaying_8c03bd80 != 0)
                    return;

                var_runReportPending_8c1bb8b8 = 0;
                MainMenuEnter_8c01a09a(task, var_menuState_8c1bc7a8.subState_0x1c);
                return;
            }
            break;
        }
    }

    CourseMenuDrawDateAndExp_8c016ee6();
    drawCourseButtons_8c017590();
    SpriteDraw_8c014f54(
        0.0, 0.0, -5.0, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 10
    );
    SpriteDraw_8c014f54(
        0.0, 0.0, -4.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0x2b
    );
    if (MessageBoxDrawText_8c02af1c(var_menuTextboxCharLimit_8c225fb8) ) {
        SpriteDraw_8c014f54(
            0.0, 0.0, -5.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 1
        );
    }

    SpriteDraw_8c014f54(
        0.0,
        0.0,
        -6.0,
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        var_menuState_8c1bc7a8.instructorSprite_0x60
    );

    SpriteDraw_8c014f54(
        0.0, 0.0, -7.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0
    );
    AsqGetRandomA_8c012166();
}

STATIC void buildFreeRunDialogQueue_8c017a20(void)
{
    int cur = 0;
    int step;

    for (step = 0; step < 2; step++) {
        switch (step) {
            case 0:
                if (var_shouldShowFreeRunIntro_8c1bb8c0) {
                    var_dialogQueue_8c225fbc[cur++] = INSTR_FREE_RUN_INTRO_2;
                }
                break;

            case 1:
                var_dialogQueue_8c225fbc[cur++] = INSTR_FREE_RUN_CHOOSE_COURSE;
                break;
        }
    }

    var_dialogQueue_8c225fbc[cur] = -1;
    var_shouldShowFreeRunIntro_8c1bb8c0 = 0;
}

/*
 * Free-run twin of storyMenuTask_8c017718. Differences: no run/dialog
 * flags are set on selection, the main-menu row is fixed at 1 rather than taken
 * from subState_0x1c, and the header (date/EXP and sprite 0x2b) is not drawn --
 * the panel sprite is 9 instead of 10.
 */
STATIC void freeRunMenuTask_8c017ada(Task * task, void *state)
{
    switch (var_menuState_8c1bc7a8.state_0x18) {
        case COURSE_MENU_STATE_INIT: {
            if (RouteGetLatch_8c01432a())
                return;

            AsqFreeQueues_8c011f7e();
            var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_FADE_IN;
            SndStopBgm_8c010d8a();
            SndPlayAdx_8c010cd6(0, 15);
            RenderStartFadeIn_8c022a9c(10);
            return;
        }

        case COURSE_MENU_STATE_FADE_IN: {
            if (var_isFading_8c226568 == 0) {
                CourseMenuInstallDialog_8c0170c6(var_dialogQueue_8c225fbc[0], 0);
                var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_DIALOG;
            }
            break;
        }

        case COURSE_MENU_STATE_DIALOG: {
            if (!var_instructorDialogActive_8c225fb4) {
                /* field_0x08 is this task's cursor into var_dialogQueue_8c225fbc. */
                task->field_0x08++;

                if (var_dialogQueue_8c225fbc[task->field_0x08] != -1) {
                    CourseMenuInstallDialog_8c0170c6(var_dialogQueue_8c225fbc[task->field_0x08], 0);
                } else {
                    var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_IDLE;
                    MessageBoxSetText_8c02aefc("");
                }
            }
            break;
        }

        case COURSE_MENU_STATE_IDLE: {
            handleCourseMenuInput_8c017126();
            break;
        }

        case COURSE_MENU_STATE_ANIMATING: {
            if (CourseMenuInterpolateCursor_8c016d2c()) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_IDLE;
            }
            break;
        }

        case COURSE_MENU_STATE_COURSE_SELECTED: {
            if (++var_menuState_8c1bc7a8.timer_0x68 > 10) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_FADE_OUT;
                RenderStartFadeOut_8c022b60(10);
            }
            var_menuState_8c1bc7a8.cursorVisible_0x48 = var_menuState_8c1bc7a8.timer_0x68 & 1;
            break;
        }

        case COURSE_MENU_STATE_FADE_OUT: {
            if (var_isFading_8c226568 == 0) {
                if (init_adxPlaying_8c03bd80 != 0)
                    return;

                if (var_menuState_8c1bc7a8.cursorCol_0x3c != 1 || var_menuState_8c1bc7a8.cursorRow_0x40 != 0) {
                    CourseMenuFreeResourceGroup_8c0185c4(&var_menuState_8c1bc7a8.resourceGroupB_0x0c);
                    var_currentSysResGroupInfo_8c225fb0 = (void *) -1;
                }

                var_menuState_8c1bc7a8.selected_0x38 = 0;
                var_menuState_8c1bc7a8.courseId_0x50 =
                    init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].courseId_0x18;

                init_courseMenuButtons_8c04442c[var_menuState_8c1bc7a8.cursorRow_0x40][var_menuState_8c1bc7a8.cursorCol_0x3c].onSelect_0x14(task);
                return;
            }

            var_menuState_8c1bc7a8.timer_0x68++;
            var_menuState_8c1bc7a8.cursorVisible_0x48 = var_menuState_8c1bc7a8.timer_0x68 & 1;
            break;
        }

        case COURSE_MENU_STATE_FADE_OUT_TO_MAIN_MENU: {
            if (var_isFading_8c226568 == 0) {
                if (init_adxPlaying_8c03bd80 != 0)
                    return;

                MainMenuEnter_8c01a09a(task, 1);
                return;
            }
            break;
        }
    }

    drawCourseButtons_8c017590();
    SpriteDraw_8c014f54(
        0.0, 0.0, -5.0, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 9
    );
    if (MessageBoxDrawText_8c02af1c(var_menuTextboxCharLimit_8c225fb8) ) {
        SpriteDraw_8c014f54(
            0.0, 0.0, -5.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 1
        );
    }

    SpriteDraw_8c014f54(
        0.0,
        0.0,
        -6.0,
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        var_menuState_8c1bc7a8.instructorSprite_0x60
    );

    SpriteDraw_8c014f54(
        0.0, 0.0, -7.0, &var_menuState_8c1bc7a8.resourceGroupA_0x00, 0
    );
    AsqGetRandomA_8c012166();
}

/* Also snaps the cursor onto the current button. */
STATIC void refreshCourseGrid_8c017d54(void)
{
    int row;
    int col;

    var_menuState_8c1bc7a8.cursorVisible_0x48 = 1;

    startCursorMove_8c016dc6();

    var_menuState_8c1bc7a8.pos.cursor.cursor_0x20 = var_menuState_8c1bc7a8.pos.cursor.cursorTarget_0x28;

    /* PROFILE FILE and ALBUM are story-mode only; free run lights a course
       by new_0x01 rather than unlocked_0x00. */
    if (var_gameMode_8c1bb8fc == 0) {
        init_courseMenuButtons_8c04442c[1][0].enabled_0x00 = 1;
        init_courseMenuButtons_8c04442c[1][1].enabled_0x00 = 1;
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 3; col++) {
                init_courseMenuButtons_8c04442c[row][2 + col].unlocked_0x04 =
                    var_progress_8c1ba1cc.courses_0x44[row * 3 + col].unlocked_0x00;
            }
        }
    } else {
        init_courseMenuButtons_8c04442c[1][0].enabled_0x00 = 0;
        init_courseMenuButtons_8c04442c[1][1].enabled_0x00 = 0;
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 3; col++) {
                init_courseMenuButtons_8c04442c[row][2 + col].unlocked_0x04 =
                    var_progress_8c1ba1cc.courses_0x44[row * 3 + col].new_0x01;
            }
        }
    }
}

void CourseMenuEnter_8c017e18(Task *task)
{
    LOG_INFO(("[COURSE_MENU] Initializing course menu (mode=%d)\n", var_gameMode_8c1bb8fc))

    if (var_gameMode_8c1bb8fc == 0) {
        TaskReinstall_8c014b3e(task, storyMenuTask_8c017718);
        buildStoryDialogQueue_8c017420();
    } else {
        TaskReinstall_8c014b3e(task, freeRunMenuTask_8c017ada);
        buildFreeRunDialogQueue_8c017a20();
    }

    var_menuState_8c1bc7a8.instructorSprite_0x60 =
        init_instructorDialogs_8c044c08[
            var_dialogQueue_8c225fbc[0]
        ]->spriteNo_0x04;
    task->field_0x08 = 0;
    var_menuTextboxCharLimit_8c225fb8 = 0;
    var_playMode_8c1bb8d0 = 0;
    refreshCourseGrid_8c017d54();
    njGarbageTexture(var_tex_8c157af8, 0xc00);
    AsqInitQueues_8c011f36(8, 0, 0, 8);
    AsqResetQueues_8c011f6c();

    if (CourseMenuRequestSysResgrp_8c018568(
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        &init_mainMenuResourceGroup_8c044264
    )) {
        RouteSetLatch_8c014330();
        AsqProcessQueues_8c011fe0(AsqNop_8c011120, NULL, NULL, NULL, RouteClearLatch_8c014322);
        var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_INIT;
    } else {
        AsqFreeQueues_8c011f7e();
        var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_FADE_IN;
        RenderStartFadeIn_8c022a9c(10);
        SndPlayAdx_8c010cd6(0, 15);
    }
}

/* Installs the menu's tasks from scratch, where CourseMenuEnter_8c017e18
 * reinstalls an existing task. */
void CourseMenuReturn_8c017ef2(void)
{
    Task *installedTask;
    void *installedState;

    LOG_INFO(("[COURSE_MENU] Setting up story course menu\n"))

    InputInstall_8c0128cc(0);

    TaskInstall_8c014ae8(
        var_tasks_8c1ba3c8,
        &GameSoftResetTask_8c012f44,
        &installedTask,
        &installedState,
        0
    );

    if (var_gameMode_8c1bb8fc == 0) {
        TaskInstall_8c014ae8(
            var_tasks_8c1ba3c8,
            &storyMenuTask_8c017718,
            &installedTask,
            &installedState,
            0
        );
        buildStoryDialogQueue_8c017420();
    } else {
        TaskInstall_8c014ae8(
            var_tasks_8c1ba3c8,
            &freeRunMenuTask_8c017ada,
            &installedTask,
            &installedState,
            0
        );
        buildFreeRunDialogQueue_8c017a20();
    }

    var_menuState_8c1bc7a8.instructorSprite_0x60 =
        init_instructorDialogs_8c044c08[
            var_dialogQueue_8c225fbc[0]
        ]->spriteNo_0x04;

    installedTask->field_0x08 = 0;

    var_menuTextboxCharLimit_8c225fb8 = 0;

    njGarbageTexture(var_tex_8c157af8, 0xc00);
    MessageBoxOpenTextbox_8c02ae3e(0x20, 0x180, -2.0, 0x240, 0x40, 0, 0, -1);
    MessageBoxSetText_8c02aefc("");
    var_playMode_8c1bb8d0 = 0;

    refreshCourseGrid_8c017d54();
    AsqInitQueues_8c011f36(8, 0, 0, 8);
    AsqResetQueues_8c011f6c();

    CourseMenuRequestSysResgrp_8c018568(
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        &init_mainMenuResourceGroup_8c044264
    );
#if !NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT
    CourseMenuRequestCommonResources_8c01852c();
#endif
    RouteSetLatch_8c014330();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteClearLatch_8c014322);

    var_menuState_8c1bc7a8.state_0x18 = COURSE_MENU_STATE_INIT;
}

STATIC void drawFixedInteger_8c01803e(float x, int value, float y, int digits)
{
    int digit;

    do {
        do {
            digit = value % 10;
            SpriteDraw_8c014f54(x, y, -4.0, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 12 + digit);
            value /= 10;
            x -= 19.0;
            digits--;
        } while (value != 0);
    } while (digits > 0);
}

STATIC void drawRouteInfo_8c018118(void)
{
    drawFixedInteger_8c01803e(219.0, var_progress_8c1ba1cc.days_0x00, 108.0, 0);

    SpriteDraw_8c014f54(
        281.0,
        110.0,
        -4.0,
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        getWeekDayIndex_8c016ed2() + 0x16
    );

    drawFixedInteger_8c01803e(
        421.0,
        init_routeInfoTime_8c044d2e[var_menuState_8c1bc7a8.cursorRow_0x40 * 6 + (var_menuState_8c1bc7a8.cursorCol_0x3c - 2) * 2],
        108.0,
        2
    );
    drawFixedInteger_8c01803e(
        471.0,
        init_routeInfoTime_8c044d2e[var_menuState_8c1bc7a8.cursorRow_0x40 * 6 + (var_menuState_8c1bc7a8.cursorCol_0x3c - 2) * 2 + 1],
        108.0,
        2
    );

    SpriteDraw_8c014f54(
        0.0,
        0.0,
        -7.0,
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        var_menuState_8c1bc7a8.cursorRow_0x40 + 9
    );
}

STATIC void courseConfirmMenuTask_8c0181b6(Task * task, void *state)
{
    switch (var_menuState_8c1bc7a8.state_0x18) {
        case COURSE_CONFIRM_STATE_INIT: {
            if (RouteGetLatch_8c01432a())
                return;

            AsqFreeQueues_8c011f7e();
            var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_FADE_IN;
            RenderStartFadeIn_8c022a9c(10);
            SndPlayAdx_8c010cd6(0, 15);
            return;
        }

        case COURSE_CONFIRM_STATE_FADE_IN: {
            if (var_isFading_8c226568 == 0) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_PROMPT;
            }
            break;
        }

        case COURSE_CONFIRM_STATE_PROMPT: {
            switch (PromptHandleBinary_8c016caa(&var_menuState_8c1bc7a8.selected_0x38)) {
                case 1:
                    var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_FADE_OUT;
                    RenderStartFadeOut_8c022b60(10);
                    break;
                case 2:
                    var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_FADE_OUT_TO_COURSE_MENU;
                    SND_FADE_OUT_ADX();
                    RenderStartFadeOut_8c022b60(10);
                    break;
            }
            break;
        }

        case COURSE_CONFIRM_STATE_FADE_OUT: {
            if (var_isFading_8c226568 == 0) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_ROUTE_INFO_FADE_IN;
                RenderStartFadeIn_8c022a9c(0x14);
            }
            break;
        }

        case COURSE_CONFIRM_STATE_ROUTE_INFO_FADE_IN: {
            if (var_isFading_8c226568 == 0) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_ROUTE_INFO_DISPLAY;
                var_menuState_8c1bc7a8.timer_0x68 = 0;
            }
            drawRouteInfo_8c018118();
            return;
        }

        case COURSE_CONFIRM_STATE_ROUTE_INFO_DISPLAY: {
            if (++var_menuState_8c1bc7a8.timer_0x68 > 30) {
                var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_START_LOADING;
                SND_FADE_OUT_ADX();
                RenderStartFadeOut_8c022b60(20);
            }
            drawRouteInfo_8c018118();
            return;
        }

        case COURSE_CONFIRM_STATE_START_LOADING: {
            if (var_isFading_8c226568 == 0) {
                int i = 0;

                /* Hold until both ADX streams have finished fading out. */
                if (init_adxPlaying_8c03bd80 != 0) {
                    return;
                }
                ReplayMenuFreeSessionAssets_8c016182();

                if (var_progress_8c1ba1cc.courses_0x44[var_menuState_8c1bc7a8.courseId_0x50 / 3].everPlayed_0x02) {
                    var_firstRunOfCourse_8c1bb8e0 = 0;
                } else {
                    var_firstRunOfCourse_8c1bb8e0 = 1;
                    var_progress_8c1ba1cc.courses_0x44[var_menuState_8c1bc7a8.courseId_0x50 / 3].everPlayed_0x02 = 1;
                }

                var_eventCount_8c1bb8e8 = 0;
                var_passengerCount_8c1bb8e4 = 0;
                var_worstPenaltyDelta_8c1bb8f0 = 0;
                var_worstPenaltyMsgSet_8c1bb8ec = 0x1d;
                var_penaltyCount_8c1bb8f4 = 0;

                /* Snapshot the progress flag words; retiring from the pause
                   menu restores them. */
                for (i = 0; i < 5; i++) {
                    var_eventFlagsSnapshot_8c1ba2b8[i] = var_progress_8c1ba1cc.eventProgressFlags_0x04[i];
                    var_profileFlagsSnapshot_8c1ba2cc[i] = var_progress_8c1ba1cc.profileProgressFlags_0x18[i];
                }

                var_menuState_8c1bc7a8.courseId_0x50 += 
                    init_courseVariants_8c044d10[var_progress_8c1ba1cc.days_0x00 - 1];

                GameStartCourse_8c013310(var_menuState_8c1bc7a8.courseId_0x50);
                return;
            }
            drawRouteInfo_8c018118();
            return;
        }

        case COURSE_CONFIRM_STATE_FADE_OUT_TO_COURSE_MENU: {
            if (var_isFading_8c226568 == 0) {
                if (init_adxPlaying_8c03bd80 != 0) {
                    return;
                }

                CourseMenuFreeResourceGroup_8c0185c4(&var_menuState_8c1bc7a8.resourceGroupB_0x0c);
                var_currentSysResGroupInfo_8c225fb0 = (void *) -1;
                CourseMenuEnter_8c017e18(task);
                return;
            }
            break;
        }
    }

    SpriteDraw_8c014f54(
        0.0,
        0.0,
        -4.0,
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        var_menuState_8c1bc7a8.courseId_0x50 / 3
    );

    // Confirm/cancel prompt
    SpriteDraw_8c014f54(
        376.0,
        378.0,
        -4.0,
        &var_menuState_8c1bc7a8.resourceGroupA_0x00,
        var_menuState_8c1bc7a8.selected_0x38 + 2
    );

    // Foreground overlay
    SpriteDraw_8c014f54(
        0.0,
        0.0,
        -7.0,
        &var_menuState_8c1bc7a8.resourceGroupA_0x00,
        0
    );
}

STATIC void courseMenuConfirmInit_8c0184cc(Task *task)
{
    LOG_INFO(("[COURSE_MENU] Initializing course confirmation menu\n"))

    njGarbageTexture(var_tex_8c157af8, 0xc00);
    TaskReinstall_8c014b3e(task, courseConfirmMenuTask_8c0181b6);
    var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_INIT;
    var_menuState_8c1bc7a8.selected_0x38 = 0;
    AsqInitQueues_8c011f36(8, 0, 0, 8);
    AsqResetQueues_8c011f6c();
    CourseMenuRequestSysResgrp_8c018568(
        &var_menuState_8c1bc7a8.resourceGroupB_0x0c,
        &init_courseResourceGroup_8c044d40
    );
    RouteSetLatch_8c014330();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteClearLatch_8c014322);
    var_menuState_8c1bc7a8.state_0x18 = COURSE_CONFIRM_STATE_INIT;
    return;
}

void CourseMenuRequestCommonResources_8c01852c(void)
{
#if NAOMI_CHANGE_ARCADE_COMMON_RESOURCES
    AsqRequestDat_8c011182("\\SYSTEM", "arcade_common_parts.dat", &var_menuState_8c1bc7a8.resourceGroupA_0x00.tanim_0x04);
    AsqRequestDat_8c011182("\\SYSTEM", "arcade_common.dat", &var_menuState_8c1bc7a8.resourceGroupA_0x00.contents_0x08);
    AsqRequestPvm_8c011ac0("\\SYSTEM", "arcade_common.pvm", &var_menuState_8c1bc7a8.resourceGroupA_0x00, 1, 0);
#else
    AsqRequestDat_8c011182("\\SYSTEM", "common_parts.dat", &var_menuState_8c1bc7a8.resourceGroupA_0x00.tanim_0x04);
    AsqRequestDat_8c011182("\\SYSTEM", "common.dat", &var_menuState_8c1bc7a8.resourceGroupA_0x00.contents_0x08);
    AsqRequestPvm_8c011ac0("\\SYSTEM", "common.pvm", &var_menuState_8c1bc7a8.resourceGroupA_0x00, 1, 0);
#endif
}

int CourseMenuRequestSysResgrp_8c018568(ResourceGroup *res_group, ResourceGroupInfo *res_group_info)
{
    if (var_currentSysResGroupInfo_8c225fb0 != res_group_info) {
        var_currentSysResGroupInfo_8c225fb0 = res_group_info;

        if (res_group->tlist_0x00 != (void *) -1) {
            CourseMenuFreeResourceGroup_8c0185c4(res_group);
        }

        AsqRequestDat_8c011182("\\SYSTEM", res_group_info->parts, &res_group->tanim_0x04);
        AsqRequestDat_8c011182("\\SYSTEM", res_group_info->dat, &res_group->contents_0x08);
        AsqRequestPvm_8c011ac0("\\SYSTEM", res_group_info->pvm, res_group, res_group_info->tex_count, 0);
        return 1;
    }

    return 0;
}

void CourseMenuFreeResourceGroup_8c0185c4(ResourceGroup *res_group)
{
    if (res_group->tlist_0x00 == (void *) -1) {
        return;
    }
    AsqReleaseAndFreeTexlist_8c011e3c(res_group->tlist_0x00);
    syFree(res_group->contents_0x08);
    syFree(res_group->tanim_0x04);
    res_group->tlist_0x00 = (void *) -1;
}


/* ===================
 * Initialized Globals
 * ===================
 */

 /*
  * Indexed [cursorRow_0x40][cursorCol_0x3c].
  * Columns 2-4 are the course grid, one row per route, one column per departure;
  * courseId is 3 * the courses_0x44 index.
  *
  *   0 LESSON   1 SYSTEM    2  3  4
  *   5 PROFILE  6 ALBUM     7  8  9
  *  10 --      11 --       12 13 14
  */
STATIC CourseMenuButton init_courseMenuButtons_8c04442c[COURSE_BUTTON_ROWS][COURSE_BUTTON_COLS] = {
    {
        {   /* [0][0] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 45.0f, 109.0f,
            /* spriteNo */ 0,
            /* onSelect */ PracticeMenuEnter_8c01f114,
            /* courseId */ 0,
        },
        {   /* [0][1] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 110.0f, 109.0f,
            /* spriteNo */ 0,
            /* onSelect */ SystemMenuEnter_8c01ba64,
            /* courseId */ 0,
        },
        {   /* [0][2] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 190.0f, 109.0f,
            /* spriteNo */ 11,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 0,
        },
        {   /* [0][3] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 284.0f, 109.0f,
            /* spriteNo */ 12,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 3,
        },
        {   /* [0][4] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 377.0f, 109.0f,
            /* spriteNo */ 13,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 6,
        },
    },
    {
        {   /* [1][0] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 45.0f, 182.0f,
            /* spriteNo */ 0,
            /* onSelect */ ProfileFileEnter_8c01d1c4,
            /* courseId */ 0,
        },
        {   /* [1][1] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 109.0f, 182.0f,
            /* spriteNo */ 0,
            /* onSelect */ AlbumEnter_8c01d6e2,
            /* courseId */ 0,
        },
        {   /* [1][2] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 190.0f, 182.0f,
            /* spriteNo */ 14,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 9,
        },
        {   /* [1][3] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 285.0f, 182.0f,
            /* spriteNo */ 15,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 12,
        },
        {   /* [1][4] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 378.0f, 182.0f,
            /* spriteNo */ 16,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 15,
        },
    },
    {
        {   /* [2][0] */
            /* enabled  */ 0,
            /* unlocked */ 0,
            /* x, y     */ 44.0f, 256.0f,
            /* spriteNo */ 0,
            /* onSelect */ NULL,
            /* courseId */ 0,
        },
        {   /* [2][1] */
            /* enabled  */ 0,
            /* unlocked */ 0,
            /* x, y     */ 108.0f, 256.0f,
            /* spriteNo */ 0,
            /* onSelect */ NULL,
            /* courseId */ 0,
        },
        {   /* [2][2] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 191.0f, 256.0f,
            /* spriteNo */ 17,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 18,
        },
        {   /* [2][3] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 285.0f, 256.0f,
            /* spriteNo */ 18,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 21,
        },
        {   /* [2][4] */
            /* enabled  */ 1,
            /* unlocked */ 1,
            /* x, y     */ 378.0f, 256.0f,
            /* spriteNo */ 19,
            /* onSelect */ courseMenuConfirmInit_8c0184cc,
            /* courseId */ 24,
        },
    },
};

STATIC InstructorLine init_seqStoryIntro_8c0445d0[] = {
    { MSG_SEQ_STORY_INTRO_01, 1 },
    { MSG_SEQ_STORY_INTRO_02, 0 },
    { MSG_SEQ_STORY_INTRO_03, 0 },
    { MSG_SEQ_STORY_INTRO_04, 0 },
    { MSG_SEQ_STORY_INTRO_05, 0 },
    { MSG_SEQ_STORY_INTRO_06, 0 },
    { MSG_SEQ_STORY_INTRO_07, 0 },
    { MSG_SEQ_STORY_INTRO_08, 0 },
    { MSG_SEQ_STORY_INTRO_09, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqSuccessPerfect_8c044620[] = {
    { MSG_SEQ_SUCCESS_PERFECT_01, 0 },
    { MSG_SEQ_SUCCESS_PERFECT_02, 0 },
    { MSG_SEQ_SUCCESS_PERFECT_03, 2 },
    { MSG_SEQ_SUCCESS_PERFECT_04, 2 },
    { MSG_SEQ_SUCCESS_PERFECT_05, 3 },
    { "", 0 },
};

STATIC InstructorLine init_seqSuccessHigh_8c044650[] = {
    { MSG_SEQ_SUCCESS_HIGH_01, 0 },
    { MSG_SEQ_SUCCESS_HIGH_02, 0 },
    { MSG_SEQ_SUCCESS_HIGH_03, 0 },
    { MSG_SEQ_SUCCESS_HIGH_04, 2 },
    { MSG_SEQ_SUCCESS_HIGH_05, 3 },
    { "", 0 },
};

STATIC InstructorLine init_seqSuccessNormal_8c044680[] = {
    { MSG_SEQ_SUCCESS_HIGH_01, 0 },
    { MSG_SEQ_SUCCESS_NORMAL_02, 0 },
    { MSG_SEQ_SUCCESS_NORMAL_03, 0 },
    { MSG_SEQ_SUCCESS_NORMAL_04, 0 },
    { MSG_SEQ_SUCCESS_NORMAL_05, 2 },
    { MSG_SEQ_SUCCESS_NORMAL_06, 3 },
    { "", 0 },
};

STATIC InstructorLine init_seqFailureFinal_8c0446b8[] = {
    { MSG_SEQ_FAILURE_FINAL_01, 0 },
    { MSG_SEQ_FAILURE_FINAL_02, 1 },
    { MSG_SEQ_FAILURE_FINAL_03, 1 },
    { MSG_SEQ_FAILURE_FINAL_04, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqFreeRunIntro_8c0446e0[] = {
    { MSG_SEQ_FREE_RUN_INTRO_01, 0 },
    { MSG_SEQ_FREE_RUN_INTRO_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqStoryChooseCourse_8c0446f8[] = {
    { MSG_SEQ_STORY_CHOOSE_COURSE_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqGoodPractice_8c044708[] = {
    { MSG_SEQ_GOOD_PRACTICE_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqSuccess_8c044718[] = {
    { MSG_SEQ_SUCCESS_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqAwardBadgeGold_8c044728[] = {
    { MSG_SEQ_AWARD_BADGE_GOLD_01, 0 },
    { MSG_SEQ_AWARD_BADGE_GOLD_02, 0 },
    { MSG_SEQ_AWARD_BADGE_GOLD_03, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqAwardBadgeSilver_8c044748[] = {
    { MSG_SEQ_AWARD_BADGE_SILVER_01, 1 },
    { MSG_SEQ_AWARD_BADGE_SILVER_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqAwardBadgeBronze_8c044760[] = {
    { MSG_SEQ_AWARD_BADGE_BRONZE_01, 1 },
    { MSG_SEQ_AWARD_BADGE_BRONZE_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqFailureRetry_8c044778[] = {
    { MSG_SEQ_FAILURE_RETRY_01, 0 },
    { MSG_SEQ_FAILURE_RETRY_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqCourseUnlocked_8c044790[] = {
    { MSG_SEQ_COURSE_UNLOCKED_01, 0 },
    { MSG_SEQ_COURSE_UNLOCKED_02, 0 },
    { MSG_SEQ_COURSE_UNLOCKED_03, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqPassengerLetter_8c0447b0[] = {
    { MSG_SEQ_PASSENGER_LETTER_01, 0 },
    { MSG_SEQ_PASSENGER_LETTER_02, 0 },
    { MSG_SEQ_PASSENGER_LETTER_03, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqCourseLocked_8c0447d0[] = {
    { MSG_SEQ_COURSE_LOCKED_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqForcePractice_8c0447e0[] = {
    { MSG_SEQ_FORCE_PRACTICE_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqFinalDay_8c0447f0[] = {
    { MSG_SEQ_FINAL_DAY_01, 0 },
    { MSG_SEQ_FINAL_DAY_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonIntro_8c044808[] = {
    { MSG_SEQ_LESSON_INTRO_01, 0 },
    { MSG_SEQ_LESSON_INTRO_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonComplete_8c044820[] = {
    { MSG_SEQ_LESSON_COMPLETE_01, 0 },
    { MSG_SEQ_LESSON_COMPLETE_02, 0 },
    { MSG_SEQ_LESSON_COMPLETE_03, 0 },
    { MSG_SEQ_LESSON_COMPLETE_04, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonNext_8c044848[] = {
    { MSG_SEQ_LESSON_NEXT_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonRetry_8c044858[] = {
    { MSG_SEQ_LESSON_RETRY_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonTips_8c044868[] = {
    { MSG_SEQ_LESSON_TIPS_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonWarning_8c044878[] = {
    { MSG_SEQ_LESSON_WARNING_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonChoose_8c044888[] = {
    { MSG_SEQ_LESSON_CHOOSE_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqScoreRecord_8c044898[] = {
    { MSG_SEQ_SCORE_RECORD_01, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonFinalDay_8c0448a8[] = {
    { MSG_SEQ_LESSON_FINAL_DAY_01, 0 },
    { MSG_SEQ_LESSON_FINAL_DAY_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonPerfect_8c0448c0[] = {
    { MSG_SEQ_LESSON_PERFECT_01, 0 },
    { MSG_SEQ_LESSON_PERFECT_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonGood_8c0448d8[] = {
    { MSG_SEQ_LESSON_GOOD_01, 0 },
    { MSG_SEQ_LESSON_GOOD_02, 0 },
    { MSG_SEQ_LESSON_GOOD_03, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonPass_8c0448f8[] = {
    { MSG_SEQ_LESSON_PASS_01, 0 },
    { MSG_SEQ_LESSON_PASS_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonFailMinor_8c044910[] = {
    { MSG_SEQ_LESSON_FAIL_MINOR_01, 1 },
    { MSG_SEQ_LESSON_FAIL_MINOR_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqLessonFailMajor_8c044928[] = {
    { MSG_SEQ_LESSON_FAIL_MAJOR_01, 1 },
    { MSG_SEQ_LESSON_FAIL_MAJOR_02, 1 },
    { MSG_SEQ_LESSON_FAIL_MAJOR_03, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqCollisionCarMinor_8c044948[] = {
    { MSG_SEQ_COLLISION_CAR_MINOR_01, 1 },
    { MSG_SEQ_COLLISION_CAR_MINOR_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqCollisionCarMedium_8c044960[] = {
    { MSG_SEQ_COLLISION_CAR_MEDIUM_01, 1 },
    { MSG_SEQ_COLLISION_CAR_MEDIUM_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqCollisionCarSevere_8c044978[] = {
    { MSG_SEQ_COLLISION_CAR_SEVERE_01, 1 },
    { MSG_SEQ_COLLISION_CAR_MEDIUM_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqCollisionCarFatal_8c044990[] = {
    { MSG_SEQ_COLLISION_CAR_FATAL_01, 1 },
    { MSG_SEQ_COLLISION_CAR_FATAL_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqCollisionWallMinor_8c0449a8[] = {
    { MSG_SEQ_COLLISION_WALL_MINOR_01, 1 },
    { MSG_SEQ_COLLISION_CAR_MEDIUM_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqCollisionWallMedium_8c0449c0[] = {
    { MSG_SEQ_COLLISION_WALL_MEDIUM_01, 1 },
    { MSG_SEQ_COLLISION_CAR_MEDIUM_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqCollisionWallSevere_8c0449d8[] = {
    { MSG_SEQ_COLLISION_WALL_SEVERE_01, 1 },
    { MSG_SEQ_COLLISION_CAR_FATAL_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqNearMissPedestrian_8c0449f0[] = {
    { MSG_SEQ_NEAR_MISS_PEDESTRIAN_01, 1 },
    { MSG_SEQ_NEAR_MISS_PEDESTRIAN_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqOffCourseMinor_8c044a08[] = {
    { MSG_SEQ_OFF_COURSE_MINOR_01, 1 },
    { MSG_SEQ_OFF_COURSE_MINOR_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqOffCourseMedium_8c044a20[] = {
    { MSG_SEQ_OFF_COURSE_MINOR_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqOffCourseMajor_8c044a30[] = {
    { MSG_SEQ_OFF_COURSE_MINOR_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqSpeedingMinor_8c044a40[] = {
    { MSG_SEQ_SPEEDING_MINOR_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqSpeedingMajor_8c044a50[] = {
    { MSG_SEQ_SPEEDING_MAJOR_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqWrongLane_8c044a60[] = {
    { MSG_SEQ_WRONG_LANE_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqLaneStraddle_8c044a70[] = {
    { MSG_SEQ_LANE_STRADDLE_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqNoSignal_8c044a80[] = {
    { MSG_SEQ_NO_SIGNAL_01, 1 },
    { MSG_SEQ_NO_SIGNAL_02, 1 },
    { MSG_SEQ_NO_SIGNAL_03, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqNoSignalTurn_8c044aa0[] = {
    { MSG_SEQ_NO_SIGNAL_TURN_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqBlank_8c044ab0[] = {
    { "", 0 },
};

STATIC InstructorLine init_seqSignalViolation_8c044ab8[] = {
    { MSG_SEQ_SIGNAL_VIOLATION_01, 1 },
    { MSG_SEQ_SIGNAL_VIOLATION_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqBadStopLine_8c044ad0[] = {
    { MSG_SEQ_BAD_STOP_LINE_01, 1 },
    { MSG_SEQ_BAD_STOP_LINE_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqIllegalLaneChange_8c044ae8[] = {
    { MSG_SEQ_ILLEGAL_LANE_CHANGE_01, 1 },
    { MSG_SEQ_ILLEGAL_LANE_CHANGE_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqBlockIntersection_8c044b00[] = {
    { MSG_SEQ_BLOCK_INTERSECTION_01, 1 },
    { MSG_SEQ_BLOCK_INTERSECTION_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqWrongWay_8c044b18[] = {
    { MSG_SEQ_WRONG_WAY_01, 1 },
    { MSG_SEQ_WRONG_WAY_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqRapidAccel_8c044b30[] = {
    { MSG_SEQ_RAPID_ACCEL_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqHardBrake_8c044b40[] = {
    { MSG_SEQ_HARD_BRAKE_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqSwerving_8c044b50[] = {
    { MSG_SEQ_SWERVING_01, 1 },
    { MSG_SEQ_SWERVING_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqMissedStop_8c044b68[] = {
    { MSG_SEQ_MISSED_STOP_01, 1 },
    { MSG_SEQ_MISSED_STOP_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqBadStopPosition1_8c044b80[] = {
    { MSG_SEQ_BAD_STOP_POSITION1_01, 1 },
    { MSG_SEQ_BAD_STOP_POSITION1_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqBadStopPosition2_8c044b98[] = {
    { MSG_SEQ_BAD_STOP_POSITION1_01, 1 },
    { MSG_SEQ_BAD_STOP_POSITION1_02, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqTimeManagement_8c044bb0[] = {
    { MSG_SEQ_TIME_MANAGEMENT_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqAnnouncement_8c044bc0[] = {
    { MSG_SEQ_ANNOUNCEMENT_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqDoorOperation_8c044bd0[] = {
    { MSG_SEQ_DOOR_OPERATION_01, 1 },
    { "", 0 },
};

STATIC InstructorLine init_seqFreeRunIntro2_8c044be0[] = {
    { MSG_SEQ_FREE_RUN_INTRO2_01, 0 },
    { MSG_SEQ_FREE_RUN_INTRO2_02, 0 },
    { "", 0 },
};

STATIC InstructorLine init_seqFreeRunChooseCourse_8c044bf8[] = {
    { MSG_SEQ_FREE_RUN_CHOOSE_COURSE_01, 0 },
    { "", 0 },
};

#if REV_A_CHANGE_TRIAL_VERSION_DIALOG
/* Left over from the trial version. */
STATIC InstructorLine init_seqTrialVersion_8c044d68[] = {
    { MSG_SEQ_STORY_INTRO_01, 1 },
    { MSG_SEQ_TRIAL_VERSION_01, 0 },
    { MSG_SEQ_TRIAL_VERSION_02, 0 },
    { "", 0 },
};
#endif

InstructorLine *init_instructorDialogs_8c044c08[] = {
    init_seqStoryIntro_8c0445d0,
    init_seqSuccessPerfect_8c044620,
    init_seqSuccessHigh_8c044650,
    init_seqSuccessNormal_8c044680,
    init_seqFailureFinal_8c0446b8,
    init_seqFreeRunIntro_8c0446e0,
    init_seqStoryChooseCourse_8c0446f8,
    init_seqGoodPractice_8c044708,
    init_seqSuccess_8c044718,
    init_seqAwardBadgeGold_8c044728,
    init_seqAwardBadgeSilver_8c044748,
    init_seqAwardBadgeBronze_8c044760,
    init_seqFailureRetry_8c044778,
    init_seqCourseUnlocked_8c044790,
    init_seqPassengerLetter_8c0447b0,
    init_seqCourseLocked_8c0447d0,
    init_seqForcePractice_8c0447e0,
    init_seqFinalDay_8c0447f0,
    init_seqLessonIntro_8c044808,
    init_seqLessonComplete_8c044820,
    init_seqLessonNext_8c044848,
    init_seqLessonRetry_8c044858,
    init_seqLessonTips_8c044868,
    init_seqLessonWarning_8c044878,
    init_seqLessonChoose_8c044888,
    init_seqScoreRecord_8c044898,
    init_seqLessonFinalDay_8c0448a8,
    init_seqLessonPerfect_8c0448c0,
    init_seqLessonGood_8c0448d8,
    init_seqLessonPass_8c0448f8,
    init_seqLessonFailMinor_8c044910,
    init_seqLessonFailMajor_8c044928,
    init_seqCollisionCarMinor_8c044948,
    init_seqCollisionCarMedium_8c044960,
    init_seqCollisionCarSevere_8c044978,
    init_seqCollisionCarFatal_8c044990,
    init_seqCollisionWallMinor_8c0449a8,
    init_seqCollisionWallMedium_8c0449c0,
    init_seqCollisionWallSevere_8c0449d8,
    init_seqNearMissPedestrian_8c0449f0,
    init_seqOffCourseMinor_8c044a08,
    init_seqOffCourseMedium_8c044a20,
    init_seqOffCourseMajor_8c044a30,
    init_seqSpeedingMinor_8c044a40,
    init_seqSpeedingMajor_8c044a50,
    init_seqWrongLane_8c044a60,
    init_seqLaneStraddle_8c044a70,
    init_seqNoSignal_8c044a80,
    init_seqNoSignalTurn_8c044aa0,
    init_seqBlank_8c044ab0,
    init_seqSignalViolation_8c044ab8,
    init_seqBadStopLine_8c044ad0,
    init_seqIllegalLaneChange_8c044ae8,
    init_seqBlockIntersection_8c044b00,
    init_seqWrongWay_8c044b18,
    init_seqRapidAccel_8c044b30,
    init_seqHardBrake_8c044b40,
    init_seqSwerving_8c044b50,
    init_seqMissedStop_8c044b68,
    init_seqBadStopPosition1_8c044b80,
    init_seqBadStopPosition2_8c044b98,
    init_seqTimeManagement_8c044bb0,
    init_seqAnnouncement_8c044bc0,
    init_seqDoorOperation_8c044bd0,
    init_seqFreeRunIntro2_8c044be0,
    init_seqFreeRunChooseCourse_8c044bf8,
#if REV_A_CHANGE_TRIAL_VERSION_DIALOG
    init_seqTrialVersion_8c044d68,
#endif
};

// 30 days -> course variant index (0-2)
STATIC Uint8 init_courseVariants_8c044d10[30] = {
    0, 0, 1, 2, 2, 0, 0,
    1, 1, 0, 2, 2, 0, 1,
    2, 1, 0, 2, 2, 0, 1,
    1, 2, 0, 2, 2, 0, 1,
    1, 0
};

// 3 routes -> 3 departure slots -> hh, mm
STATIC Uint8 init_routeInfoTime_8c044d2e[3 * 3 * 2] = {
    12, 28,
    16, 52,
    20, 36,

    12, 05,
    16, 44,
    20, 48,

    12, 46,
    17, 04,
    19, 22
};

STATIC ResourceGroupInfo init_courseResourceGroup_8c044d40 = {
    "corse_parts.dat",
    "course.dat",
    "corse.pvm",
    4
};
