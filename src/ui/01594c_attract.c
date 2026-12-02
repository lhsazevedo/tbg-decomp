/* @unit Attract */
/* 8c01594c */
#include <shinobi.h>
#include "011120_asset_queues.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "01614c_replay_menu.h"
#include "01594c_attract.h"
#include "026710_traffic.h"
#include "0289ac_pedestrians.h" /* var_activePedPreset_8c22822c */
#include "02f320_replay_codec.h"
#include "1ba1c8_globals.h"
#include "includes.h" /* STATIC */
#include "version.h"
#if NAOMI_CHANGE_ATTRACT_GUIDE
#include <string.h>
#include "0100bc_sound.h"
#include "0129cc_game.h"
#include "014f54_sprite.h"
#include "015ab8_title.h"
#include "016d2c_course_menu.h"
#include "02239c_render_queue.h"
#include "022464_render.h"
#include "024b4c_bus_camera.h"
#include "025870_cinematic.h"
#include "02a9fc_message_box.h"
#include "02c884_stop.h"
#include "0475c4.h"
#include "strings.h"
#include "012324_input.h"
#include "028ce4_title.h"
#endif

/* ====================
 * Compiler Definitions
 * ====================
 */

#if NAOMI_CHANGE_ATTRACT_DEMOS
#define DEMO_COUNT 2
#else
#define DEMO_COUNT 10
#endif

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    const char *filename;
    int trafficPresetId_0x04;
    int pedPresetId_0x08;
} DemoEntry;

#if NAOMI_CHANGE_ATTRACT_GUIDE
typedef struct {
    /* An index into init_guideModes_8c062024: 0 the tour, 1 the guide. */
    int mode_0x00;
    int phase_0x04;
    /* Nonzero: the demo's own tasks stand still. */
    int frozen_0x08;
    int timer_0x0c;
    int blink_0x10;
    int bob_0x14;
    float bobOffset_0x18;
    /* MessageBoxSetText_8c02aefc's result for the current text. */
    int textWidth_0x1c;
    /* Player 0's credit and remain when the task started. */
    int start_0x20;
    int start_0x24;
    /* 0 or 1: TitleStart_8c015fd6's argument; 2: a game starts. */
    int exit_0x28;
} AttractGuideState;

typedef int (*GuidePhaseFn)(AttractGuideState *state);
typedef int (*GuideModeFn)(Task *task, AttractGuideState *state);
#endif

#if NAOMI_CHANGE_DEMO_BUS_CAMERA || NAOMI_CHANGE_ATTRACT_GUIDE
/* ====================
 * Non-initialized Globals
 * ====================
 */

AttractOverlay var_8c1d9094;
#endif

/* ====================
 * Initialized Globals
 * ====================
 */

#if NAOMI_CHANGE_ATTRACT_DEMOS
/* AttractStart_8c0159ac plays only entries 1 and 0. */
STATIC DemoEntry init_demos_8c044154[14] = {
    { "demo10.bin", 0x00, 0x00 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },
    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },

    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },
    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },

    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },
};
#else
/* Five demos, listed four times over. The attract loop steps one entry per
 * timeout but wraps at 10, so only the first two listings ever play. */
STATIC DemoEntry init_demos_8c044154[20] = {
    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },

    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },

    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },

    { "demo2.bin", 0x1E, 0x15 },
    { "demo6.bin", 0x0F, 0x06 },
    { "demo1.bin", 0x0E, 0x09 },
    { "demo0.bin", 0x08, 0x04 },
    { "demo5.bin", 0x0B, 0x04 },
};
#endif

#if NAOMI_CHANGE_ATTRACT_GUIDE
STATIC int tourWaitPhase_8c0281de(AttractGuideState *state);
STATIC int tourFadePhase_8c028260(AttractGuideState *state);
STATIC int guidePhase0_8c0282ea(AttractGuideState *state);
STATIC int guidePhase1_8c028344(AttractGuideState *state);
STATIC int guidePhase2_8c028378(AttractGuideState *state);
STATIC int guidePhase3_8c028452(AttractGuideState *state);
STATIC int guidePhase4_8c0284a6(AttractGuideState *state);
STATIC int guidePhase5_8c028558(AttractGuideState *state);
STATIC int guidePhase6_8c028608(AttractGuideState *state);
STATIC int guidePhase7_8c0286f8(AttractGuideState *state);
STATIC int guidePhase8_8c0287e2(AttractGuideState *state);
STATIC int guidePhase9_8c0288f0(AttractGuideState *state);
STATIC int guidePhase10_8c028940(AttractGuideState *state);
STATIC int guidePhase11_8c02897e(AttractGuideState *state);
STATIC int tourMode_8c0282b0(Task *task, AttractGuideState *state);
STATIC int guideMode_8c0289ac(Task *task, AttractGuideState *state);

STATIC GuidePhaseFn init_tourPhases_8c061fd4[2] = {
    tourWaitPhase_8c0281de,
    tourFadePhase_8c028260,
};

STATIC char *init_guideTexts_8c061fdc[6] = {
    MSG_ATTRACT_GUIDE_01, /* close the doors */
    MSG_ATTRACT_GUIDE_02, /* accelerate */
    MSG_ATTRACT_GUIDE_03, /* drive safely */
    MSG_ATTRACT_GUIDE_04, /* announce the stop */
    MSG_ATTRACT_GUIDE_05, /* signal left */
    MSG_ATTRACT_GUIDE_06, /* brake into the stop */
};

STATIC GuidePhaseFn init_guidePhases_8c061ff4[12] = {
    guidePhase0_8c0282ea,
    guidePhase1_8c028344,
    guidePhase2_8c028378,
    guidePhase3_8c028452,
    guidePhase4_8c0284a6,
    guidePhase5_8c028558,
    guidePhase6_8c028608,
    guidePhase7_8c0286f8,
    guidePhase8_8c0287e2,
    guidePhase9_8c0288f0,
    guidePhase10_8c028940,
    guidePhase11_8c02897e,
};

/* By AttractGuideState.mode_0x00. */
STATIC GuideModeFn init_guideModes_8c062024[2] = {
    tourMode_8c0282b0,
    guideMode_8c0289ac,
};

/* The mode for each demo, by var_demoIndex_8c1bb8d8. */
STATIC int init_demoModes_8c06202c[2] = { 1, 0 };
#endif

/* ====================
 * Functions
 * ====================
 */

STATIC void demoLoadTask_8c01594c(Task *task)
{
    int *data;
    int *header;
    int size;
    void *local;

    if (!RouteGetLatch_8c01432a()) {
        return;
    }

    data = &var_demoBuf_8c1ba3c4[4];
reread:
    header = var_demoBuf_8c1ba3c4;
    size = header[0];
    var_currentCourse_8c1bb868.courseId_0x00 = header[1];
    var_driveMode_8c1bb8c8 = header[2];
    var_seed_8c157a64 = header[3];
    local = var_demoBuffer_8c1bc828;
    ReplayCodecInit_8c02f320();
    if (0) goto reread; /* Compiled out in the original; the retry is a guess. */
    ReplayCodecUnpack_8c02fa14(data, &local, size);
    syFree(var_demoBuf_8c1ba3c4);
    var_demoBuf_8c1ba3c4 = (int *) -1;
#if NAOMI_CHANGE_DEMO_QUEUES
    AsqFreeQueues_8c011f7e();
#endif
    TaskUninstall_8c014b66(task);
    GameStartSelectedCourse_8c01328c();
}

void AttractStart_8c0159ac()
{
    Task *installed_task;
    void *installed_state;
    TaskInstall_8c014ae8(
        var_tasks_8c1ba3c8, demoLoadTask_8c01594c, &installed_task, &installed_state, 0
    );
    installed_task->field_0x08 = 0;
    var_playMode_8c1bb8d0 = 2;
    var_isAttractDemo_8c1bb8d4 = 1;
    if (++var_demoIndex_8c1bb8d8 >= DEMO_COUNT) {
        var_demoIndex_8c1bb8d8 = 0;
    }
#if NAOMI_CHANGE_DEMO_QUEUES
    njGarbageTexture(var_tex_8c157af8, 0xc00);
    AsqInitQueues_8c011f36(3, 0, 0, 1);
#else
    AsqInitQueues_8c011f36(1,0,0,0);
#endif
    AsqResetQueues_8c011f6c();
    AsqRequestDat_8c011182(
        "\\SYSTEM",
        init_demos_8c044154[var_demoIndex_8c1bb8d8].filename,
        &var_demoBuf_8c1ba3c4
    );
    var_activeTrafficPreset_8c227e14 =
        init_demos_8c044154[var_demoIndex_8c1bb8d8].trafficPresetId_0x04;
    var_activePedPreset_8c22822c =
        init_demos_8c044154[var_demoIndex_8c1bb8d8].pedPresetId_0x08;
    RouteClearLatch_8c014322();
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteSetLatch_8c014330);
    return;
}

#if NAOMI_CHANGE_ATTRACT_GUIDE
/* Empty and uncalled. */
NM_STATIC void FUN_8c0280f8(void)
{
}

/* Requested by 025bb4's load task for every demo. */
void AttractRequestAssets_8c02817c(void)
{
    AsqRequestDat_8c011182("\\SYSTEM", "add_demo_parts.dat", &var_8c1d9094.res_0x04.tanim_0x04);
    AsqRequestDat_8c011182("\\SYSTEM", "add_demo.dat", &var_8c1d9094.res_0x04.contents_0x08);
    AsqRequestPvm_8c011ac0("\\SYSTEM", "add_demo.pvm", &var_8c1d9094.res_0x04, 1, 0);
}

void AttractClearBusCamera_8c0281ba(void)
{
    var_8c1d9094.busCamera_0x00 = 0;
}

STATIC void startExit_8c0281c2(AttractGuideState *state)
{
    state->phase_0x04++;
    SND_FADE_OUT_ADX();
    RenderStartFadeOut_8c022b60(30);
}

/* Ends the tour after 1800 frames, on the start switch or a credit. */
STATIC int tourWaitPhase_8c0281de(AttractGuideState *state)
{
    if (++state->timer_0x0c > 1800) {
        startExit_8c0281c2(state);
    }

    if (var_creditInfo_8c1d8d20.coinFlag_0x40 == 1) {
        if (CabinetGetSwitches_8c024c7e(1, 0x80)) {
            state->exit_0x28 = 2;
            startExit_8c0281c2(state);
        }
    } else {
        if (CabinetGetSwitches_8c024c7e(1, 0x80) && nlaCheckCreditEnough(0, 0)) {
            CabinetApplyVolume_8c024294(1);
            var_gameStarted_8c1d9128 = 1;
            state->exit_0x28 = 2;
            startExit_8c0281c2(state);
        } else {
            state->exit_0x28 = 1;
        }
        if (state->start_0x20 < (int) var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00 || state->start_0x24 < (int) var_creditInfo_8c1d8d20.player_0x00[0].remain_0x04) {
            startExit_8c0281c2(state);
        }
    }
    return 0;
}

STATIC int tourFadePhase_8c028260(AttractGuideState *state)
{
    if (var_isFading_8c226568 == 0) {
        return 1;
    }
    return 0;
}

STATIC int tourMode_8c0282b0(Task *task, AttractGuideState *state)
{
    if (init_tourPhases_8c061fd4[state->phase_0x04](state)) {
        return 1;
    }
    /* NAOMI has dead code here (it keeps state in a register), maybe
     * guideMode_8c0289ac's checks; the statement is a guess. */
    if (0) {
        state->exit_0x28 = 1;
    }
    return 0;
}

STATIC void nextPhase_8c0282d6(AttractGuideState *state)
{
    state->phase_0x04++;
    state->blink_0x10 = 0;
    state->bob_0x14 = 0;
    state->bobOffset_0x18 = 0.0f;
}

STATIC int guidePhase0_8c0282ea(AttractGuideState *state)
{
    var_cameraMode_8c227d9c = 1;
    var_8c1d9094.busCamera_0x00 = 1;
    if (var_isFading_8c226568 == 0) {
        state->frozen_0x08 = 0;
        state->timer_0x0c = 0;
        state->textWidth_0x1c = MessageBoxSetText_8c02aefc(init_guideTexts_8c061fdc[0]);
        MessageBoxScrollStart_8c04255a(state->textWidth_0x1c * 32, 0);
        nextPhase_8c0282d6(state);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    return 0;
}

STATIC int guidePhase1_8c028344(AttractGuideState *state)
{
    if (++state->timer_0x0c > 2) {
        state->frozen_0x08 = 1;
        state->timer_0x0c = 0;
        nextPhase_8c0282d6(state);
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    return 0;
}

STATIC int guidePhase2_8c028378(AttractGuideState *state)
{
    if (++state->bob_0x14 < 10) {
        state->bobOffset_0x18 += 1.0f;
    } else if (state->bob_0x14 < 19) {
        state->bobOffset_0x18 -= 1.0f;
    } else {
        state->bob_0x14 = 0;
    }
    SpriteDraw_8c014f54(564.0f, state->bobOffset_0x18 + 272.0f, -3.0f, &var_8c1d9094.res_0x04, 5);

    if (++state->blink_0x10 < 10) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -3.0f, &var_8c1d9094.res_0x04, 11);
    } else if (state->blink_0x10 > 18) {
        state->blink_0x10 = 0;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    MessageBoxScroll_8c042592(0, -5, 0, state->textWidth_0x1c * 32);

    if (++state->timer_0x0c > 30 && MessageBoxScrollWrapped_8c042554()) {
        state->timer_0x0c = 30;
        state->frozen_0x08 = 0;
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase3_8c028452(AttractGuideState *state)
{
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    if (++state->timer_0x0c > 60) {
        state->frozen_0x08 = 0;
        state->timer_0x0c = 0;
        state->textWidth_0x1c = MessageBoxSetText_8c02aefc(init_guideTexts_8c061fdc[1]);
        MessageBoxScrollStart_8c04255a(state->textWidth_0x1c * 32, 0);
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase4_8c0284a6(AttractGuideState *state)
{
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    MessageBoxScroll_8c042592(0, -5, 0, state->textWidth_0x1c * 32);
    if (++state->timer_0x0c > 60 && MessageBoxScrollWrapped_8c042554()) {
        state->timer_0x0c = 0;
        state->frozen_0x08 = 0;
        state->textWidth_0x1c = MessageBoxSetText_8c02aefc(init_guideTexts_8c061fdc[2]);
        MessageBoxScrollStart_8c04255a(state->textWidth_0x1c * 32, 1);
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase5_8c028558(AttractGuideState *state)
{
    if (++state->bob_0x14 < 10) {
        SpriteDraw_8c014f54(6.0f, 17.0f, -3.0f, &var_8c1d9094.res_0x04, 14);
    } else if (state->bob_0x14 < 20) {
        SpriteDraw_8c014f54(-20.0f, 17.0f, -3.0f, &var_8c1d9094.res_0x04, 15);
    } else {
        state->bob_0x14 = 0;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);

    if (++state->timer_0x0c > 159.0f) {
        state->timer_0x0c = 90;
        state->frozen_0x08 = 1;
        state->textWidth_0x1c = MessageBoxSetText_8c02aefc(init_guideTexts_8c061fdc[3]);
        MessageBoxScrollStart_8c04255a(state->textWidth_0x1c * 32, 0);
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase6_8c028608(AttractGuideState *state)
{
    if (++state->bob_0x14 < 10) {
        state->bobOffset_0x18 += 1.0f;
    } else if (state->bob_0x14 < 19) {
        state->bobOffset_0x18 -= 1.0f;
    } else {
        state->bob_0x14 = 0;
    }
    SpriteDraw_8c014f54(564.0f, state->bobOffset_0x18 + 307.0f, -3.0f, &var_8c1d9094.res_0x04, 5);

    if (++state->blink_0x10 < 10) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -3.0f, &var_8c1d9094.res_0x04, 10);
    } else if (state->blink_0x10 > 18) {
        state->blink_0x10 = 0;
    }
    MessageBoxScroll_8c042592(0, -5, 0, state->textWidth_0x1c * 32);
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);

    if (++state->timer_0x0c > 30 && MessageBoxScrollWrapped_8c042554()) {
        state->timer_0x0c = 0;
        state->frozen_0x08 = 0;
        state->textWidth_0x1c = MessageBoxSetText_8c02aefc(init_guideTexts_8c061fdc[2]);
        MessageBoxScrollStart_8c04255a(state->textWidth_0x1c * 32, 1);
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase7_8c0286f8(AttractGuideState *state)
{
    if (++state->bob_0x14 < 10) {
        SpriteDraw_8c014f54(6.0f, 17.0f, -3.0f, &var_8c1d9094.res_0x04, 14);
    } else if (state->bob_0x14 < 20) {
        SpriteDraw_8c014f54(-20.0f, 17.0f, -3.0f, &var_8c1d9094.res_0x04, 15);
    } else {
        state->bob_0x14 = 0;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);

    if (++state->timer_0x0c > 150) {
        state->timer_0x0c = 0;
        state->frozen_0x08 = 1;
        state->textWidth_0x1c = MessageBoxSetText_8c02aefc(init_guideTexts_8c061fdc[4]);
        MessageBoxScrollStart_8c04255a(state->textWidth_0x1c * 32, 0);
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase8_8c0287e2(AttractGuideState *state)
{
    if (++state->bob_0x14 < 10) {
        state->bobOffset_0x18 += 1.0f;
    } else if (state->bob_0x14 < 19) {
        state->bobOffset_0x18 -= 1.0f;
    } else {
        state->bob_0x14 = 0;
    }
    SpriteDraw_8c014f54(496.0f, state->bobOffset_0x18 + 240.0f, -3.0f, &var_8c1d9094.res_0x04, 5);

    if (++state->blink_0x10 < 10) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 7);
    } else if (state->blink_0x10 < 19) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    } else {
        state->blink_0x10 = 0;
    }
    MessageBoxScroll_8c042592(0, -5, 0, state->textWidth_0x1c * 32);

    if (++state->timer_0x0c > 30 && MessageBoxScrollWrapped_8c042554()) {
        state->timer_0x0c = 0;
        state->frozen_0x08 = 0;
        state->textWidth_0x1c = MessageBoxSetText_8c02aefc(init_guideTexts_8c061fdc[5]);
        MessageBoxScrollStart_8c04255a(state->textWidth_0x1c * 32, 0);
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase9_8c0288f0(AttractGuideState *state)
{
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    MessageBoxScroll_8c042592(0, -5, 0, state->textWidth_0x1c * 32);
    if (++state->timer_0x0c > 30 && MessageBoxScrollWrapped_8c042554()) {
        nextPhase_8c0282d6(state);
    }
    return 0;
}

STATIC int guidePhase10_8c028940(AttractGuideState *state)
{
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    state->phase_0x04++;
    SND_FADE_OUT_ADX();
    RenderStartFadeOut_8c022b60(30);
    return 0;
}

STATIC int guidePhase11_8c02897e(AttractGuideState *state)
{
    if (var_isFading_8c226568 == 0) {
        return 1;
    }
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.5f, &var_8c1d9094.res_0x04, 6);
    return 0;
}

STATIC int guideMode_8c0289ac(Task *task, AttractGuideState *state)
{
    if (init_guidePhases_8c061ff4[state->phase_0x04](state)) {
        return 1;
    }

    if (var_creditInfo_8c1d8d20.coinFlag_0x40 == 1) {
        if (CabinetGetSwitches_8c024c7e(1, 0x80)) {
            CabinetApplyVolume_8c024294(1);
            state->exit_0x28 = 2;
            state->phase_0x04 = 11;
        }
    } else {
        if (CabinetGetSwitches_8c024c7e(1, 0x80) && nlaCheckCreditEnough(0, 0)) {
            CabinetApplyVolume_8c024294(1);
            var_gameStarted_8c1d9128 = 1;
            if (state->phase_0x04 < 11) {
                state->exit_0x28 = 2;
                state->phase_0x04 = 11;
            }
        } else if (state->phase_0x04 < 11) {
            state->exit_0x28 = 1;
        }
        if (state->start_0x20 < (int) var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00 || state->start_0x24 < (int) var_creditInfo_8c1d8d20.player_0x00[0].remain_0x04) {
            if (state->phase_0x04 < 11) {
                state->phase_0x04 = 11;
                state->exit_0x28 = 1;
            }
        }
    }

    var_fuuFrame_8c1bc44c += 1.0f;
    if (var_fuuFrame_8c1bc44c >= var_fuuLastFrame_8c1bc450) {
        var_fuuFrame_8c1bc44c = 0.0f;
    }
    StopDrawMarker_8c02cd92(0);
    MessageBoxDrawText_8c02af1c(state->textWidth_0x1c);
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_8c1d9094.res_0x04, 0);
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &var_8c1d9094.res_0x04, 9);
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.0f, &var_8c1d9094.res_0x04, 1);
    SpriteDraw_8c014f54(0.0f, 0.0f, -3.0f, &var_8c1d9094.res_0x04, 2);
    return 0;
}

STATIC void guideTask_8c028b30(Task *task, void *state)
{
    AttractGuideState *guide = state;
    int exit;

    SndUpdateAdxVolFade_8c010a40();
    if (init_guideModes_8c062024[guide->mode_0x00](task, state)) {
        exit = guide->exit_0x28;
        RenderQueueReset_8c02239c();
        var_8c1d9094.busCamera_0x00 = 0;
        ReplayMenuFreeSessionAssets_8c016182();
        CourseMenuFreeResourceGroup_8c0185c4(&var_8c1d9094.res_0x04);
        switch (exit) {
        case 0:
            TitleStart_8c015fd6(0);
            break;
        case 1:
            TitleStart_8c015fd6(1);
            break;
        case 2:
            CabinetStartPlay_8c024976();
            CabinetInstallMotorSetup_8c024514();
            break;
        }
        return;
    }

    if (guide->frozen_0x08 == 0) {
        RenderQueueReset_8c02239c();
        TaskRunGroup_8c014b42(var_tasks_8c1ba5e8);
    }
    RenderDrawFrameMainOnly_8c022910();
    TitleDrawCoinStatus_8c02bcdc(1);
}

/* Starts the demo's overlay: the tour (CinematicStartTour_8c025af4) or the
 * guide's prompts, by demo. */
void AttractInstallGuide_8c028bd0(void)
{
    Task *task;
    void *rawState;
    AttractGuideState *state;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, guideTask_8c028b30, &task, &rawState, sizeof(AttractGuideState));
    state = rawState;
    memset(state, 0, sizeof(AttractGuideState));
    state->mode_0x00 = init_demoModes_8c06202c[var_demoIndex_8c1bb8d8];
    state->frozen_0x08 = 0;
    state->start_0x20 = var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00;
    state->start_0x24 = var_creditInfo_8c1d8d20.player_0x00[0].remain_0x04;
    var_gameStarted_8c1d9128 = 0;
    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, ReplayMenuDemoPlayTask_8c016bf4, &task, &rawState, 0);
    CabinetInstallIdCheck_8c02426a();

    switch (init_demoModes_8c06202c[var_demoIndex_8c1bb8d8]) {
    case 0:
        CinematicStartTour_8c025af4();
        break;
    case 1:
        MessageBoxOpenTextbox_8c02ae3e(95, 432, -4.5f, 640, 40, 0, 0, -1);
        break;
    }
}
#endif
