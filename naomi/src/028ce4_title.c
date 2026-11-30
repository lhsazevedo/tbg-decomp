/* @unit Title */
/* 8c028ce4: NAOMI-only, replaces DC's title (015ab8). */
#include <shinobi.h>
#include "028ce4_title.h"
#include "includes.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "015ab8_title.h"
#include "01614c_replay_menu.h"
#include "022464_render.h"
#include "023be8_cabinet.h"
#include "0275ac_quad_sprite.h"
#include "1ba1c8_globals.h"

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    int field_0x00[3];
    int blink_0x0c;
    int field_0x10;
    float speed_0x14;
    /* the background's y and x; the rows' slide clock */
    float value_0x18;
    float value_0x1c;
} RankingMotion;

typedef struct {
    /* init_rankingModes_8c062044's: 0 fade in, 1 rows slide in, 2 shown,
       3 rows slide out */
    int mode_0x00;
    int alpha_0x04;
    int timer_0x08;
    int table_0x0c;
    int highlight_0x10;
    RankingMotion bg_0x14;
    RankingMotion rows_0x34;
    float rowX_0x54[10];
    /* var_8c1d8d20's first two words at the start: a credit since ends it */
    int credits1_0x7c;
    int credits0_0x80;
} RankingScreen;

typedef struct {
    int field_0x00;
    /* 0-25 A-Z, -1 none */
    Sint8 letters_0x04[4];
} NameInput;

/* The name entry screen. */
typedef struct {
    int mode_0x00;
    int table_0x04;
    int place_0x08;
    int field_0x0c;
    int playMode_0x10;
    int field_0x14[20];
    int timer_0x64;
    int field_0x68[20];
    NameInput input_0xb8;
} NameEntry;

typedef int (*RowFilter)(RankingScreen *screen, int row);
typedef int (*RankingMode)(RankingScreen *screen);

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC QuadSheet var_rankingSheet_8c1d912c;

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

/* ====================
 * Functions
 * ====================
 */

STATIC int rowSlideOut_8c028ce4(RankingScreen *screen, int row) {
    RankingMotion *rows = &screen->rows_0x34;
    float t;

    if (row == 0) {
        rows->value_0x18 += 1.1f;
    }
    t = rows->value_0x18 - row * 10.0f;
    if (t > 80.0f) {
        t = 80.0f;
    }
    if (t >= 0.0f) {
        screen->rowX_0x54[row] -= rows->speed_0x14 * njCos((int) (t * 65536.0f / 360.0f));
    }
    return 1;
}

STATIC int rowSlideIn_8c028d60(RankingScreen *screen, int row) {
    RankingMotion *rows = &screen->rows_0x34;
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
    screen->rowX_0x54[row] -= rows->speed_0x14 * njCos((int) (t * 65536.0f / 360.0f));
    if (screen->rowX_0x54[row] < 0.0f) {
        screen->rowX_0x54[row] = 0.0f;
    }
    return 1;
}

STATIC int rowShown_8c028e00(RankingScreen *screen, int row) {
    return 1;
}

STATIC void drawRows_8c028e04(RankingScreen *screen) {
    RankingMotion *rows = &screen->rows_0x34;
    int stageSprites[2] = {9, 4};
    int stageSprite = stageSprites[screen->table_0x0c];
    CabinetRankEntry *entry = CabinetGetRanking_8c0249d0(screen->table_0x0c);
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
            if (++rows->blink_0x0c < 10) {
                QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 15, 0, 32.0f, rowY, 0.4f);
                QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 15, 0, 576.0f, rowY, 0.4f);
            } else if (rows->blink_0x0c > 15) {
                rows->blink_0x0c = 0;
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
        rowY = y + 120.0f;
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 13, 0, x + 496.0f, rowY, 0.4f);
        QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 17, entry->score_0x08 % 10, x + 560.0f, rowY,
                                0.4f);
        if (entry->score_0x08 >= 10) {
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 17, entry->score_0x08 % 100 / 10,
                                    x + 544.0f, rowY, 0.4f);
        }
        if (entry->score_0x08 >= 100) {
            QuadSpriteDraw_8c027660(var_rankingSheet_8c1d912c.data_0x08, 17, entry->score_0x08 / 100, x + 528.0f,
                                    rowY, 0.4f);
        }
        entry++;
    }
}

STATIC void scrollBackground_8c029080(RankingScreen *screen) {
    RankingMotion *bg = &screen->bg_0x14;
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
    RankingMotion *bg = &screen->bg_0x14;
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
    RankingMotion *rows = &screen->rows_0x34;
    njSetTexture(var_rankingSheet_8c1d912c.texlist_0x00);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0xffffffff);
    drawLabels_8c0290b8(screen);
    drawBackground_8c029148(screen);
    drawRows_8c028e04(screen);
    njQuadTextureEnd();
    scrollBackground_8c029080(screen);
    if (--screen->timer_0x08 < 0) {
        RenderStartFadeOut_8c022b60(90);
        screen->mode_0x00 = 3;
        rows->value_0x18 = 0.0f;
        rows->speed_0x14 = 13.0f;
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

    if (var_8c1d8d20[1] > screen->credits1_0x7c || var_8c1d8d20[0] > screen->credits0_0x80) {
        credited = 1;
    }
    if (init_rankingModes_8c062044[screen->mode_0x00](screen) || credited) {
        RouteFreeQuadSheet_8c026a3c(&var_rankingSheet_8c1d912c);
        ReplayMenuFreeSessionAssets_8c016182();
        if ((Uint32) var_8c1d8d20[0] > 0 || (Uint32) var_8c1d8d20[1] > 0) {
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
    screen->rows_0x34.speed_0x14 = 13.0f;
    screen->rows_0x34.value_0x18 = 0.0f;
    screen->highlight_0x10 = highlight;
    screen->table_0x0c = table;
    screen->credits1_0x7c = var_8c1d8d20[1];
    screen->credits0_0x80 = var_8c1d8d20[0];
}

STATIC void showRanking_8c0294e4(int mode, int highlight, int table) {
    Task *task;
    void *state;
    RankingScreen *screen;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, rankingTask_8c0293dc, &task, &state, sizeof(RankingScreen));
    screen = state;
    initRanking_8c029448(screen, highlight, table);
    CabinetMotorSend_8c024554(-1);
    CabinetRecordPlay_8c0248d8(mode);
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
    if (entry->timer_0x64 > 0) {
        return;
    }
    filterName_8c02951e(&entry->input_0xb8);
    entry->mode_0x00 = 4;
    CabinetSetRankName_8c0246c2(entry->table_0x04, entry->place_0x08, (Uint8 *) entry->input_0xb8.letters_0x04);
    showRanking_8c0294e4(entry->playMode_0x10, entry->place_0x08, entry->table_0x04);
}

/* Not yet decompiled; defined so the tests find it in both objects. */
void TitleStart_8c015fd6(Bool direct) {
}
