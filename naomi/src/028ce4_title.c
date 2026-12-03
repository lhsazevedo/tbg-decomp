/* @unit Title */
/* 8c028ce4: NAOMI-only, replaces DC's title (015ab8). */
#include <shinobi.h>
#include "028ce4_title.h"
#include <stdlib.h>
#include "includes.h"
#include "0100bc_sound.h"
#include "011120_asset_queues.h"
#include "012324_io.h"
#include "0129cc_game.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "014f54_sprite.h"
#include "015ab8_title.h"
#include "01594c_attract.h"
#include "01614c_replay_menu.h"
#include "016d2c_course_menu.h"
#include "0193c8_vm_select.h"
#include "022464_render.h"
#include "0275ac_quad_sprite.h"
#include "02a9fc_message_box.h"
#include "02c884_stop.h"
#include "0475c4.h"
#include "1ba1c8_globals.h"

/* ====================
 * Type Declarations
 * ====================
 */

/* Embedded by the screens; each uses its own fields. */
typedef struct {
    int kind_0x00;
    int dir_0x04;
    /* the name entry wheel's first letter, 0-30 */
    int first_0x08;
    int counter_0x0c;
    int duration_0x10;
    float value_0x14;
    float value_0x18;
    float value_0x1c;
} ScreenMotion;

typedef struct {
    /* init_rankingModes_8c062044's: 0 fade in, 1 rows slide in, 2 shown,
       3 rows slide out */
    int mode_0x00;
    int alpha_0x04;
    int timer_0x08;
    int table_0x0c;
    int highlight_0x10;
    ScreenMotion bg_0x14;
    ScreenMotion rows_0x34;
    float rowX_0x54[10];
    /* player 0's at the start: a credit or coin since ends it */
    int remain_0x7c;
    int credit_0x80;
} RankingScreen;

typedef struct {
    int count_0x00;
    /* 0-25 A-Z, -1 none */
    Sint8 letters_0x04[3];
    /* the pedal is still down since it last acted */
    Uint8 accelHeld_0x07;
    Uint8 brakeHeld_0x08;
} NameInput;

/* The steering past them turns the name entry wheel. */
typedef struct {
    Uint8 left_0x00;
    Uint8 right_0x01;
    Uint8 accel_0x02;
    Uint8 brake_0x03;
} WheelThresholds;

/* The name entry screen. */
typedef struct {
    /* init_nameEntryModes_8c06208c's: 0 loading, 1 fade in, 2 input,
       3 confirm, 4 fade out */
    int mode_0x00;
    int table_0x04;
    int place_0x08;
    int alpha_0x0c;
    Uint32 playMode_0x10;
    WheelThresholds thresholds_0x14;
    ScreenMotion wheel_0x18;
    ScreenMotion blink_0x38;
    ScreenMotion timer_0x58;
    int field_0x78[16];
    NameInput input_0xb8;
} NameEntry;

/* Which of three object layouts each course loads next. */
typedef struct {
    /* a byte each, low to high: courses 1, 0, 2, 3 */
    Uint32 variants_0x00;
    int course_0x04;
} CourseVariants;

/* The course's stops on its route map. kind_0x0c: 0 before the run (the
 * first stop blinking), 1 after a run that ended partway (the stops reached,
 * the next blinking), 2 after an arcade run's last stop. */
typedef struct {
    ResourceGroup group_0x00;
    int kind_0x0c;
    int mode_0x10;
    int blink_0x14;
    int timer_0x18;
    int field_0x1c;
    /* the route map slides up to its place */
    int mapY_0x20;
} StopMap;

/* course.pvr and its course.bin of quad sprites. */
typedef struct {
    void *data_0x00;
    NJS_TEXLIST *texlist_0x04;
    NJS_TEXNAME *texname_0x08;
} CourseSheet;

/* Moves between the course select's four panels over 12 frames. */
typedef struct {
    int course_0x00;
    /* also sprite 8's frame */
    int moving_0x04;
    /* 0 to the next course, 1 to the previous */
    int dir_0x08;
    int frame_0x0c;
    /* frames before the steering moves it again */
    int cooldown_0x10;
    int blink_0x14;
} CourseCursor;

/* The course select. */
typedef struct {
    CourseSheet sheet_0x00;
    int mode_0x0c;
    /* frames left to choose */
    int timer_0x10;
    CourseCursor cursor_0x14;
    int steerLeft_0x2c;
    int steerRight_0x30;
    int accel_0x34;
    CabinetTexture tex_0x38;
    /* the cart's file 12 */
    void *texData_0x78;
} CourseSelect;

typedef int (*RowFilter)(RankingScreen *screen, int row);
typedef int (*RankingMode)(RankingScreen *screen);
typedef void (*WheelMode)(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha);
typedef int (*NameEntryMode)(NameEntry *entry);
typedef int (*StopMapMode)(StopMap *map);
typedef void (*StopMapOverlay)(StopMap *map);
typedef int (*CourseSelectMode)(CourseSelect *select);
typedef void (*CursorOverlay)(CourseSelect *select);
typedef void (*CoinStatusDraw)(int layout);
typedef void (*TitleState)(Task *task, void *state);

/* ====================
 * Non-initialized Globals
 * ====================
 */

int var_loadingStarted_8c1d90a4;
MenuState var_menuState_8c1bc7a8;
Uint32 var_gameStarted_8c1d9128;
STATIC QuadSheet var_rankingSheet_8c1d912c;
STATIC CourseVariants var_courseVariants_8c1d9138;
/* the cart's file 15 */
STATIC CabinetTexture var_promptTexture_8c1d9140;
STATIC void *var_promptTexData_8c1d9180;

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC int rowSlideOut_8c028ce4(RankingScreen *screen, int row);
STATIC int rowSlideIn_8c028d60(RankingScreen *screen, int row);
STATIC int rowShown_8c028e00(RankingScreen *screen, int row);
STATIC int rankingFadeIn_8c029398(RankingScreen *screen);
STATIC int rankingSlideIn_8c029334(RankingScreen *screen);
STATIC int rankingShown_8c0292d0(RankingScreen *screen);
STATIC int rankingSlideOut_8c02920c(RankingScreen *screen);
STATIC void wheelScrollLeft_8c029966(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha);
STATIC void wheelScrollRight_8c0299de(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha);
STATIC void wheelIdle_8c029a56(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha);
STATIC void wheelSettle_8c029b72(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha);
STATIC int nameEntryFadeOut_8c029caa(NameEntry *entry);
STATIC int nameEntryConfirm_8c029d40(NameEntry *entry);
STATIC int nameEntryInput_8c029e5c(NameEntry *entry);
STATIC int nameEntryFadeIn_8c02a02a(NameEntry *entry);
STATIC int nameEntryLoading_8c02a070(NameEntry *entry);
STATIC void drawMap_8c02a4e6(StopMap *map);
STATIC int stopMapLoading_8c02a588(StopMap *map);
STATIC int stopMapStart_8c02a732(StopMap *map);
STATIC int stopMapReached_8c02a934(StopMap *map);
STATIC int stopMapCleared_8c02aad4(StopMap *map);
STATIC int stopMapFadeOut_8c02ab1e(StopMap *map);
STATIC void moveCursor_8c02b0e8(CourseSelect *select);
STATIC void drawCursor_8c02b2ec(CourseSelect *select);
STATIC int courseSelectFadeOut_8c02b510(CourseSelect *select);
STATIC int courseSelectInput_8c02b5c8(CourseSelect *select);
STATIC int courseSelectFadeIn_8c02b61c(CourseSelect *select);
STATIC int courseSelectLoading_8c02b674(CourseSelect *select);
STATIC void drawFreePlay_8c02bbfc(int layout);
STATIC void drawCoinPlay_8c02bcce(int layout);
STATIC void titleLoading_8c02bd74(Task *task, void *state);
STATIC void exportWarning_8c02bdf4(Task *task, void *state);
STATIC void firstLogoFadeIn_8c02beac(Task *task, void *state);
STATIC void firstLogoShown_8c02bee4(Task *task, void *state);
STATIC void firstLogoFadeOut_8c02bf20(Task *task, void *state);
STATIC void secondLogoFadeIn_8c02bf5a(Task *task, void *state);
STATIC void secondLogoShown_8c02bf8a(Task *task, void *state);
STATIC void secondLogoFadeOut_8c02bfc6(Task *task, void *state);
STATIC void thirdLogoFadeIn_8c02c000(Task *task, void *state);
STATIC void thirdLogoShown_8c02c030(Task *task, void *state);
STATIC void thirdLogoFadeOut_8c02c06c(Task *task, void *state);
STATIC void titleFadeIn_8c02c0b8(Task *task, void *state);
STATIC void busSlide_8c02c134(Task *task, void *state);
STATIC void flagReveal_8c02c1ac(Task *task, void *state);
STATIC void titleFadeInDirect_8c02c220(Task *task, void *state);
STATIC void pressStart_8c02c320(Task *task, void *state);
STATIC void startPressed_8c02c450(Task *task, void *state);
STATIC void startPressedFadeOut_8c02c4ce(Task *task, void *state);
STATIC void timeOut_8c02c580(Task *task, void *state);

/* ====================
 * Initialized Globals
 * ====================
 */

/* Whether each row is drawn yet, by RankingScreen's mode. */
STATIC RowFilter init_rowFilters_8c062034[4] = {
    rowShown_8c028e00,
    rowSlideIn_8c028d60,
    rowShown_8c028e00,
    rowSlideOut_8c028ce4,
};

/* A frame of each RankingScreen mode; nonzero when done. */
STATIC RankingMode init_rankingModes_8c062044[4] = {
    rankingFadeIn_8c029398,
    rankingSlideIn_8c029334,
    rankingShown_8c0292d0,
    rankingSlideOut_8c02920c,
};

/* The name entry wheel's nine letters. */
STATIC float init_letterX_8c062054[9] = {-64.0f, 16.0f, 96.0f, 176.0f, 280.0f, 384.0f, 464.0f, 544.0f, 624.0f};

/* A frame of each wheel kind. */
STATIC WheelMode init_wheelModes_8c062078[5] = {
    wheelScrollLeft_8c029966,
    wheelScrollRight_8c0299de,
    wheelSettle_8c029b72,
    wheelIdle_8c029a56,
    NULL,
};

/* A frame of each NameEntry mode; nonzero when done. */
STATIC NameEntryMode init_nameEntryModes_8c06208c[5] = {
    nameEntryLoading_8c02a070,
    nameEntryFadeIn_8c02a02a,
    nameEntryInput_8c029e5c,
    nameEntryConfirm_8c029d40,
    nameEntryFadeOut_8c029caa,
};

STATIC char *init_nameEntryTextures_8c0620a0[2] = {"name_entry.pvr", "name_entry2.pvr"};

/* Drawn over StopMap kinds 1 and 2 for their last 120 frames. */
STATIC StopMapOverlay init_stopMapOverlays_8c0620a8[2] = {drawMap_8c02a4e6, NULL};

/* A frame of each StopMap mode, by kind; nonzero when done. */
STATIC StopMapMode init_stopMapStartModes_8c0620b0[3] = {
    stopMapLoading_8c02a588,
    stopMapStart_8c02a732,
    stopMapFadeOut_8c02ab1e,
};
STATIC StopMapMode init_stopMapReachedModes_8c0620bc[3] = {
    stopMapLoading_8c02a588,
    stopMapReached_8c02a934,
    stopMapFadeOut_8c02ab1e,
};
STATIC StopMapMode init_stopMapClearedModes_8c0620c8[3] = {
    stopMapLoading_8c02a588,
    stopMapCleared_8c02aad4,
    stopMapFadeOut_8c02ab1e,
};
STATIC StopMapMode *init_stopMapModes_8c0620d4[3] = {
    init_stopMapStartModes_8c0620b0,
    init_stopMapReachedModes_8c0620bc,
    init_stopMapClearedModes_8c0620c8,
};

/* By CourseCursor's moving_0x04. */
STATIC CursorOverlay init_cursorOverlays_8c0620e0[2] = {drawCursor_8c02b2ec, moveCursor_8c02b0e8};

/* A frame of each CourseSelect mode; nonzero when done. */
STATIC CourseSelectMode init_courseSelectModes_8c0620e8[4] = {
    courseSelectLoading_8c02b674,
    courseSelectFadeIn_8c02b61c,
    courseSelectInput_8c02b5c8,
    courseSelectFadeOut_8c02b510,
};

/* ====================
 * Functions
 * ====================
 */

STATIC int rowSlideOut_8c028ce4(RankingScreen *screen, int row) {
    ScreenMotion *rows = &screen->rows_0x34;
    float t;

    if (row == 0) {
        rows->value_0x18 += 1.1f;
    }
    t = rows->value_0x18 - row * 10.0f;
    if (t > 80.0f) {
        t = 80.0f;
    }
    if (t >= 0.0f) {
        screen->rowX_0x54[row] -= rows->value_0x14 * njCos((int) (t * 65536.0f / 360.0f));
    }
    return 1;
}

STATIC int rowSlideIn_8c028d60(RankingScreen *screen, int row) {
    ScreenMotion *rows = &screen->rows_0x34;
    float t;

    if (row == 0) {
        rows->value_0x18 += 1.1f;
    }
    t = rows->value_0x18 - row * 10.0f;
    if (t < 0.0f) {
        return 0;
    }
    if (t > 80.0f) {
        t = 80.0f;
    }
    screen->rowX_0x54[row] -= rows->value_0x14 * njCos((int) (t * 65536.0f / 360.0f));
    if (screen->rowX_0x54[row] < 0.0f) {
        screen->rowX_0x54[row] = 0.0f;
    }
    return 1;
}

STATIC int rowShown_8c028e00(RankingScreen *screen, int row) {
    return 1;
}

STATIC void drawRows_8c028e04(RankingScreen *screen) {
    ScreenMotion *rows = &screen->rows_0x34;
    int stageSprites[2] = {9, 4};
    int stageSprite = stageSprites[screen->table_0x0c];
    CabinetRankEntry *entry = IoGetRanking_8c0249d0(screen->table_0x0c);
    int row;
    float y;
    float rowY;
    int x;
    int i;

    for (row = 0, y = 0.0f; row < 10; row++, y += 32.0f) {
        if (!init_rowFilters_8c062034[screen->mode_0x00](screen, row)) {
            return;
        }
        x = (int) screen->rowX_0x54[row];
        rowY = y + 112.0f;
        if (screen->highlight_0x10 == row && screen->mode_0x00 == 2) {
            if (++rows->counter_0x0c < 10) {
                QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 15, 0, 32.0f, rowY, 0.4f);
                QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 15, 0, 576.0f, rowY, 0.4f);
            } else if (rows->counter_0x0c > 15) {
                rows->counter_0x0c = 0;
            }
        }
        if (entry->rank_0x00 >= 10) {
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 11, 0, x + 88.0f, rowY, 0.4f);
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 11, 1, x + 64.0f, rowY, 0.4f);
        } else {
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 11, entry->rank_0x00, x + 88.0f, rowY, 0.4f);
        }
        for (i = 0; i < 3; i++) {
            if ((Sint8) entry->name_0x01[i] == -1) {
                break;
            }
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 12, (Sint8) entry->name_0x01[i],
                                    x + i * 24.0f + 136.0f, rowY, 0.4f);
        }
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, stageSprite, entry->stage_0x04, x + 246.0f,
                                rowY, 0.4f);
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 13, 0, x + 496.0f, y + 120.0f, 0.4f);
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 17, entry->score_0x08 % 10, x + 560.0f, y + 120.0f,
                                0.4f);
        if (entry->score_0x08 >= 10) {
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 17, entry->score_0x08 % 100 / 10,
                                    x + 544.0f, y + 120.0f, 0.4f);
        }
        if (entry->score_0x08 >= 100) {
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 17, entry->score_0x08 / 100, x + 528.0f,
                                    y + 120.0f, 0.4f);
        }
        entry++;
    }
}

STATIC void scrollBackground_8c029080(RankingScreen *screen) {
    ScreenMotion *bg = &screen->bg_0x14;
    if ((bg->value_0x18 += 1.0f) > 288.0f) {
        bg->value_0x18 = 0.0f;
    }
    if ((bg->value_0x1c += 3.0f) >= 96.0f) {
        bg->value_0x1c = 0.0f;
    }
}

STATIC void drawLabels_8c0290b8(RankingScreen *screen) {
    int sprites[8] = {16, 18, 19, 20, 21, 10, 2, 2};
    NJS_POINT2 positions[8] = {
        {200.0f, 8.0f},  {80.0f, 80.0f},  {152.0f, 80.0f}, {306.0f, 80.0f},
        {484.0f, 80.0f}, {471.0f, 23.0f}, {37.0f, 107.0f}, {37.0f, 441.0f},
    };
    int i;

    njSetQuadTextureColor((screen->alpha_0x04 << 24) | 0xffffff);
    for (i = 0; i < 8; i++) {
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, sprites[i], 0, positions[i].x, positions[i].y,
                                0.4f);
    }
    QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 14, screen->table_0x0c, 472.0f, 24.0f, 0.4f);
}

STATIC void drawBackground_8c029148(RankingScreen *screen) {
    ScreenMotion *bg = &screen->bg_0x14;
    njSetQuadTexture(1, (screen->alpha_0x04 << 24) | 0xffffff);
    QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 8, 0, bg->value_0x1c, bg->value_0x18, 0.3f);
    if (screen->mode_0x00 < 1) {
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 8, 0, 0.0f, 0.0f, 0.3f);
    } else {
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 8, 0, bg->value_0x1c + -416.0f,
                                bg->value_0x18 + -384.0f, 0.3f);
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 8, 0, bg->value_0x1c + 160.0f,
                                bg->value_0x18 + -384.0f, 0.3f);
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 8, 0, bg->value_0x1c + -576.0f,
                                bg->value_0x18, 0.3f);
    }
    njSetQuadTexture(0, (screen->alpha_0x04 << 24) | 0xffffff);
}

STATIC int rankingSlideOut_8c02920c(RankingScreen *screen) {
    if (!var_isFading_8c226568) {
        return 1;
    }
    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawLabels_8c0290b8(screen);
    drawBackground_8c029148(screen);
    drawRows_8c028e04(screen);
    njQuadTextureEnd();
    scrollBackground_8c029080(screen);
    return 0;
}

STATIC int rankingShown_8c0292d0(RankingScreen *screen) {
    ScreenMotion *rows;
    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawLabels_8c0290b8(screen);
    drawBackground_8c029148(screen);
    drawRows_8c028e04(screen);
    njQuadTextureEnd();
    scrollBackground_8c029080(screen);
    if (--screen->timer_0x08 < 0) {
        rows = &screen->rows_0x34;
        RenderStartFadeOut_8c022b60(90);
        screen->mode_0x00 = 3;
        rows->value_0x18 = 0.0f;
        rows->value_0x14 = 13.0f;
    }
    return 0;
}

STATIC int rankingSlideIn_8c029334(RankingScreen *screen) {
    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawLabels_8c0290b8(screen);
    drawBackground_8c029148(screen);
    drawRows_8c028e04(screen);
    njQuadTextureEnd();
    scrollBackground_8c029080(screen);
    if (screen->rowX_0x54[9] == 0.0f) {
        screen->mode_0x00 = 2;
    }
    return 0;
}

STATIC int rankingFadeIn_8c029398(RankingScreen *screen) {
    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawLabels_8c0290b8(screen);
    drawBackground_8c029148(screen);
    if ((screen->alpha_0x04 += 5) > 0xff) {
        screen->alpha_0x04 = 0xff;
        screen->mode_0x00 = 1;
    }
    njQuadTextureEnd();
    return 0;
}

STATIC void rankingTask_8c0293dc(Task *task, void *state) {
    RankingScreen *screen = state;
    int credited = 0;

    if ((int) var_creditInfo_8c1d8d20.player_0x00[0].remain_0x04 > screen->remain_0x7c || (int) var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00 > screen->credit_0x80) {
        credited = 1;
    }
    if (init_rankingModes_8c062044[screen->mode_0x00](screen) || credited) {
        RouteFreeQuadSheet_8c026a3c(&var_rankingSheet_8c1d912c);
        ReplayMenuFreeSessionAssets_8c016182();
        if (var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00 > 0 || var_creditInfo_8c1d8d20.player_0x00[0].remain_0x04 > 0) {
            TitleStart_8c015fd6(1);
        } else {
            TitleStart_8c015fd6(0);
        }
    }
}

STATIC void initRanking_8c029448(RankingScreen *screen, int highlight, int table) {
    int i;

    memset(screen, 0, sizeof(RankingScreen));
    screen->timer_0x08 = 300;
    screen->mode_0x00 = 0;
    for (i = 0; i < 10; i++) {
        screen->rowX_0x54[i] = 640.0f;
    }
    screen->rows_0x34.value_0x14 = 13.0f;
    screen->rows_0x34.value_0x18 = 0.0f;
    screen->highlight_0x10 = highlight;
    screen->table_0x0c = table;
    screen->remain_0x7c = var_creditInfo_8c1d8d20.player_0x00[0].remain_0x04;
    screen->credit_0x80 = var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00;
}

STATIC void showRanking_8c0294e4(int mode, int highlight, int table) {
    Task *task;
    void *state;
    RankingScreen *screen;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, rankingTask_8c0293dc, &task, &state, sizeof(RankingScreen));
    screen = state;
    initRanking_8c029448(screen, highlight, table);
    IoMotorSend_8c024554(-1);
    IoRecordPlay_8c0248d8(mode);
}

/* Replaces a few words with "IMA". */
STATIC void filterName_8c02951e(NameInput *input) {
    int bad = 0;

    switch (input->letters_0x04[0]) {
        case 18:
            if (input->letters_0x04[1] == 4 && input->letters_0x04[2] == 23) {
                bad = 1;
            }
            break;
        case 23:
            if (input->letters_0x04[1] == 23 && input->letters_0x04[2] == 23) {
                bad = 1;
            } else if (input->letters_0x04[1] == 23 && input->letters_0x04[2] == -1) {
                bad = 1;
            } else if (input->letters_0x04[1] == 23 && input->letters_0x04[2] == 29) {
                bad = 1;
            } else if (input->letters_0x04[1] == 29 && input->letters_0x04[2] == 23) {
                bad = 1;
            }
            break;
    }
    if (bad == 1) {
        input->letters_0x04[0] = 8;
        input->letters_0x04[1] = 12;
        input->letters_0x04[2] = 0;
    }
}

STATIC void finishNameEntry_8c02959c(NameEntry *entry) {
    if (entry->timer_0x58.counter_0x0c > 0) {
        return;
    }
    filterName_8c02951e(&entry->input_0xb8);
    entry->mode_0x00 = 4;
    IoSetRankName_8c0246c2(entry->table_0x04, entry->place_0x08, (Uint8 *) entry->input_0xb8.letters_0x04);
    showRanking_8c0294e4(entry->playMode_0x10, entry->place_0x08, entry->table_0x04);
}

STATIC void drawName_8c0295f0(NameEntry *entry) {
    ScreenMotion *blink = &entry->blink_0x38;
    NameInput *input = &entry->input_0xb8;
    NJS_POINT2 slots[3] = {{192.0f, 400.0f}, {280.0f, 400.0f}, {368.0f, 400.0f}};
    NJS_POINT2 letters[3] = {{192.0f, 304.0f}, {280.0f, 304.0f}, {360.0f, 304.0f}};
    int i;

    njSetQuadTexture(0, (entry->alpha_0x0c << 24) | 0xffffff);
    for (i = 0; i < 3; i++) {
        if (input->letters_0x04[i] == -1) {
            if (++blink->counter_0x0c < 5) {
                QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 5, 0, slots[i].x, slots[i].y, 0.2f);
            } else if (blink->counter_0x0c > 12) {
                blink->counter_0x0c = 0;
            }
            break;
        }
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 5, 0, slots[i].x, slots[i].y, 0.2f);
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 3, input->letters_0x04[i], letters[i].x,
                                letters[i].y, 0.2f);
    }
}

STATIC void drawTimer_8c0296fc(NameEntry *entry) {
    ScreenMotion *timer = &entry->timer_0x58;
    int digits[2];
    NJS_POINT2 positions[2] = {{544.0f, 320.0f}, {496.0f, 320.0f}};
    int i;

    if (--timer->counter_0x0c < 0) {
        timer->counter_0x0c = 0;
    }
    njSetQuadTexture(0, (entry->alpha_0x0c << 24) | 0xffffff);
    digits[0] = timer->counter_0x0c / 30 % 10;
    digits[1] = timer->counter_0x0c / 30 / 10;
    for (i = 0; i < 2; i++) {
        if (timer->counter_0x0c < 300) {
            i = 1;
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 0, digits[0], positions[i].x,
                                    positions[i].y, 0.2f);
        } else {
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 0, digits[i], positions[i].x,
                                    positions[i].y, 0.2f);
        }
    }
}

STATIC void wheelStop_8c0297da(ScreenMotion *wheel) {
    wheel->kind_0x00 = 3;
    wheel->counter_0x0c = 0;
    wheel->duration_0x10 = 0;
    wheel->value_0x18 = 0.0f;
    wheel->value_0x1c = 0.0f;
    wheel->value_0x14 = 0.0f;
}

/* Frames for the next letter: 8 with the steering more than 15 past
   `threshold` in `dir`, else 16. */
STATIC int stepFrames_8c0297f4(int threshold, int steering, int dir) {
    int past;

    if (dir == 0) {
        past = steering - threshold;
    } else if (dir == 1) {
        past = threshold - steering;
    }
    if (past > 15) {
        return 8;
    }
    return 16;
}

STATIC void wheelStart_8c029818(ScreenMotion *wheel, int kind, float frames) {
    wheel->kind_0x00 = kind;
    wheel->counter_0x0c = 0;
    wheel->duration_0x10 = frames;
    wheel->value_0x1c = 80.0f / frames;
    wheel->value_0x18 = 104.0f / frames;
}

/* At the end of a step, the next letter while the steering stays past the
   threshold, else stop. */
STATIC void wheelStep_8c029868(ScreenMotion *wheel, WheelThresholds *thresholds, int dir) {
    int steering = IoGetAxis_8c024c26(0);

    if (++wheel->counter_0x0c < wheel->duration_0x10) {
        return;
    }
    switch (dir) {
        case 0:
            wheel->first_0x08 = wheel->first_0x08 + 1 >= 31 ? wheel->first_0x08 - 30 : wheel->first_0x08 + 1;
            if (thresholds->left_0x00 < steering) {
                wheelStart_8c029818(wheel, 0, stepFrames_8c0297f4(thresholds->left_0x00, steering, 0) - 5);
            } else {
                wheelStop_8c0297da(wheel);
            }
            break;
        case 1:
            if (--wheel->first_0x08 < 0) {
                wheel->first_0x08 = 30;
            }
            if (thresholds->right_0x01 > steering) {
                wheelStart_8c029818(wheel, 1, stepFrames_8c0297f4(thresholds->right_0x01, steering, 1) - 5);
            } else {
                wheelStop_8c0297da(wheel);
            }
            break;
    }
}

STATIC void setupLetter_8c029920(QuadSpritePadded *sprite, ScreenMotion *wheel, int i) {
    sprite->sheet_0x00 = var_rankingSheet_8c1d912c.data_0x08;
    sprite->sprite_0x04 = 3;
    sprite->uv_0x08 = wheel->first_0x08 + i >= 31 ? wheel->first_0x08 + i - 31 : wheel->first_0x08 + i;
    sprite->x_0x0c = init_letterX_8c062054[i];
    sprite->y_0x10 = 112.0f;
    sprite->z_0x14 = 0.2f;
    sprite->padX_0x18 = -10.0f;
    sprite->padY_0x1c = -10.0f;
}

STATIC void wheelScrollLeft_8c029966(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha) {
    QuadSpritePadded sprite;
    float dx;
    int i;

    njSetQuadTextureColor(0x80808080);
    for (i = 0; i < 9; i++) {
        setupLetter_8c029920(&sprite, wheel, i);
        switch (i) {
            case 4:
            case 3:
                dx = wheel->counter_0x0c * wheel->value_0x18;
                break;
            default:
                dx = wheel->counter_0x0c * wheel->value_0x1c;
                break;
        }
        sprite.x_0x0c -= dx;
        QuadSpriteDrawPadded_8c0275ac(&sprite);
    }
    wheelStep_8c029868(wheel, thresholds, 0);
}

STATIC void wheelScrollRight_8c0299de(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha) {
    QuadSpritePadded sprite;
    float dx;
    int i;

    njSetQuadTextureColor(0x80808080);
    for (i = 0; i < 9; i++) {
        setupLetter_8c029920(&sprite, wheel, i);
        switch (i) {
            case 4:
            case 5:
                dx = wheel->counter_0x0c * wheel->value_0x18;
                break;
            default:
                dx = wheel->counter_0x0c * wheel->value_0x1c;
                break;
        }
        sprite.x_0x0c += dx;
        QuadSpriteDrawPadded_8c0275ac(&sprite);
    }
    wheelStep_8c029868(wheel, thresholds, 1);
}

/* The middle letter pulses. */
STATIC void wheelIdle_8c029a56(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha) {
    QuadSpritePadded sprite;
    int a;
    int i;

    for (i = 0; i < 9; i++) {
        if (i != 4) {
            a = alpha - 127;
            if (a < 0) {
                a = 0;
            }
            njSetQuadTexture(0, (a << 24) | 0x808080);
            setupLetter_8c029920(&sprite, wheel, i);
            QuadSpriteDrawPadded_8c0275ac(&sprite);
            continue;
        }
        if (++wheel->counter_0x0c < 10) {
            wheel->value_0x14 += 1.0f;
        } else if (wheel->counter_0x0c < 19) {
            wheel->value_0x14 -= 1.0f;
        } else {
            wheel->counter_0x0c = 0;
        }
        njSetQuadTexture(0, (alpha << 24) | 0xffffff);
        sprite.sheet_0x00 = var_rankingSheet_8c1d912c.data_0x08;
        sprite.sprite_0x04 = 3;
        sprite.uv_0x08 = wheel->first_0x08 + i >= 31 ? wheel->first_0x08 + i - 31 : wheel->first_0x08 + i;
        sprite.x_0x0c = init_letterX_8c062054[i];
        sprite.y_0x10 = 112.0f;
        sprite.z_0x14 = 0.2f;
        sprite.padX_0x18 = wheel->value_0x14;
        sprite.padY_0x1c = wheel->value_0x14;
        QuadSpriteDrawPadded_8c0275ac(&sprite);
    }
}

/* Lets a scroll finish its letter, then idles; dir_0x04 26 stops it. */
STATIC void wheelSettle_8c029b72(ScreenMotion *wheel, WheelThresholds *thresholds, int alpha) {
    int counter;

    switch (wheel->dir_0x04) {
        case 0:
            if (wheel->first_0x08 != 26) {
                counter = wheel->counter_0x0c;
                wheelStart_8c029818(wheel, 2, 2.0f);
                wheel->counter_0x0c = counter;
                wheelScrollLeft_8c029966(wheel, thresholds, alpha);
                wheel->kind_0x00 = 2;
                return;
            }
            break;
        case 1:
            if (wheel->first_0x08 != 26) {
                counter = wheel->counter_0x0c;
                wheelStart_8c029818(wheel, 2, 2.0f);
                wheel->counter_0x0c = counter;
                wheelScrollRight_8c0299de(wheel, thresholds, alpha);
                wheel->kind_0x00 = 2;
                return;
            }
            break;
        default:
            return;
    }
    wheel->kind_0x00 = 3;
    wheelIdle_8c029a56(wheel, thresholds, alpha);
}

STATIC void drawWheel_8c029c02(NameEntry *entry) {
    init_wheelModes_8c062078[entry->wheel_0x18.kind_0x00](&entry->wheel_0x18, &entry->thresholds_0x14,
                                                         entry->alpha_0x0c);
}

STATIC void drawFrame_8c029c1a(NameEntry *entry) {
    int sprites[3] = {6, 1, 7};
    NJS_POINT2I positions[3] = {{120, 16}, {64, 320}, {0, 96}};
    int i;

    njSetQuadTexture(0, (entry->alpha_0x0c << 24) | 0xffffff);
    for (i = 0; i < 3; i++) {
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, sprites[i], 0, positions[i].x,
                                positions[i].y, 0.1f);
    }
}

STATIC int nameEntryFadeOut_8c029caa(NameEntry *entry) {
    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawFrame_8c029c1a(entry);
    drawWheel_8c029c02(entry);
    drawTimer_8c0296fc(entry);
    drawName_8c0295f0(entry);
    njQuadTextureEnd();
    if ((entry->alpha_0x0c -= 5) < 0) {
        entry->alpha_0x0c = 0;
        return 1;
    }
    return 0;
}

/* The name is full: the accelerator or the start switch accepts it, the brake
   takes its last letter back. */
STATIC int nameEntryConfirm_8c029d40(NameEntry *entry) {
    WheelThresholds *thresholds = &entry->thresholds_0x14;
    NameInput *input = &entry->input_0xb8;

    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawFrame_8c029c1a(entry);
    drawWheel_8c029c02(entry);
    drawTimer_8c0296fc(entry);
    drawName_8c0295f0(entry);
    njQuadTextureEnd();
    if (entry->wheel_0x18.kind_0x00 == 3) {
        if (thresholds->accel_0x02 < IoGetAxis_8c024c26(1) || IoGetSwitches_8c024c7e(1, 2)) {
            if (input->accelHeld_0x07 == 0) {
                filterName_8c02951e(&entry->input_0xb8);
                entry->mode_0x00 = 4;
                IoSetRankName_8c0246c2(entry->table_0x04, entry->place_0x08, (Uint8 *) input->letters_0x04);
                showRanking_8c0294e4(entry->playMode_0x10, entry->place_0x08, entry->table_0x04);
            }
        } else if (thresholds->brake_0x03 < IoGetAxis_8c024c26(2) && input->brakeHeld_0x08 == 0) {
            entry->mode_0x00 = 2;
            input->letters_0x04[input->count_0x00 - 1] = -1;
            input->brakeHeld_0x08 = 1;
            if (--input->count_0x00 < 0) {
                input->count_0x00 = 0;
            }
        }
    }
    if (thresholds->accel_0x02 > IoGetAxis_8c024c26(1)) {
        input->accelHeld_0x07 = 0;
    }
    if (thresholds->brake_0x03 > IoGetAxis_8c024c26(2)) {
        input->brakeHeld_0x08 = 0;
    }
    finishNameEntry_8c02959c(entry);
    return 0;
}

/* The steering turns the wheel, the accelerator or the start switch takes the
   middle letter (26, END, accepts the name), the brake takes one back. */
STATIC int nameEntryInput_8c029e5c(NameEntry *entry) {
    WheelThresholds *thresholds = &entry->thresholds_0x14;
    NameInput *input = &entry->input_0xb8;
    int steering;

    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawFrame_8c029c1a(entry);
    drawWheel_8c029c02(entry);
    drawTimer_8c0296fc(entry);
    drawName_8c0295f0(entry);
    njQuadTextureEnd();
    if (entry->wheel_0x18.kind_0x00 == 3) {
        steering = IoGetAxis_8c024c26(0);
        if (thresholds->right_0x01 > steering) {
            wheelStart_8c029818(&entry->wheel_0x18, 1, stepFrames_8c0297f4(thresholds->right_0x01, steering, 1));
        } else if (thresholds->left_0x00 < steering) {
            wheelStart_8c029818(&entry->wheel_0x18, 0, stepFrames_8c0297f4(thresholds->right_0x01, steering, 0));
        }
        if (thresholds->accel_0x02 < IoGetAxis_8c024c26(1) || IoGetSwitches_8c024c7e(1, 2)) {
            if (input->accelHeld_0x07 == 0) {
                input->accelHeld_0x07 = 1;
                if (entry->wheel_0x18.first_0x08 == 26) {
                    filterName_8c02951e(&entry->input_0xb8);
                    entry->mode_0x00 = 4;
                    IoSetRankName_8c0246c2(entry->table_0x04, entry->place_0x08,
                                                (Uint8 *) input->letters_0x04);
                    showRanking_8c0294e4(entry->playMode_0x10, entry->place_0x08, entry->table_0x04);
                    return 0;
                }
                input->letters_0x04[input->count_0x00] = entry->wheel_0x18.first_0x08 + 4 >= 31
                                                              ? entry->wheel_0x18.first_0x08 - 27
                                                              : entry->wheel_0x18.first_0x08 + 4;
                if (++input->count_0x00 >= 3) {
                    entry->mode_0x00 = 3;
                    if (entry->wheel_0x18.first_0x08 >= 10 && entry->wheel_0x18.first_0x08 <= 25) {
                        entry->wheel_0x18.dir_0x04 = 0;
                    } else {
                        entry->wheel_0x18.dir_0x04 = 1;
                    }
                    wheelStart_8c029818(&entry->wheel_0x18, 2, 5.0f);
                }
            }
        } else if (thresholds->brake_0x03 < IoGetAxis_8c024c26(2) && input->brakeHeld_0x08 == 0
                   && input->count_0x00 - 1 >= 0) {
            input->letters_0x04[input->count_0x00 - 1] = -1;
            input->brakeHeld_0x08 = 1;
            if (--input->count_0x00 < 0) {
                input->count_0x00 = 0;
            }
        }
    }
    if (thresholds->accel_0x02 > IoGetAxis_8c024c26(1)) {
        input->accelHeld_0x07 = 0;
    }
    if (thresholds->brake_0x03 > IoGetAxis_8c024c26(2)) {
        input->brakeHeld_0x08 = 0;
    }
    finishNameEntry_8c02959c(entry);
    return 0;
}

STATIC int nameEntryFadeIn_8c02a02a(NameEntry *entry) {
    if (!var_isFading_8c226568) {
        entry->mode_0x00 = 2;
    }
    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawFrame_8c029c1a(entry);
    drawWheel_8c029c02(entry);
    drawTimer_8c0296fc(entry);
    drawName_8c0295f0(entry);
    njQuadTextureEnd();
    return 0;
}

/* Without a place, straight to the ranking. */
STATIC int nameEntryLoading_8c02a070(NameEntry *entry) {
    if (!RouteGetLatch_8c01432a()) {
        AsqFreeQueues_8c011f7e();
        RenderStartFadeIn_8c022a9c(10);
        if (entry->place_0x08 != -1) {
            SndPlayAdx_8c010cd6(0, 7);
            entry->mode_0x00 = 1;
            njSetBackColor(0xff131c46, 0xff131c46, 0xff131c46);
        } else {
            SndPlayAdx_8c010cd6(0, 7);
            showRanking_8c0294e4(entry->playMode_0x10, entry->place_0x08, entry->table_0x04);
            return 1;
        }
    }
    return 0;
}

STATIC void nameEntryTask_8c02a0cc(Task *task, void *state) {
    NameEntry *entry = state;

    if (init_nameEntryModes_8c06208c[entry->mode_0x00](entry)) {
        TaskUninstall_8c014b66(task);
    }
}

STATIC void initNameEntry_8c02a138(NameEntry *entry, int table, int place, Uint32 playMode) {
    ScreenMotion *wheel = &entry->wheel_0x18;
    ScreenMotion *timer = &entry->timer_0x58;
    NameInput *input = &entry->input_0xb8;
    WheelThresholds *thresholds = &entry->thresholds_0x14;
    AxisRange steering;
    AxisRange accel;
    AxisRange brake;

    steering = IoGetAxisRange_8c0249e4(0);
    accel = IoGetAxisRange_8c0249e4(1);
    brake = IoGetAxisRange_8c0249e4(2);
    memset(entry, 0, sizeof(NameEntry));
    entry->mode_0x00 = 0;
    entry->table_0x04 = table;
    entry->place_0x08 = place;
    wheel->value_0x14 = 0.0f;
    wheel->kind_0x00 = 3;
    wheel->first_0x08 = 27;
    /* 31 seconds */
    timer->counter_0x0c = 930;
    input->letters_0x04[0] = -1;
    input->letters_0x04[1] = -1;
    input->letters_0x04[2] = -1;
    thresholds->left_0x00 = steering.center_0x02 + (steering.max_0x00 - steering.min_0x01) * 5 / 100;
    thresholds->right_0x01 = steering.center_0x02 - (steering.max_0x00 - steering.min_0x01) * 5 / 100;
    thresholds->accel_0x02 = (accel.max_0x00 - accel.min_0x01) * 80 / 100;
    thresholds->brake_0x03 = (brake.max_0x00 - brake.min_0x01) * 80 / 100;
    entry->alpha_0x0c = 0xff;
    entry->playMode_0x10 = playMode;
}

STATIC void showNameEntry_8c02a260(int table, int place, Uint32 playMode) {
    Task *task;
    void *state;
    NameEntry *entry;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, nameEntryTask_8c02a0cc, &task, &state, sizeof(NameEntry));
    entry = state;
    initNameEntry_8c02a138(entry, table, place, playMode);
    njGarbageTexture(var_tex_8c157af8, 3072);
    AsqInitQueues_8c011f36(1, 0, 2, 0);
    AsqResetQueues_8c011f6c();
    RouteRequestQuadSheet_8c026a7a(&var_rankingSheet_8c1d912c, init_nameEntryTextures_8c0620a0, "name_entry.bin", 2);
    RouteSetLatch_8c014330();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteClearLatch_8c014322);
}

void TitleResetCourseVariants_8c02a2ce(void) {
    CourseVariants *variants = &var_courseVariants_8c1d9138;

    variants->variants_0x00 = 0;
    variants->course_0x04 = -1;
}

/* Queues the course's object files, the next of its three layouts. */
STATIC void queueCourseMacFiles_8c02a2da(int course) {
    Uint32 *variants = &var_courseVariants_8c1d9138.variants_0x00;
    Uint32 next;

    switch (course) {
        case 0:
            var_courseVariants_8c1d9138.course_0x04 = 0;
            next = ((*variants & 0xff00) >> 8) + 1;
            if (next > 2) {
                *variants &= 0xffff00ff;
            } else {
                *variants += 0x100;
            }
            IoQueueMacFile_8c0240a0(((*variants & 0xff00) >> 8) + 3, &var_currentCourse_8c1bb868.macCpu1_0x24);
            IoQueueMacFile_8c0240a0(13, &var_currentCourse_8c1bb868.macSignal_0x38);
            IoQueueMacFile_8c0240a0(18, &var_currentCourse_8c1bb868.macHumG0_0x30);
            IoQueueMacFile_8c0240a0(19, &var_currentCourse_8c1bb868.macHumM0_0x34);
            break;
        case 1:
            var_courseVariants_8c1d9138.course_0x04 = 1;
            next = (*variants & 0xff) + 1;
            if (next > 2) {
                *variants &= 0xffffff00;
            } else {
                *variants += 1;
            }
            IoQueueMacFile_8c0240a0((*variants & 0xff), &var_currentCourse_8c1bb868.macCpu1_0x24);
            IoQueueMacFile_8c0240a0(13, &var_currentCourse_8c1bb868.macSignal_0x38);
            IoQueueMacFile_8c0240a0(16, &var_currentCourse_8c1bb868.macHumG0_0x30);
            IoQueueMacFile_8c0240a0(17, &var_currentCourse_8c1bb868.macHumM0_0x34);
            break;
        case 2:
            var_courseVariants_8c1d9138.course_0x04 = 2;
            next = ((*variants & 0xff0000) >> 16) + 1;
            if (next > 2) {
                *variants &= 0xff00ffff;
            } else {
                *variants += 0x10000;
            }
            IoQueueMacFile_8c0240a0(((*variants & 0xff0000) >> 16) + 6, &var_currentCourse_8c1bb868.macCpu1_0x24);
            IoQueueMacFile_8c0240a0(14, &var_currentCourse_8c1bb868.macSignal_0x38);
            IoQueueMacFile_8c0240a0(20, &var_currentCourse_8c1bb868.macHumG0_0x30);
            IoQueueMacFile_8c0240a0(21, &var_currentCourse_8c1bb868.macHumM0_0x34);
            break;
        case 3:
            var_courseVariants_8c1d9138.course_0x04 = 3;
            next = ((*variants & 0xff000000) >> 24) + 1;
            if (next > 2) {
                *variants &= 0x00ffffff;
            } else {
                *variants += 0x1000000;
            }
            IoQueueMacFile_8c0240a0(((*variants & 0xff000000) >> 24) + 9, &var_currentCourse_8c1bb868.macCpu1_0x24);
            IoQueueMacFile_8c0240a0(14, &var_currentCourse_8c1bb868.macSignal_0x38);
            IoQueueMacFile_8c0240a0(22, &var_currentCourse_8c1bb868.macHumG0_0x30);
            IoQueueMacFile_8c0240a0(23, &var_currentCourse_8c1bb868.macHumM0_0x34);
            break;
    }
}

STATIC void freeGroup_8c02a490(StopMap *map) {
    if (map->group_0x00.tlist_0x00 != (NJS_TEXLIST *) -1) {
        CourseMenuFreeResourceGroup_8c0185c4(&map->group_0x00);
    }
}

/* The route map: Shinjuku's for courses 0 and 1, Wangan's for 2 and 3. */
STATIC void requestMap_8c02a4a8(StopMap *map) {
    int wangan = var_courseVariants_8c1d9138.course_0x04 >= 2 ? 1 : 0;
    ResourceGroupInfo groups[2] = {
        {"all_map_parts_si.dat", "all_map_si.dat", "all_map_si.pvm", 1},
        {"all_map_parts_wa.dat", "all_map_wa.dat", "all_map_wa.pvm", 1},
    };

    map->group_0x00.tlist_0x00 = (NJS_TEXLIST *) -1;
    CourseMenuRequestSysResgrp_8c018568(&map->group_0x00, &groups[wangan]);
}

STATIC void drawMap_8c02a4e6(StopMap *map) {
    int wangan = var_courseVariants_8c1d9138.course_0x04 >= 2 ? 1 : 0;
    int sprites[2] = {23, 16};

    if ((map->mapY_0x20 -= 10) < 0) {
        map->mapY_0x20 = 0;
    }
    SpriteDraw_8c014f54(104.0f, -(float) map->mapY_0x20 + 144.0f, -3.0f, &map->group_0x00, sprites[wangan]);
}

/* Kind 1 reads a checksummed block from the cartridge for kind 0 to check. */
STATIC int stopMapLoading_8c02a588(StopMap *map) {
    int *stored;
    int sum;
    Uint32 i;

    if (!RouteGetLatch_8c01432a()) {
        AsqFreeQueues_8c011f7e();
        map->mode_0x10++;
        map->blink_0x14 = 0;
        map->timer_0x18 = 210;
        switch (map->kind_0x0c) {
            case 1:
                if (var_8c173cb4) {
                    syFree(var_8c173cb4);
                    var_8c173cb4 = NULL;
                }
                var_8c173cb4 = syMalloc(36);
                nlaPFSBDecodeRequest(0x2000000, (Sint16 *) init_8c058a1c, 40);
                nlaPFSBDecodeRead(0x2000000, var_8c173cb4, 36, 0x4891);
                SndMidiResetFxAndPlay_8c010846(0, 6);
                map->timer_0x18 = 300;
                break;
            case 2:
                SndMidiResetFxAndPlay_8c010846(0, 5);
                map->timer_0x18 = 600;
                break;
            case 0:
                /* Returns no value: the ROM leaves the switch's 0 in r0. */
                if (!var_8c173cb4) {
                    return;
                }
                for (i = 0, sum = 0; i < 32; i++) {
                    sum += ((Uint8 *) var_8c173cb4)[i];
                }
                stored = (int *) ((Uint8 *) var_8c173cb4 + 32);
                if (*stored != sum) {
                    var_checksumFailed_8c173cac = 1;
                }
                syFree(var_8c173cb4);
                var_8c173cb4 = NULL;
                break;
        }
    }
    return 0;
}

STATIC void drawStopMapStart_8c02a678(StopMap *map) {
    int wangan = var_courseVariants_8c1d9138.course_0x04 >= 2;
    int backs[2] = {0, 0};
    int names[2] = {47, 33};
    int marks[2] = {24, 17};

    if (++map->blink_0x14 < 21.0f) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, names[wangan]);
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, marks[wangan]);
    } else if (map->blink_0x14 > 36.0f) {
        map->blink_0x14 = 0;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &map->group_0x00, backs[wangan]);
}

/* Ends after its time or on the start switch. */
STATIC int stopMapStart_8c02a732(StopMap *map) {
    if (--map->timer_0x18 < 0 || IoGetSwitches_8c024c7e(1, 0x80)) {
        map->mode_0x10++;
        RenderStartFadeOut_8c022b60(5);
        SndStopAllAdx_8c010c7c();
    }
    drawStopMapStart_8c02a678(map);
    return 0;
}

/* The stops reached, then the next one blinking. */
STATIC void drawStopMapReached_8c02a7a4(StopMap *map, int reached) {
    int wangan = var_courseVariants_8c1d9138.course_0x04 >= 2;
    int backs[2] = {0, 0};
    int names[2] = {47, 33};
    int marks[2] = {24, 17};
    int links[2] = {1, 1};
    int maps[2] = {23, 16};
    int i;

    for (i = 0; i < reached + 1; i++) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, names[wangan] + i);
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, marks[wangan] + i);
        if (i == reached) {
            break;
        }
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.5f, &map->group_0x00, links[wangan] + i);
    }
    if (++map->blink_0x14 < 21.0f) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, names[wangan] + reached + 1);
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, marks[wangan] + reached + 1);
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.5f, &map->group_0x00, links[wangan] + reached);
    } else if (map->blink_0x14 > 36.0f) {
        map->blink_0x14 = 0;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &map->group_0x00, backs[wangan]);
}

STATIC int stopMapReached_8c02a934(StopMap *map) {
    if (--map->timer_0x18 < 0 || IoGetSwitches_8c024c7e(1, 0x80)) {
        map->mode_0x10++;
        RenderStartFadeOut_8c022b60(5);
        sdMidiStopAll();
    }
    drawStopMapReached_8c02a7a4(map, var_prevStopSegment_8c22870c - 1);
    if (map->timer_0x18 < 120) {
        init_stopMapOverlays_8c0620a8[0](map);
    }
    return 0;
}

STATIC void drawStopMapCleared_8c02a984(StopMap *map) {
    int wangan = var_courseVariants_8c1d9138.course_0x04 >= 2;
    int backs[2] = {0, 0};
    int names[2] = {47, 33};
    int marks[2] = {24, 17};
    int links[2] = {1, 1};
    int maps[2] = {23, 16};
    int counts[2] = {23, 16};
    int i;

    for (i = 0; i < counts[wangan]; i++) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, names[wangan] + i);
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &map->group_0x00, marks[wangan] + i);
        if (i == counts[wangan] - 1) {
            break;
        }
        SpriteDraw_8c014f54(0.0f, 0.0f, -4.5f, &map->group_0x00, links[wangan] + i);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &map->group_0x00, backs[wangan]);
}

STATIC int stopMapCleared_8c02aad4(StopMap *map) {
    if (--map->timer_0x18 < 0 || IoGetSwitches_8c024c7e(1, 0x80)) {
        map->mode_0x10++;
        RenderStartFadeOut_8c022b60(5);
        sdMidiStopAll();
    }
    drawStopMapCleared_8c02a984(map);
    if (map->timer_0x18 < 120) {
        init_stopMapOverlays_8c0620a8[0](map);
    }
    return 0;
}

STATIC int stopMapFadeOut_8c02ab1e(StopMap *map) {
    if (!var_isFading_8c226568) {
        return 1;
    }
    return 0;
}

/* Kind 0 starts the course, the others go on to the name entry. */
STATIC void stopMapTask_8c02ab44(Task *task, void *state) {
    StopMap *map = state;
    int bases[4] = {12, 9, 0, 3};
    int shifts[4] = {8, 0, 16, 24};
    int masks[4] = {0xff00, 0xff, 0xff0000, 0xff000000};
    float fraction;
    int roll;
    int rank;

    SndUpdateAdxVolFade_8c010a40();
    if (init_stopMapModes_8c0620d4[map->kind_0x0c][map->mode_0x10](map)) {
        freeGroup_8c02a490(map);
        TaskUninstall_8c014b66(task);
        switch (map->kind_0x0c) {
            case 0:
                var_gameMode_8c1bb8fc = 1;
                var_playMode_8c1bb8d0 = 0;
                var_isAttractDemo_8c1bb8d4 = 0;
                GameStartCourse_8c013310(
                    bases[var_courseVariants_8c1d9138.course_0x04]
                    + ((var_courseVariants_8c1d9138.variants_0x00 & masks[var_courseVariants_8c1d9138.course_0x04]) >> shifts[var_courseVariants_8c1d9138.course_0x04]));
                break;
            case 1:
                if (var_tampered_8c173ca8 == 1) {
                    fraction = rand() / 32768.0f;
                    roll = fraction * 10.0f;
                    if (roll % 7 == 0) {
                        syMalloc(0x1400);
                    }
                }
                rank = IoRankInsert_8c02476e(var_courseVariants_8c1d9138.course_0x04 > 1 ? 1 : 0, var_prevStopSegment_8c22870c - 1);
                showNameEntry_8c02a260(var_courseVariants_8c1d9138.course_0x04 > 1 ? 1 : 0, rank, 0);
                break;
            case 2:
                if (var_tampered_8c173ca8 == 1) {
                    fraction = rand() / 32768.0f;
                    roll = fraction * 10.0f;
                    if (roll % 7 == 0) {
                        syMalloc(0x1400);
                    }
                }
                rank = IoRankInsert_8c02476e(var_courseVariants_8c1d9138.course_0x04 > 1 ? 1 : 0, var_prevStopSegment_8c22870c);
                showNameEntry_8c02a260(var_courseVariants_8c1d9138.course_0x04 > 1 ? 1 : 0, rank, 1);
                break;
        }
    }
}

STATIC void initStopMap_8c02ad18(StopMap *map, int kind) {
    memset(map, 0, sizeof(StopMap));
    map->group_0x00.tlist_0x00 = (NJS_TEXLIST *) -1;
    map->kind_0x0c = kind;
    map->mapY_0x20 = 144;
}

void TitleShowStopMap_8c02ad5c(int kind) {
    Task *task;
    void *state;
    StopMap *map;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, stopMapTask_8c02ab44, &task, &state, sizeof(StopMap));
    map = state;
    initStopMap_8c02ad18(map, kind);
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    njGarbageTexture(var_tex_8c157af8, 3072);
    AsqInitQueues_8c011f36(2, 0, 0, 1);
    AsqResetQueues_8c011f6c();
    requestMap_8c02a4a8(map);
    RouteSetLatch_8c014330();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteClearLatch_8c014322);
}

STATIC void freeCourseSheet_8c02adce(CourseSheet *sheet) {
    njReleaseTexture(sheet->texlist_0x04);
    if (sheet->texlist_0x04 != NULL) {
        syFree(sheet->texlist_0x04);
        sheet->texlist_0x04 = NULL;
    }
    if (sheet->texname_0x08 != NULL) {
        syFree(sheet->texname_0x08);
        sheet->texname_0x08 = NULL;
    }
    if (sheet->data_0x00 != NULL) {
        syFree(sheet->data_0x00);
        sheet->data_0x00 = NULL;
    }
}

STATIC void requestCourseSheet_8c02ae10(CourseSheet *sheet) {
    sheet->texlist_0x04 = syMalloc(sizeof(NJS_TEXLIST));
    sheet->texname_0x08 = syMalloc(sizeof(NJS_TEXNAME));
    sheet->texlist_0x04->textures = sheet->texname_0x08;
    sheet->texlist_0x04->nbTexture = 1;
    njSetTextureName(sheet->texname_0x08, "course.pvr", 0, 0);
    AsqRequestTexlist_8c01181c("\\SYSTEM", sheet->texlist_0x04);
    AsqRequestDat_8c011182("\\SYSTEM", "course.bin", &sheet->data_0x00);
}

/* The time running out, the accelerator or start chooses the course. */
STATIC void confirmCourse_8c02aeb0(CourseSelect *select) {
    if (select->timer_0x10 <= 0 || select->accel_0x34 < IoGetAxis_8c024c26(1) ||
        IoGetSwitches_8c024c7e(1, 2)) {
        SndMidiResetFxAndPlay_8c010846(0, 8);
        RenderStartFadeOut_8c022b60(30);
        select->mode_0x0c = 3;
    }
}

STATIC void scaleQuadUvs_8c02aeec(NJS_QUAD_TEXTURE *quads, int count, float size) {
    int i;

    for (i = 0; i < count; i++) {
        quads[i].u1 /= size;
        quads[i].v1 /= size;
        quads[i].u2 /= size;
        quads[i].v2 /= size;
    }
}

/* The cart texture's two halves side by side across the top. */
STATIC void drawHeader_8c02af1e(CourseSelect *select) {
    NJS_QUAD_TEXTURE quads[2] = {
        {152.0f, 16.0f, 324.0f, 72.0f, 0.0f, 0.0f, 172.0f, 56.0f},
        {324.0f, 16.0f, 496.0f, 72.0f, 0.0f, 56.0f, 172.0f, 112.0f},
    };
    int i;

    scaleQuadUvs_8c02aeec(quads, 2, 256.0f);
    njSetTexture(&select->tex_0x38.list_0x38);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    for (i = 0; i < 2; i++) {
        njDrawQuadTexture(&quads[i], 0.2f);
    }
    njQuadTextureEnd();
}

STATIC void drawCourseSelect_8c02af8c(CourseSelect *select) {
    int course = select->cursor_0x14.course_0x00;
    void *sheet = select->sheet_0x00.data_0x00;
    NJS_POINT2 sprites1[4] = {{64.0f, 232.0f}, {120.0f, 88.0f}, {328.0f, 88.0f}, {384.0f, 232.0f}};
    NJS_POINT2 sprites4[2] = {{56.0f, 0.0f}, {496.0f, 0.0f}};
    NJS_POINT2 sprites5[2] = {{48.0f, 144.0f}, {544.0f, 144.0f}};
    int i;

    QuadSpriteDraw_8c027660(sheet, 0, 0, 0.0f, 0.0f, 0.1f);
    QuadSpriteDraw_8c027660(sheet, 2, 0, 160.0f, 376.0f, 0.2f);
    for (i = 0; i < 2; i++) {
        QuadSpriteDraw_8c027660(sheet, 4, i, sprites4[i].x, sprites4[i].y, 0.2f);
    }
    for (i = 0; i < 4; i++) {
        QuadSpriteDraw_8c027660(sheet, 1, i, sprites1[i].x, sprites1[i].y, 0.2f);
    }
    for (i = 0; i < 2; i++) {
        QuadSpriteDraw_8c027660(select->sheet_0x00.data_0x00, 5, i, sprites5[i].x, sprites5[i].y, 0.2f);
    }
    QuadSpriteDraw_8c027660(select->sheet_0x00.data_0x00, 6, course, 176.0f, 384.0f, 0.2f);
}

STATIC void moveCursor_8c02b0e8(CourseSelect *select) {
    QuadSpriteSize size;
    CourseCursor *cursor = &select->cursor_0x14;
    NJS_POINT2 panels[4] = {{64.0f, 232.0f}, {120.0f, 88.0f}, {328.0f, 88.0f}, {384.0f, 232.0f}};
    /* a twelfth of the way to the next panel */
    NJS_POINT2 steps[3] = {{4.6666665f, -12.0f}, {17.333334f, 0.0f}, {4.6666665f, 12.0f}};
    NJS_POLYGON_VTX shade[4] = {
        {0.0f, 0.0f, 1.0f, 0x80000000},
        {0.0f, 0.0f, 1.0f, 0x80000000},
        {0.0f, 0.0f, 1.0f, 0x80000000},
        {0.0f, 0.0f, 1.0f, 0x80000000},
    };
    int i;

    if (++cursor->frame_0x0c >= 12.0f) {
        if (cursor->dir_0x08 == 0) {
            cursor->course_0x00++;
        } else if (cursor->dir_0x08 == 1) {
            cursor->course_0x00--;
        }
        cursor->moving_0x04 = 0;
        cursor->frame_0x0c = 0;
        cursor->cooldown_0x10 = 3;
    }
    for (i = 0; i < 4; i++) {
        size = SpriteGetQuadSize_8c027570(select->sheet_0x00.data_0x00, 1);
        shade[0].x = panels[i].x;
        shade[0].y = panels[i].y;
        shade[1].x = panels[i].x;
        shade[1].y = panels[i].y + 128.0f;
        shade[2].x = panels[i].x + 192.0f;
        shade[2].y = panels[i].y;
        shade[3].x = panels[i].x + 192.0f;
        shade[3].y = panels[i].y + 128.0f;
        njDrawPolygon(shade, 4, 1);
    }
    njSetTexture(select->sheet_0x00.texlist_0x04);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    if (cursor->dir_0x08 == 0) {
        QuadSpriteDraw_8c027660(select->sheet_0x00.data_0x00, 8, 0,
                                panels[cursor->course_0x00].x + steps[cursor->course_0x00].x * cursor->frame_0x0c,
                                panels[cursor->course_0x00].y + steps[cursor->course_0x00].y * cursor->frame_0x0c,
                                1.0f);
    } else if (cursor->dir_0x08 == 1) {
        /* the original multiplies by 1.0 (measured) */
        QuadSpriteDraw_8c027660(
            select->sheet_0x00.data_0x00, 8, 0,
            panels[cursor->course_0x00].x - steps[cursor->course_0x00 - 1].x * cursor->frame_0x0c * 1.0f,
            panels[cursor->course_0x00].y - steps[cursor->course_0x00 - 1].y * cursor->frame_0x0c * 1.0f, 1.0f);
    }
    njQuadTextureEnd();
}

/* Shades the other panels; the cursor blinks. */
STATIC void drawCursor_8c02b2ec(CourseSelect *select) {
    QuadSpriteSize size; /* unused, as in moveCursor */
    void *sheet = select->sheet_0x00.data_0x00;
    CourseCursor *cursor = &select->cursor_0x14;
    NJS_POLYGON_VTX shade[4] = {
        {0.0f, 0.0f, 1.0f, 0x80000000},
        {0.0f, 0.0f, 1.0f, 0x80000000},
        {0.0f, 0.0f, 1.0f, 0x80000000},
        {0.0f, 0.0f, 1.0f, 0x80000000},
    };
    NJS_POINT2 panels[4] = {{64.0f, 232.0f}, {120.0f, 88.0f}, {328.0f, 88.0f}, {384.0f, 232.0f}};
    int i;

    for (i = 0; i < 4; i++) {
        if (cursor->course_0x00 == i) {
            continue;
        }
        shade[0].x = panels[i].x;
        shade[0].y = panels[i].y;
        shade[1].x = panels[i].x;
        shade[1].y = panels[i].y + 128.0f;
        shade[2].x = panels[i].x + 192.0f;
        shade[2].y = panels[i].y;
        shade[3].x = panels[i].x + 192.0f;
        shade[3].y = panels[i].y + 128.0f;
        njDrawPolygon(shade, 4, 1);
    }
    njSetTexture(select->sheet_0x00.texlist_0x04);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    if (cursor->blink_0x14 < 2) {
        QuadSpriteDraw_8c027660(sheet, 8, cursor->moving_0x04, panels[cursor->course_0x00].x,
                                panels[cursor->course_0x00].y, 0.2f);
    } else if (cursor->blink_0x14 > 1) {
        cursor->blink_0x14 = 0;
    }
    njQuadTextureEnd();
}

STATIC void steerCursor_8c02b404(CourseSelect *select) {
    CourseCursor *cursor = &select->cursor_0x14;
    int steer = IoGetAxis_8c024c26(0);

    if (--cursor->cooldown_0x10 < 0) {
        if (steer > select->steerRight_0x30) {
            if (cursor->moving_0x04 != 1 && cursor->course_0x00 < 3) {
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 22, 0);
                cursor->moving_0x04 = 1;
                cursor->dir_0x08 = 0;
            }
        } else if (steer < select->steerLeft_0x2c) {
            if (cursor->moving_0x04 != 1 && cursor->course_0x00 > 0) {
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 22, 0);
                cursor->moving_0x04 = 1;
                cursor->dir_0x08 = 1;
            }
        }
    }
}

/* Counts the time down, in seconds. */
STATIC void drawTimer_8c02b480(CourseSelect *select) {
    int digits[2];
    NJS_POINT2 positions[2] = {{272.0f, 264.0f}, {320.0f, 264.0f}};
    int i;

    if (--select->timer_0x10 < 0) {
        select->timer_0x10 = 0;
    }
    digits[0] = select->timer_0x10 / 30 / 10;
    digits[1] = select->timer_0x10 / 30 % 10;
    for (i = 0; i < 2; i++) {
        QuadSpriteDraw_8c027660(select->sheet_0x00.data_0x00, 7, digits[i], positions[i].x, positions[i].y, 0.2f);
    }
}

STATIC int courseSelectFadeOut_8c02b510(CourseSelect *select) {
    CourseCursor *cursor = &select->cursor_0x14;

    if (!var_isFading_8c226568) {
        IoReleaseTexture_8c023f7e(&select->tex_0x38);
        return 1;
    }
    cursor->blink_0x14++;
    njSetTexture(select->sheet_0x00.texlist_0x04);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawCourseSelect_8c02af8c(select);
    drawTimer_8c02b480(select);
    njQuadTextureEnd();
    drawHeader_8c02af1e(select);
    init_cursorOverlays_8c0620e0[cursor->moving_0x04](select);
    return 0;
}

STATIC int courseSelectInput_8c02b5c8(CourseSelect *select) {
    CourseCursor *cursor = &select->cursor_0x14;

    njSetTexture(select->sheet_0x00.texlist_0x04);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawCourseSelect_8c02af8c(select);
    drawTimer_8c02b480(select);
    njQuadTextureEnd();
    drawHeader_8c02af1e(select);
    steerCursor_8c02b404(select);
    init_cursorOverlays_8c0620e0[cursor->moving_0x04](select);
    confirmCourse_8c02aeb0(select);
    return 0;
}

STATIC int courseSelectFadeIn_8c02b61c(CourseSelect *select) {
    CourseCursor *cursor = &select->cursor_0x14;

    if (!var_isFading_8c226568) {
        select->mode_0x0c = 2;
    }
    njSetTexture(select->sheet_0x00.texlist_0x04);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawCourseSelect_8c02af8c(select);
    drawTimer_8c02b480(select);
    njQuadTextureEnd();
    drawHeader_8c02af1e(select);
    init_cursorOverlays_8c0620e0[cursor->moving_0x04](select);
    return 0;
}

STATIC int courseSelectLoading_8c02b674(CourseSelect *select) {
    if (!RouteGetLatch_8c01432a()) {
        AsqFreeQueues_8c011f7e();
        SndPlayAdx_8c010cd6(0, 8);
        select->mode_0x0c = 1;
        RenderStartFadeIn_8c022a9c(10);
    }
    return 0;
}

/* The course chosen, its cart files queued and its stop map shown. */
STATIC void courseSelectTask_8c02b6a4(Task *task, void *state) {
    CourseSelect *select = state;

    if (init_courseSelectModes_8c0620e8[select->mode_0x0c](select)) {
        IoClearMacFiles_8c0240c8();
        queueCourseMacFiles_8c02a2da(select->cursor_0x14.course_0x00);
        TitleShowStopMap_8c02ad5c(0);
        freeCourseSheet_8c02adce(&select->sheet_0x00);
        TaskUninstall_8c014b66(task);
    }
}

STATIC void initCourseSelect_8c02b720(CourseSelect *select) {
    AxisRange steering;
    AxisRange accel;

    steering = IoGetAxisRange_8c0249e4(0);
    accel = IoGetAxisRange_8c0249e4(1);
    select->mode_0x0c = 0;
    /* 16 seconds */
    select->timer_0x10 = 480;
    select->steerLeft_0x2c = steering.center_0x02 - (steering.max_0x00 - steering.min_0x01) * 5 / 100;
    select->steerRight_0x30 = steering.center_0x02 + (steering.max_0x00 - steering.min_0x01) * 5 / 100;
    select->accel_0x34 = (accel.max_0x00 - accel.min_0x01) * 80 / 100;
    select->cursor_0x14.course_0x00 = 1;
}

void TitleShowCourseSelect_8c02b7ba(void) {
    Task *task;
    void *state;
    CourseSelect *select;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, courseSelectTask_8c02b6a4, &task, &state, sizeof(CourseSelect));
    select = state;
    memset(select, 0, sizeof(CourseSelect));
    initCourseSelect_8c02b720(select);
    njGarbageTexture(var_tex_8c157af8, 3072);
    select->tex_0x38.list_0x38.textures = &select->tex_0x38.name_0x2c;
    select->tex_0x38.list_0x38.nbTexture = 1;
    IoClearMacFiles_8c0240c8();
    IoQueueMacFile_8c0240a0(12, &select->texData_0x78);
    IoLoadMacFiles_8c024012();
    IoLoadTexture_8c023fd4(select->texData_0x78, &select->tex_0x38, 0x30d4a);
    AsqInitQueues_8c011f36(1, 0, 1, 0);
    AsqResetQueues_8c011f6c();
    requestCourseSheet_8c02ae10(&select->sheet_0x00);
    RouteSetLatch_8c014330();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteClearLatch_8c014322);
}

/* ====================
 * Initialized Globals (continued)
 * ====================
 */

/* Defined here, after requestMap_8c02a4a8: the ROM's strings for these
 * initializers follow its local groups'. */

/* Digits 0-9 on the title sheet. */
STATIC Sint8 init_digitSprites_8c0620f8[12] = {5, 6, 7, 8, 9, 10, 11, 12, 13, 14};

/* Unreferenced. */
STATIC ResourceGroupInfo init_commonResourceGroup_8c044244 = {
    "arcade_common_parts.dat",
    "arcade_common.dat",
    "arcade_common.pvm",
    1
};
ResourceGroupInfo init_titleResourceGroup_8c044254 = {
    "title_parts.dat",
    "title.dat",
    "arcade_title.pvm",
    1
};
ResourceGroupInfo init_mainMenuResourceGroup_8c044264 = {
    "menu_parts.dat",
    "menu.dat",
    "menu.pvm",
    2
};
ResourceGroupInfo init_practice01ResourceGroup_8c044274 = {
    "practice01_parts.dat",
    "practice01.dat",
    "practice01.pvm",
    3
};
ResourceGroupInfo init_practice02ResourceGroup_8c044284 = {
    "practice02_parts.dat",
    "practice02.dat",
    "practice02.pvm",
    5
};

/* Unreferenced; init_digitSprites_8c0620f8's bytes again. */
STATIC Sint8 init_8c062154[12] = {5, 6, 7, 8, 9, 10, 11, 12, 13, 14};

/* By whether free play is set. */
STATIC CoinStatusDraw init_coinStatusDraws_8c062160[2] = {drawCoinPlay_8c02bcce, drawFreePlay_8c02bbfc};

/* A frame of each title state, by MenuState's state_0x18. */
STATIC TitleState init_titleStates_8c062168[19] = {
    titleLoading_8c02bd74,
    exportWarning_8c02bdf4,
    firstLogoFadeIn_8c02beac,
    firstLogoShown_8c02bee4,
    firstLogoFadeOut_8c02bf20,
    secondLogoFadeIn_8c02bf5a,
    secondLogoShown_8c02bf8a,
    secondLogoFadeOut_8c02bfc6,
    thirdLogoFadeIn_8c02c000,
    thirdLogoShown_8c02c030,
    thirdLogoFadeOut_8c02c06c,
    titleFadeIn_8c02c0b8,
    busSlide_8c02c134,
    flagReveal_8c02c1ac,
    titleFadeInDirect_8c02c220,
    pressStart_8c02c320,
    startPressed_8c02c450,
    startPressedFadeOut_8c02c4ce,
    timeOut_8c02c580,
};

/* ====================
 * Functions (continued)
 * ====================
 */

void TitleLoadPromptTexture_8c02b8a4(void) {
    NJS_TEXLIST *list = &var_promptTexture_8c1d9140.list_0x38;
    NJS_TEXNAME *name = &var_promptTexture_8c1d9140.name_0x2c;

    list->textures = name;
    list->nbTexture = 1;
    IoClearMacFiles_8c0240c8();
    IoQueueMacFile_8c0240a0(15, &var_promptTexData_8c1d9180);
    IoLoadMacFiles_8c024012();
    IoLoadTexture_8c023fd4(var_promptTexData_8c1d9180, &var_promptTexture_8c1d9140, 0x30d4b);
}

/* Two guesses (review). credit is never read: the original's extra
   reference (likely compiled-out debug code) that loads &var_creditInfo at
   entry. anim has one element: only an array's decay makes its address a
   value SHC loads at entry. */
void TitleDrawPrompt_8c02b8d4(int layout) {
    CreditData *credit = &var_creditInfo_8c1d8d20.player_0x00[0];
    int blink = 0;
    NJS_SPRITE sprite;
    NJS_TEXANIM anim[1] = {{248, 32, 0, 0, 0, 0, 247, 31, 0, 0}};
    NJS_POINT2 coinPos[3] = {{240.0f, 330.0f}, {240.0f, 204.0f}, {240.0f, 352.0f}};
    NJS_POINT2 startPos[3] = {{288.0f, 320.0f}, {288.0f, 170.0f}, {288.0f, 352.0f}};
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (++menu->timer_0x68 < 21.0f) {
        blink = 1;
    } else if (menu->timer_0x68 > 30.0f) {
        menu->timer_0x68 = 0;
    }
    if (var_gameStarted_8c1d9128) {
        SpriteDraw_8c014f54(238.0f, startPos[layout].y + 27.0f, -1.1f, &menu->resourceGroupA_0x00, 17);
        if (menu->timer_0x68 % 2) {
            SpriteDraw_8c014f54(startPos[layout].x, startPos[layout].y, -1.1f, &menu->resourceGroupA_0x00, 18);
        }
        IoSetLamps_8c024560(-128, 0);
    } else if (!var_loadingStarted_8c1d90a4) {
        switch (var_creditInfo_8c1d8d20.player_0x00[0].status_0x0c) {
            case 0:
                if (blink) {
                    SpriteDraw_8c014f54(coinPos[layout].x, coinPos[layout].y, -1.1f, &menu->resourceGroupA_0x00, 3);
                }
                break;
            case 1:
                if (blink) {
                    sprite.p.x = 196.0f;
                    sprite.p.y = coinPos[layout].y;
                    sprite.p.z = 0.0f;
                    sprite.sx = 1.0f;
                    sprite.sy = 1.0f;
                    sprite.ang = 0;
                    sprite.tlist = &var_promptTexture_8c1d9140.list_0x38;
                    sprite.tanim = anim;
                    njDrawSprite2D(&sprite, 0, -1.1f, NJD_SPRITE_ALPHA);
                }
                break;
            case 2:
                SpriteDraw_8c014f54(238.0f, startPos[layout].y + 27.0f, -1.1f, &menu->resourceGroupA_0x00, 17);
                if (blink) {
                    SpriteDraw_8c014f54(startPos[layout].x, startPos[layout].y, -1.1f, &menu->resourceGroupA_0x00, 18);
                    IoSetLamps_8c024560(-128, 0);
                } else {
                    IoSetLamps_8c024560(127, 1);
                }
                break;
        }
    }
}

/* The credits, as "n" or "n a/b" with the coins toward the next; nothing on free play. */
void TitleDrawCredits_8c02baec(int layout) {
    CreditData *credits = &var_creditInfo_8c1d8d20.player_0x00[0];
    NJS_POINT2 positions[2] = {{448.0f, 400.0f}, {480.0f, 24.0f}};

    if (var_creditInfo_8c1d8d20.coinFlag_0x40 != 1) {
        SpriteDraw_8c014f54(positions[layout].x, positions[layout].y, -1.1f, &var_menuState_8c1bc7a8.resourceGroupA_0x00,
                            4);
        if (credits->credit_0x00 <= 9 && credits->credit_0x00 >= 1) {
            SpriteDraw_8c014f54(positions[layout].x + 64.0f, positions[layout].y, -1.1f,
                                &var_menuState_8c1bc7a8.resourceGroupA_0x00, init_digitSprites_8c0620f8[credits->credit_0x00]);
        }
        if (credits->remain_0x04) {
            SpriteDraw_8c014f54(positions[layout].x + 96.0f, positions[layout].y, -1.1f,
                                &var_menuState_8c1bc7a8.resourceGroupA_0x00, init_digitSprites_8c0620f8[credits->remain_0x04]);
            SpriteDraw_8c014f54(positions[layout].x + 112.0f, positions[layout].y, -1.1f,
                                &var_menuState_8c1bc7a8.resourceGroupA_0x00, 15);
            SpriteDraw_8c014f54(positions[layout].x + 128.0f, positions[layout].y, -1.1f,
                                &var_menuState_8c1bc7a8.resourceGroupA_0x00, init_digitSprites_8c0620f8[credits->baseRate_0x08]);
        } else if (credits->credit_0x00 == 0) {
            SpriteDraw_8c014f54(positions[layout].x + 64.0f, positions[layout].y, -1.1f,
                                &var_menuState_8c1bc7a8.resourceGroupA_0x00, init_digitSprites_8c0620f8[credits->credit_0x00]);
        }
    }
}

STATIC void drawFreePlay_8c02bbfc(int layout) {
    NJS_POINT2 positions[2] = {{288.0f, 320.0f}, {288.0f, 170.0f}};
    MenuState *menu;
    int timer;

    njPrintColor(0xff808000);
    njPrint(NJM_LOCATION(30, 28), "FreePlay");
    njPrintColor(0xffffffff);
    menu = &var_menuState_8c1bc7a8;
    if (++menu->timer_0x68 < 21.0f) {
        SpriteDraw_8c014f54(positions[layout].x, positions[layout].y, -1.1f, &menu->resourceGroupA_0x00, 18);
    } else if (menu->timer_0x68 >= 30) {
        menu->timer_0x68 = 0;
    }
    timer = menu->timer_0x68;
    if (timer < 21.0f) {
        IoSetLamps_8c024560(-128, 0);
    } else if (timer < 30) {
        IoSetLamps_8c024560(127, 1);
    }
    SpriteDraw_8c014f54(238.0f, positions[layout].y + 27.0f, -1.1f, &menu->resourceGroupA_0x00, 17);
}

STATIC void drawCoinPlay_8c02bcce(int layout) {
    TitleDrawPrompt_8c02b8d4(layout);
    TitleDrawCredits_8c02baec(layout);
}

void TitleDrawCoinStatus_8c02bcdc(int layout) {
    int freePlay = 0;

    if (var_creditInfo_8c1d8d20.coinFlag_0x40 == 1) {
        freePlay = 1;
    }
    init_coinStatusDraws_8c062160[freePlay](layout);
}

/* With a credit or a coin in, the state moves to next; without, to noCredit
 * unless it is -1. */
STATIC void setStateByCredit_8c02bcf4(int next, int noCredit) {
    if (var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00 || var_creditInfo_8c1d8d20.player_0x00[0].remain_0x04 >= 1) {
        var_menuState_8c1bc7a8.state_0x18 = next;
    } else if (noCredit != -1) {
        var_menuState_8c1bc7a8.state_0x18 = noCredit;
    }
}

STATIC void titleLoading_8c02bd74(Task *task, void *state) {
    MenuState *menu;

    if (!RouteGetLatch_8c01432a()) {
        AsqFreeQueues_8c011f7e();
        VmSelectMountAll_8c01940e();
        menu = &var_menuState_8c1bc7a8;
        if (!task->field_0x08) {
            if (IoShouldShowWarning_8c0249a0()) {
                menu->state_0x18 = 1;
                menu->timer_0x68 = 300;
                RenderStartFadeIn_8c022a9c(10);
                njSetBackColor(0xff000000, 0xff000000, 0xff000000);
                return;
            } else {
                menu->state_0x18 = 2;
            }
        } else {
            task->field_0x08 = 1;
            menu->state_0x18 = 11;
        }
        RenderStartFadeIn_8c022a9c(10);
        njSetBackColor(0xffffffff, 0xffffffff, 0xffffffff);
    }
}

STATIC void exportWarning_8c02bdf4(Task *task, void *state) {
    MenuState *menu;

    if (!var_isFading_8c226568) {
        menu = &var_menuState_8c1bc7a8;
        if (--menu->timer_0x68 > 0) {
            njPrint(NJM_LOCATION(0, 4), "              WARNING                    ");
            njPrint(NJM_LOCATION(0, 7), "THIS GAME IS TO BE USED ONLY IN JAPAN.   ");
            njPrint(NJM_LOCATION(0, 9), "OPERATION OUTSIDE THIS AREA MAY          ");
            njPrint(NJM_LOCATION(0, 11), "CONSTITUTE A VIOLATION OF INTERNATIONAL  ");
            njPrint(NJM_LOCATION(0, 13), "LAWS ON COPYRIGHTS AND/OR INDUSTRIAL     ");
            njPrint(NJM_LOCATION(0, 15), "PROPERTY RIGHTS AND SUBJECT THE          ");
            njPrint(NJM_LOCATION(0, 17), "VIOLATING PARTY TO LEGAL PROCEEDINGS.    ");
            njPrint(NJM_LOCATION(0, 19), "                 SEGA ENTERPRISES,LTD.   ");
        } else {
            menu->timer_0x68 = 90;
            menu->state_0x18 = 2;
        }
    }
}

STATIC void firstLogoFadeIn_8c02beac(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (!var_isFading_8c226568) {
        menu->state_0x18 = 3;
        menu->timer_0x68 = 90;
        IoMarkWarningShown_8c024996();
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 1);
}

STATIC void firstLogoShown_8c02bee4(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (--menu->timer_0x68 < 0) {
        menu->state_0x18 = 4;
        menu->timer_0x68 = 0;
        RenderStartFadeOut_8c022b60(20);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 1);
}

STATIC void firstLogoFadeOut_8c02bf20(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (!var_isFading_8c226568) {
        menu->state_0x18 = 5;
        menu->timer_0x68 = 0;
        RenderStartFadeIn_8c022a9c(10);
        return;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 1);
}

STATIC void secondLogoFadeIn_8c02bf5a(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (!var_isFading_8c226568) {
        menu->state_0x18 = 6;
        menu->timer_0x68 = 30;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 5);
}

STATIC void secondLogoShown_8c02bf8a(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (--menu->timer_0x68 < 0) {
        menu->state_0x18 = 7;
        menu->timer_0x68 = 0;
        RenderStartFadeOut_8c022b60(20);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 5);
}

STATIC void secondLogoFadeOut_8c02bfc6(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (!var_isFading_8c226568) {
        menu->state_0x18 = 8;
        menu->timer_0x68 = 0;
        RenderStartFadeIn_8c022a9c(10);
        return;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 5);
}

STATIC void thirdLogoFadeIn_8c02c000(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (!var_isFading_8c226568) {
        menu->state_0x18 = 9;
        menu->timer_0x68 = 30;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 0);
}

STATIC void thirdLogoShown_8c02c030(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (--menu->timer_0x68 < 0) {
        menu->state_0x18 = 10;
        menu->timer_0x68 = 0;
        RenderStartFadeOut_8c022b60(20);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 0);
}

STATIC void thirdLogoFadeOut_8c02c06c(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (!var_isFading_8c226568) {
        menu->state_0x18 = 11;
        menu->timer_0x68 = 0;
        njSetBackColor(0x00dcdcdc, 0x00dcdcdc, 0x00dcdcdc);
        RenderStartFadeIn_8c022a9c(10);
        return;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 0);
}

STATIC void titleFadeIn_8c02c0b8(Task *task, void *state) {
    if (!var_isFading_8c226568) {
        setStateByCredit_8c02bcf4(15, 12);
        var_menuState_8c1bc7a8.pos.title.busX_0x20 = 640.0f;
        SndPlayAdx_8c010cd6(0, 0);
        IoInstallIdCheck_8c02426a();
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 3);
    TitleDrawCoinStatus_8c02bcdc(0);
}

STATIC void busSlide_8c02c134(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    menu->pos.title.busX_0x20 -= 5.111111f;
    setStateByCredit_8c02bcf4(15, -1);
    if (menu->pos.title.busX_0x20 <= 180.0f) {
        menu->state_0x18 = 13;
        menu->pos.title.flagY_0x24 = 167.0f;
        /* the flag already steps on the frame the bus lands */
        flagReveal_8c02c1ac(task, state);
    } else {
        SpriteDraw_8c014f54(menu->pos.title.busX_0x20, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 2);
        SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 3);
    }
    TitleDrawCoinStatus_8c02bcdc(0);
}

STATIC void flagReveal_8c02c1ac(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    menu->pos.title.flagY_0x24 -= 2.3333333f;
    setStateByCredit_8c02bcf4(15, -1);
    if (menu->pos.title.flagY_0x24 <= 97.0f) {
        menu->state_0x18 = 15;
    }
    SpriteDraw_8c014f54(302.0f, menu->pos.title.flagY_0x24, -4.5f, &menu->resourceGroupB_0x0c, 4);
    SpriteDraw_8c014f54(180.0f, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 2);
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 3);
    TitleDrawCoinStatus_8c02bcdc(0);
}

STATIC void titleFadeInDirect_8c02c220(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (!var_isFading_8c226568) {
        menu->state_0x18 = 15;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 6);
    SpriteDraw_8c014f54(302.0f, 97.0f, -4.5f, &menu->resourceGroupB_0x0c, 4);
    SpriteDraw_8c014f54(180.0f, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 2);
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 3);
    TitleDrawCoinStatus_8c02bcdc(0);
}

STATIC void acceptStart_8c02c290(void) {
    MenuState *menu;

    SND_FADE_OUT_ADX();
    sdMidiPlay(var_midiHandles_8c0fcd28[1], 1, 0, 0);
    menu = &var_menuState_8c1bc7a8;
    menu->state_0x18 = 16;
    menu->timer_0x68 = 0;
    IoApplyVolume_8c024294(1);
    menu->naomiField_0x78 = 1;
    IoStartPlay_8c024976();
    var_gameStarted_8c1d9128 = 1;
}

STATIC void pressStart_8c02c320(Task *task, void *state) {
    MenuState *menu;
    float r;
    int n;

    if (var_tampered_8c173ca8 == 1) {
        r = rand() / 32768.0f;
        n = r * 10.0f;
        if (!(n % 7)) {
            syMalloc(0x1400);
        }
    }
    menu = &var_menuState_8c1bc7a8;
    if (IoGetSwitches_8c024c7e(1, 0x80) && nlaCheckCreditEnough(0, 0)) {
        acceptStart_8c02c290();
    } else if (++menu->counter_0x64 > 750) {
        menu->state_0x18 = 18;
        SND_FADE_OUT_ADX();
        RenderStartFadeOut_8c022b60(60);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 6);
    SpriteDraw_8c014f54(302.0f, 97.0f, -4.5f, &menu->resourceGroupB_0x0c, 4);
    SpriteDraw_8c014f54(180.0f, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 2);
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 3);
    TitleDrawCoinStatus_8c02bcdc(0);
}

STATIC void startPressed_8c02c450(Task *task, void *state) {
    MenuState *menu = &var_menuState_8c1bc7a8;

    if (++menu->timer_0x68 > 10) {
        menu->state_0x18 = 17;
        RenderStartFadeOut_8c022b60(10);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 6);
    TitleDrawCoinStatus_8c02bcdc(0);
    SpriteDraw_8c014f54(302.0f, 97.0f, -4.5f, &menu->resourceGroupB_0x0c, 4);
    SpriteDraw_8c014f54(180.0f, 0.0f, -4.0f, &menu->resourceGroupB_0x0c, 2);
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &menu->resourceGroupB_0x0c, 3);
}

STATIC void startPressedFadeOut_8c02c4ce(Task *task, void *state) {
    VmSelectUpdateAllStatus_8c019550(init_saveNames_8c044d50, 3);
    if (!var_isFading_8c226568) {
        if (!init_adxPlaying_8c03bd80) {
            var_titleActive_8c1bb8c4 = 0;
            TaskUninstall_8c014b66(task);
            ReplayMenuFreeSessionAssets_8c016182();
            IoInstallMotorSetup_8c024514();
        }
        return;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 6);
    SpriteDraw_8c014f54(302.0f, 97.0f, -4.5f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 4);
    SpriteDraw_8c014f54(180.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 2);
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 3);
    TitleDrawCoinStatus_8c02bcdc(0);
}

STATIC void timeOut_8c02c580(Task *task, void *state) {
    if (!var_isFading_8c226568) {
        if (!init_adxPlaying_8c03bd80) {
            IoApplyVolume_8c024294(2);
            ReplayMenuFreeSessionAssets_8c016182();
            AttractStart_8c0159ac();
        }
        return;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 6);
    SpriteDraw_8c014f54(302.0f, 97.0f, -4.5f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 4);
    SpriteDraw_8c014f54(180.0f, 0.0f, -4.0f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 2);
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &var_menuState_8c1bc7a8.resourceGroupB_0x0c, 3);
    TitleDrawCoinStatus_8c02bcdc(0);
}

/* On free play the start switch skips to the game from the first logo on. */
STATIC void freePlayStart_8c02c668(void) {
    int state = var_menuState_8c1bc7a8.state_0x18;

    if (state >= 2 && state < 16) {
        if (IoGetSwitches_8c024c7e(1, 0x80)) {
            acceptStart_8c02c290();
        }
    }
}

STATIC void titleTask_8c02c690(Task *task, void *state) {
    if (var_creditInfo_8c1d8d20.coinFlag_0x40 == 1) {
        freePlayStart_8c02c668();
    }
    init_titleStates_8c062168[var_menuState_8c1bc7a8.state_0x18](task, state);
}

void TitleStart_8c015fd6(Bool direct) {
    Task *task;
    void *state;
    MenuState *menu;
    Uint8 *block;
    int *stored;
    int sum;
    Uint32 i;

    var_relining_8c1d8d1c = 0;
    IoInstall_8c0128cc(0);
    njSetBackColor(0, 0, 0);
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, titleTask_8c02c690, &task, &state, 0);
    menu = &var_menuState_8c1bc7a8;
    menu->state_0x18 = 0;
    menu->counter_0x64 = 0;
    task->field_0x08 = direct;
    var_titleActive_8c1bb8c4 = 1;
    var_gameStarted_8c1d9128 = 0;
    var_loadingStarted_8c1d90a4 = 0;
    njGarbageTexture(var_tex_8c157af8, 3072);
    MessageBoxOpenTextbox_8c02ae3e(0x20, 0x178, -2.0f, 0x240, 0x40, 0, 0, -1);
    IoApplyVolume_8c024294(0);
    menu->naomiField_0x78 = 0;
    AsqInitQueues_8c011f36(8, 0, 0, 8);
    AsqResetQueues_8c011f6c();
    var_currentSysResGroupInfo_8c225fb0 = (void *) -1;
    CourseMenuRequestSysResgrp_8c018568(&menu->resourceGroupB_0x0c, &init_titleResourceGroup_8c044254);
    RouteSetLatch_8c014330();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteClearLatch_8c014322);
    srand(nlaGetTotalTime());
    /* the cart's checksummed block; a bad sum leaves it set */
    var_tampered_8c173ca8 = 1;
    block = syMalloc(52);
    nlaPFSBDecodeRequest(0x2000000, (Sint16 *) init_8c058a44, 56);
    nlaPFSBDecodeRead(0x2000000, block, 52, 0x1593);
    for (i = 0, sum = 0; i < 48; i++) {
        sum += block[i];
    }
    stored = (int *) (block + 48);
    if (*stored == sum) {
        var_tampered_8c173ca8 = 0;
    } else {
        var_tampered_8c173ca8 = 1;
    }
    syFree(block);
}
