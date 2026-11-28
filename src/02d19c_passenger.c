/* @unit Passenger */

#include <shinobi.h>
#include <sg_sd.h>
#include "includes.h" /* STATIC */
#include "serial_debug.h"
#include "011120_asset_queues.h"
#include "1ba1c8_globals.h"
#include "014a9c_tasks.h"
#include "013ae8_route.h"
#include "015034_text.h"
#include "02239c_render_queue.h"
#include "022464_render.h"
#include "0100bc_sound.h"
#include "024b4c_bus_camera.h"
#include "02a9fc_message_box.h"
#include "02c884_stop.h"
#include "02d06c_stop_draw.h"
#include "02d19c_passenger.h"
#include "02b2f0_grading.h"
#include "01e27c_practice_menu.h"
#include "025870_cinematic.h"
#include "version.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

#define SEAT_COUNT 31

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    void *spot_0x00;
    int seat_0x04;
} ExitingSeat;

typedef struct {
    void *spot_0x00;
    Uint32 state_0x04;
    NJS_POINT3 pos_0x08;
    Uint32 spriteNo_0x14;
    float jitterX_0x18;
    float jitterZ_0x1c;
    Sint32 delay_0x20;
    Sint32 seat_0x24;
    Uint32 isSeated_0x28;
    Uint32 voice_0x2c;
    Uint32 soundIds_0x30[2];
} PassengerState;

/* Bus-local, indexed like var_seats_8c228718. */
typedef struct {
    float x;
    float z;
} SeatPos;

typedef struct {
    int phase_0x00;
    int subPhase_0x04;
} PassengerStopSceneState;

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void drawPassengerSprite_8c02d19c(int arg0);
STATIC void drawInterior_8c02d1f4(int arg0);
#if !NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP
STATIC void setCountUpStep_8c02d5d8(void);
#endif

/* ====================
 * Non-initialized Globals
 * ====================
 */

NJS_POINT3 var_boardSpot2_8c228910;
NJS_POINT3 var_boardSpot3_8c22891c;
NJS_POINT3 var_boardSpot1_8c228928;
NJS_POINT3 var_exitSpot1_8c228934;
NJS_POINT3 var_exitSpot2_8c228940;
NJS_POINT3 var_exitSpot3_8c22894c;

int var_passengersFadedOut_8c22895c;

NJS_ARGB var_passengerFadeColor_8c228960;
STATIC float var_8c228970;

int var_passengerActed_8c228958;

/* ====================
 * Initialized Globals
 * ====================
 */

STATIC SeatPos init_seatPositions_8c04c3e4[31] = {
    { 0.8399999737739563f, -0.33000001311302185f },
    { 0.8600000143051147f, 3.950000047683716f },
    { 0.8399999737739563f, 4.78000020980835f },
    { 0.8600000143051147f, 5.599999904632568f },
    { 0.5f, 6.400000095367432f },
    { 0.8399999737739563f, 6.400000095367432f },
    { 0.8600000143051147f, 7.25f },
    { 0.5400000214576721f, 7.25f },
    { -0.8399999737739563f, -0.33000001311302185f },
    { -0.8600000143051147f, 0.550000011920929f },
    { -0.8399999737739563f, 1.5f },
    { -0.8600000143051147f, 2.380000114440918f },
    { -0.8399999737739563f, 3.200000047683716f },
    { -0.8600000143051147f, 3.950000047683716f },
    { -0.8399999737739563f, 4.78000020980835f },
    { -0.8600000143051147f, 5.599999904632568f },
    { -0.5f, 6.400000095367432f },
    { -0.8399999737739563f, 6.400000095367432f },
    { -0.8600000143051147f, 7.25f },
    { -0.5400000214576721f, 7.25f },
    { 0.3499999940395355f, 0.14499999582767487f },
    { 0.20999999344348907f, 0.6399999856948853f },
    { 0.23999999463558197f, 1.600000023841858f },
    { 0.2199999988079071f, 3.4000000953674316f },
    { 0.2800000011920929f, 4.25f },
    { -0.019999999552965164f, 4.599999904632568f },
    { -0.20000000298023224f, 0.27000001072883606f },
    { -0.25f, 0.800000011920929f },
    { -0.28999999165534973f, 1.899999976158142f },
    { -0.20000000298023224f, 2.8399999141693115f },
    { -0.25600001215934753f, 4.0f },
};

/* Per pedestrian type; added to 0x32 (boarding) or 0x36 (exiting). */
STATIC Uint8 init_passengerVoiceVariant_8c04c4dc[] = {
    0x03, 0x03, 0x02, 0x01, 0x00, 0x00, 0x02, 0x01,
    0x02, 0x01, 0x00, 0x03, 0x02, 0x00, 0x00, 0x00,
    0x02, 0x03, 0x01, 0x00, 0x01, 0x01, 0x02, 0x00,
    0x01, 0x03, 0x03, 0x03, 0x03, 0x02, 0x02, 0x00,
    0x00, 0x02, 0x02, 0x03, 0x02, 0x02, 0x01, 0x02,
    0x02, 0x03, 0x03, 0x03, 0x01, 0x01, 0x02, 0x01,
    0x02, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x01,
    0x01, 0x01, 0x00, 0x01, 0x00, 0x00, 0x01, 0x01,
    0x03, 0x00, 0x00, 0x00,
};

/* ====================
 * Functions
 * ====================
 */

STATIC void drawPassengerSprite_8c02d19c(int arg0)
{
    PassengerState *state = (PassengerState *)arg0;
    int pedType = *(Sint8 *)state->spot_0x00;

    if (pedType >= 0x41
        || var_pedestrianAssets_8c1bbfdc[pedType].texlist_0x08 == (NJS_TEXLIST *)-1) {
        return;
    }

    var_passengerSprite_8c2288d8.tlist = var_pedestrianAssets_8c1bbfdc[*(Sint8 *)state->spot_0x00].texlist_0x08;
    var_passengerSprite_8c2288d8.p = state->pos_0x08;
    if (state->isSeated_0x28) {
        njDrawSprite3D(&var_passengerSprite_8c2288d8, state->spriteNo_0x14, 0x30);
    } else {
        njDrawSprite3D(&var_passengerSprite_8c2288d8, state->spriteNo_0x14, 0x32);
    }
}

STATIC void drawInterior_8c02d1f4(int arg0)
{
    njCnkSetSimpleLight(var_busSimpleLightDir_8c227db8.x, var_busSimpleLightDir_8c227db8.y, var_busSimpleLightDir_8c227db8.z);
    njSetTexture(var_interiorTexlist_8c1bc438);
    njCnkSimpleDrawObject(var_interiorNj_8c1bc43c);
}

STATIC void boardTask_8c02d21c(Task *task, PassengerState *state)
{
    switch (state->state_0x04) {
    case 1:
        if (var_passengersFadedOut_8c22895c != 0 && --state->delay_0x20 < 0) {
            state->pos_0x08.x = var_boardSpot1_8c228928.x + state->jitterX_0x18;
            state->pos_0x08.y = var_boardSpot1_8c228928.y;
            state->pos_0x08.z = var_boardSpot1_8c228928.z + state->jitterZ_0x1c;
            state->spriteNo_0x14 = 0x10;
            state->state_0x04 = 2;
            if (var_route_8c18ad1c != ROUTE_OME) {
                sdMidiPlay(var_midiHandles_8c0fcd28[state->voice_0x2c], 1, state->soundIds_0x30[0], 0);
            }
        }
        break;

    case 2:
        if (var_passengersFadedOut_8c22895c) {
            state->pos_0x08 = var_boardSpot2_8c228910;
            if (var_route_8c18ad1c != ROUTE_OME) {
                state->spriteNo_0x14 = 8;
            } else {
                state->spriteNo_0x14 = 0x18;
            }
            state->state_0x04 = 3;
            if (var_route_8c18ad1c != ROUTE_OME) {
                int note = AsqGetRandomInRangeB_8c0121be(3) + 0x1f;
                sdMidiPlay(var_midiHandles_8c0fcd28[5], 1, note, 0);
            }
        }
        RenderQueueDraw_8c0223ea(1, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 3:
        if (var_passengersFadedOut_8c22895c) {
            state->pos_0x08.x = var_boardSpot3_8c22891c.x + state->jitterX_0x18;
            state->pos_0x08.y = var_boardSpot3_8c22891c.y;
            state->pos_0x08.z = var_boardSpot3_8c22891c.z + state->jitterZ_0x1c;
            state->state_0x04 = 4;
            if (var_route_8c18ad1c != ROUTE_OME) {
                sdMidiPlay(var_midiHandles_8c0fcd28[state->voice_0x2c], 1, state->soundIds_0x30[1], 0);
            }
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 4:
        if (var_passengersFadedOut_8c22895c) {
            int slot = AsqGetRandomInRangeA_8c012178(31);

            while (var_seats_8c228718[slot] != -1) {
                slot++;
                if (slot >= 31) {
                    slot = 0;
                }
            }
            var_seats_8c228718[slot] = (int)state->spot_0x00;
            state->pos_0x08.x = init_seatPositions_8c04c3e4[slot].x;
            state->pos_0x08.z = init_seatPositions_8c04c3e4[slot].z;
            if (slot < 0x14) {
                state->spriteNo_0x14 = 0x20;
                state->pos_0x08.y -= 0.18000000715255737f;
            } else if (slot < 0x1a) {
                state->spriteNo_0x14 = 0x22;
            } else {
                state->spriteNo_0x14 = 0x23;
            }
            state->state_0x04 = 5;
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 5:
        if (var_passengerFadeColor_8c228960.a >= 1.0f) {
            state->state_0x04 = 0;
            state->isSeated_0x28 = 1;
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 0:
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        return;
    }

    var_passengerActed_8c228958 = 1;
}

STATIC void exitTask_8c02d46c(Task *task, PassengerState *state)
{
    switch (state->state_0x04) {
    case 0:
        if (var_passengersFadedOut_8c22895c != 0 && --state->delay_0x20 < 0) {
            state->state_0x04 = 6;
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 6:
        if (var_passengerFadeColor_8c228960.a >= 1.0f) {
            state->isSeated_0x28 = 0;
        }
        if (var_passengersFadedOut_8c22895c) {
            var_seats_8c228718[state->seat_0x24] = -1;
            state->pos_0x08.x = var_exitSpot1_8c228934.x + state->jitterX_0x18;
            state->pos_0x08.z = var_exitSpot1_8c228934.z + state->jitterZ_0x1c;
            if (var_route_8c18ad1c != ROUTE_OME) {
                state->spriteNo_0x14 = 0x10;
            } else {
                state->spriteNo_0x14 = 0x20;
            }
            state->state_0x04 = 7;
            if (var_route_8c18ad1c == ROUTE_OME) {
                sdMidiPlay(var_midiHandles_8c0fcd28[state->voice_0x2c], 1, state->soundIds_0x30[0], 0);
            }
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 7:
        if (var_passengersFadedOut_8c22895c) {
            state->pos_0x08 = var_exitSpot2_8c228940;
            state->state_0x04 = 8;
            if (var_route_8c18ad1c == ROUTE_OME) {
                int note = AsqGetRandomInRangeB_8c0121be(3) + 0x1f;
                sdMidiPlay(var_midiHandles_8c0fcd28[5], 1, note, 0);
            }
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 8:
        if (var_passengersFadedOut_8c22895c) {
            state->pos_0x08.x = var_exitSpot3_8c22894c.x + state->jitterX_0x18;
            state->pos_0x08.y = var_exitSpot3_8c22894c.y;
            state->pos_0x08.z = var_exitSpot3_8c22894c.z + state->jitterZ_0x1c;
            state->spriteNo_0x14 = 0x18;
            state->state_0x04 = 9;
            if (var_route_8c18ad1c == ROUTE_OME) {
                sdMidiPlay(var_midiHandles_8c0fcd28[state->voice_0x2c], 1, state->soundIds_0x30[1], 0);
            }
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
        break;

    case 9:
        if (var_passengersFadedOut_8c22895c) {
            TaskUninstall_8c014b66(task);
            return;
        }
        RenderQueueDraw_8c0223ea(1, drawPassengerSprite_8c02d19c, (int)state);
        break;
    }

    var_passengerActed_8c228958 = 1;
}

/* A seated passenger who isn't getting off at this stop. */
STATIC void seatedTask_8c02d5ca(Task *task, void *state)
{
    RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawPassengerSprite_8c02d19c, (int)state);
}

#if !NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP
STATIC void setCountUpStep_8c02d5d8(void)
{
    int remaining = var_runState_8c2285c4.scheduleTime_0x14 - var_runState_8c2285c4.runClock_0x18;

    if (remaining < 0x32) {
        var_runState_8c2285c4.clockCatchUpStep_0x1c = 0xa;
    } else {
        var_runState_8c2285c4.clockCatchUpStep_0x1c = remaining / 5;
    }
}
#endif

STATIC void stopSceneTask_8c02d644(Task *task, PassengerStopSceneState *state)
{

    RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, drawInterior_8c02d1f4, 0);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, StopDrawLightBegin_8c02d0fc, 0);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, StopDrawLightBegin_8c02d0fc, 0);
    /* The original has dead code here, probably a compiled-out draw (it
     * still shapes the registers); the call is a guess. */
    if (0) {
        RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, StopDrawLightEnd_8c02d146, 0);
    }

    switch (state->phase_0x00) {
    case 0:
        if (var_isFading_8c226568 == 0) {
            state->phase_0x00 = 1;
        }
        var_runState_8c2285c4.runClock_0x18++;
        TaskRunGroup_8c014b42((Task *)var_stopTaskGroup_8c2288f8);
        break;

    case 1: {
        /* The demo plays the whole passenger exchange within one frame. */
        do {
            switch (state->subPhase_0x04) {
            case 0:
                if ((var_passengerFadeColor_8c228960.a -= 0.06666667014360428f) <= 0.0f) {
                    var_passengerFadeColor_8c228960.a = 0.0f;
                    var_passengersFadedOut_8c22895c = 1;
                    state->subPhase_0x04 = 1;
                } else {
                    var_passengersFadedOut_8c22895c = 0;
                }
                break;
            case 1:
                if ((var_passengerFadeColor_8c228960.a += 0.06666667014360428f) >= 1.0f) {
                    var_passengerFadeColor_8c228960.a = 1.0f;
                    state->subPhase_0x04 = 0;
                }
                var_passengersFadedOut_8c22895c = 0;
                break;
            }

            var_passengerActed_8c228958 = 0;
            TaskRunGroup_8c014b42((Task *)var_stopTaskGroup_8c2288f8);
            if (var_passengerActed_8c228958 == 0) {
                if (var_cutsceneActive_8c1bb900 == 0 || var_playMode_8c1bb8d0 != PLAY_MODE_NORMAL) {
                    var_runState_8c2285c4.runPhase_0x00 = 2;
                    state->phase_0x00 = 5;
#if !NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP
                    setCountUpStep_8c02d5d8();
#endif
                } else {
                    state->phase_0x00 = 2;
                    var_fadeRequest_8c226564 = FADE_REQUEST_OUT;
                }
                var_runState_8c2285c4.runClock_0x18++;
                break;
            }
            var_runState_8c2285c4.runClock_0x18++;
        } while (var_playMode_8c1bb8d0 == PLAY_MODE_DEMO);
        break;
    }

    case 2:
        if (var_isFading_8c226568 == 0) {
            state->phase_0x00 = 3;
            var_fadeRequest_8c226564 = FADE_REQUEST_IN;
            var_sceneVisible_8c226560 = 0;
            MessageBoxStart_8c02ad8c();
        }
        TaskRunGroup_8c014b42((Task *)var_stopTaskGroup_8c2288f8);
        break;

    case 3:
        if (var_messageBoxActive_8c22847c == 0) {
            state->phase_0x00 = 4;
        }
        break;

    case 4:
        if (RouteGetLatch_8c01432a() != 0 && var_isFading_8c226568 == 0) {
            var_runState_8c2285c4.runPhase_0x00 = 2;
            state->phase_0x00 = 5;
#if !NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP
            setCountUpStep_8c02d5d8();
#endif
        }
        TaskRunGroup_8c014b42((Task *)var_stopTaskGroup_8c2288f8);
        break;

    case 5:
#if !NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP
        if (var_runState_8c2285c4.runClock_0x18 < var_runState_8c2285c4.scheduleTime_0x14) {
            var_runState_8c2285c4.runClock_0x18 += var_runState_8c2285c4.clockCatchUpStep_0x1c;
            if (var_runState_8c2285c4.runClock_0x18 >= var_runState_8c2285c4.scheduleTime_0x14) {
                var_runState_8c2285c4.runClock_0x18 = var_runState_8c2285c4.scheduleTime_0x14;
            }
            if (var_playMode_8c1bb8d0 == PLAY_MODE_NORMAL) {
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 6, 0);
            }
            TaskRunGroup_8c014b42((Task *)var_stopTaskGroup_8c2288f8);
        } else
#endif
        {
            StopUninstallGroup_8c02ca96();
            njReleaseTexture(var_interiorTexlist_8c1bc438);
            if (var_playMode_8c1bb8d0 == PLAY_MODE_PRACTICE) {
                var_cameraMode_8c227d9c = 2;
                var_cameraCueState_8c227da4 = 0;
                BusCameraApplyMode_8c024f32();
            } else {
                if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
                    BusCameraRestoreState_8c024b86();
                }
            }

            var_busState_8c1bb9d0.base.driveState_0x2b4 = 1;
            if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE && var_route_8c18ad1c == ROUTE_OME &&
                var_currentSegment_8c228708 == 0) {
                var_busState_8c1bb9d0.base.signalSide_0x25c = 1;
            } else {
                var_busState_8c1bb9d0.base.signalSide_0x25c = 2;
            }

            var_viewLayout_8c22655c = 2;

            if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
                int track;

                switch (var_route_8c18ad1c) {
#if NAOMI_CHANGE_STOP_BGM_ADX
                case ROUTE_WANGAN:
                    track = var_timeOfDay_8c18ad20 + 4;
                    break;
                case ROUTE_SHINJUKU:
                    track = var_timeOfDay_8c18ad20 + 1;
                    break;
                case ROUTE_OME:
                    break;
#else
                case ROUTE_WANGAN:
                    track = var_timeOfDay_8c18ad20 + 8;
                    break;
                case ROUTE_SHINJUKU:
                    track = var_timeOfDay_8c18ad20 + 2;
                    break;
                case ROUTE_OME:
                    track = var_timeOfDay_8c18ad20 + 5;
                    break;
#endif
                }
                SndPlayAdx_8c010cd6(0, track);
            }

            TaskUninstall_8c014b66(task);
            return;
        }
        break;

    default:
        break;
    }

    RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, StopDrawLightEnd_8c02d146, 0);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_CABIN, StopDrawLightEnd_8c02d146, 0);
}

/* Replaces the stop scene in practice lessons without passengers. */
STATIC void skipStopTask_8c02d8f0(Task *task, void *state)
{
    if (var_isFading_8c226568 == 0) {
        var_busState_8c1bb9d0.base.driveState_0x2b4 = 1; /* driving */
        var_viewLayout_8c22655c = 0;
#if NAOMI_CHANGE_SKIP_STOP_PLAYS_BGM
        var_cameraCueState_8c227da4 = 0;
        {
            int track;

            switch (var_route_8c18ad1c) {
            case ROUTE_WANGAN:
                track = var_timeOfDay_8c18ad20 + 4;
                break;
            case ROUTE_SHINJUKU:
                if (var_isAttractDemo_8c1bb8d4 == 0) {
                    track = var_timeOfDay_8c18ad20 + 1;
                } else {
                    track = 2;
                }
                break;
            case ROUTE_OME:
                break;
            }
            SndPlayAdx_8c010cd6(0, track);
        }
#else
        var_cameraMode_8c227d9c = 2;
        var_cameraCueState_8c227da4 = 0;
        BusCameraApplyMode_8c024f32();
#endif
        TaskUninstall_8c014b66(task);
    }
}

void PassengerStopSceneInit_8c02d968(void)
{
    Task *task;
    PassengerState *state;
    PassengerStopSceneState *rawState;
    int i, n, count, randIdx;
    ExitingSeat *matched;
    ExitingSeat tmp;

#if NAOMI_CHANGE_RELINE_BUS
    if (var_relineMode_8c1d8d1c != 1) {
#else
    if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE || (var_practiceRules_8c226410 & 8) == 8) {
#endif
        TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &stopSceneTask_8c02d644, &task, (void **)&rawState, 8);
        rawState->phase_0x00 = 0;
        rawState->subPhase_0x04 = 0;
    } else {
        TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &skipStopTask_8c02d8f0, &task, (void **)&rawState, 0);
        var_runState_8c2285c4.runPhase_0x00 = 2;
        return;
    }

    njSetTexture(var_interiorTexlist_8c1bc438);
    njLoadCacheTexture(var_interiorTexlist_8c1bc438);
    CinematicBoardingCamera_8c025870();

    switch (var_route_8c18ad1c) {
    case ROUTE_WANGAN:
    case ROUTE_SHINJUKU:
        var_boardSpot1_8c228928.x = -1.6f;
        var_boardSpot1_8c228928.y = 0.0f;
        var_boardSpot1_8c228928.z = 0.9f;
        njCalcPoint(&var_busState_8c1bb9d0.base.worldMatrix_0x084, &var_boardSpot1_8c228928, &var_boardSpot1_8c228928);

        var_boardSpot2_8c228910.x = 0.15f;
        var_boardSpot2_8c228910.y = 0.68f;
        var_boardSpot2_8c228910.z = 0.27f;

        var_boardSpot3_8c22891c.x = 0.128f;
        var_boardSpot3_8c22891c.y = 0.68f;
        var_boardSpot3_8c22891c.z = 0.76f;

        var_exitSpot1_8c228934.x = 0.35f;
        var_exitSpot1_8c228934.y = 0.68f;
        var_exitSpot1_8c228934.z = 3.0f;

        var_exitSpot2_8c228940.x = 1.0f;
        var_exitSpot2_8c228940.y = 0.35f;
        var_exitSpot2_8c228940.z = 2.8f;

        var_exitSpot3_8c22894c.x = -1.39f;
        var_exitSpot3_8c22894c.y = 0.0f;
        var_exitSpot3_8c22894c.z = 2.63f;
        njCalcPoint(&var_busState_8c1bb9d0.base.worldMatrix_0x084, &var_exitSpot3_8c22894c, &var_exitSpot3_8c22894c);
        break;
    case ROUTE_OME:
        var_boardSpot1_8c228928.x = -1.39f;
        var_boardSpot1_8c228928.y = 0.0f;
        var_boardSpot1_8c228928.z = 2.63f;
        njCalcPoint(&var_busState_8c1bb9d0.base.worldMatrix_0x084, &var_boardSpot1_8c228928, &var_boardSpot1_8c228928);

        var_boardSpot2_8c228910.x = 1.0f;
        var_boardSpot2_8c228910.y = 0.35f;
        var_boardSpot2_8c228910.z = 2.8f;

        var_boardSpot3_8c22891c.x = 0.35f;
        var_boardSpot3_8c22891c.y = 0.68f;
        var_boardSpot3_8c22891c.z = 3.0f;

        var_exitSpot1_8c228934.x = 0.128f;
        var_exitSpot1_8c228934.y = 0.68f;
        var_exitSpot1_8c228934.z = 0.76f;

        var_exitSpot2_8c228940.x = 0.15f;
        var_exitSpot2_8c228940.y = 0.68f;
        var_exitSpot2_8c228940.z = 0.27f;

        var_exitSpot3_8c22894c.x = -1.6f;
        var_exitSpot3_8c22894c.y = 0.0f;
        var_exitSpot3_8c22894c.z = 0.9f;
        njCalcPoint(&var_busState_8c1bb9d0.base.worldMatrix_0x084, &var_exitSpot3_8c22894c, &var_exitSpot3_8c22894c);
        break;
    }

    var_passengersFadedOut_8c22895c = 0;
    var_passengerFadeColor_8c228960.a = 0.0f;
    var_passengerFadeColor_8c228960.r = 1.0f;
    var_passengerFadeColor_8c228960.g = 1.0f;
    var_passengerFadeColor_8c228960.b = 1.0f;

    n = 0;
    for (i = 0; i < SEAT_COUNT; i++) {
        if (var_seats_8c228718[i] != -1) {
            n++;
        }
    }

    var_stopTaskGroup_8c2288f8 = (void *)syMalloc((var_waitingPassengerCount_8c228794 + n + 1) * sizeof(Task));
    TaskInitGroup_8c014a9c(var_stopTaskGroup_8c2288f8, var_waitingPassengerCount_8c228794 + n);

    for (i = 0; i < var_waitingPassengerCount_8c228794; i++) {
        TaskInstall_8c014ae8((Task *)var_stopTaskGroup_8c2288f8, &boardTask_8c02d21c, &task,
                           (void **)&state, sizeof(PassengerState));
        state->spot_0x00 = var_waitingPassengers_8c228798[i].spot_0x00;
        state->state_0x04 = 1;
        state->pos_0x08 = var_waitingPassengers_8c228798[i].pos_0x04;
        state->jitterX_0x18 = ((float)rand() / 32768.0f) * 0.2f;
        state->jitterZ_0x1c = ((float)rand() / 32768.0f) * 0.2f;
        state->delay_0x20 = i;
        state->isSeated_0x28 = 0;
        state->voice_0x2c = i % 4;
        state->soundIds_0x30[0] = init_passengerVoiceVariant_8c04c4dc[*(char *)state->spot_0x00] + 0x32;
        state->soundIds_0x30[1] = state->soundIds_0x30[0] + 4;
        var_passengerCount_8c1bb8e4++;
    }

    /* Passengers whose destination is this segment get off, in random order. */
    matched = (ExitingSeat *)syMalloc(SEAT_COUNT * sizeof(ExitingSeat));
    count = 0;
    for (i = 0; i < SEAT_COUNT; i++) {
        if (var_seats_8c228718[i] != -1) {
            if (*((char *)var_seats_8c228718[i] + 1) == (char)var_currentSegment_8c228708) {
                matched[count].spot_0x00 = (void *)var_seats_8c228718[i];
                matched[count].seat_0x04 = i;
                count++;
            } else {
                TaskInstall_8c014ae8((Task *)var_stopTaskGroup_8c2288f8, &seatedTask_8c02d5ca, &task,
                                   (void **)&state, sizeof(PassengerState));
                state->spot_0x00 = (void *)var_seats_8c228718[i];
                state->pos_0x08.x = init_seatPositions_8c04c3e4[i].x;
                state->pos_0x08.y = var_exitSpot1_8c228934.y;
                state->pos_0x08.z = init_seatPositions_8c04c3e4[i].z;
                if (i < 0x14) {
                    state->spriteNo_0x14 = 0x20;
                    state->pos_0x08.y -= 0.18f;
                } else if (i < 0x1a) {
                    state->spriteNo_0x14 = 0x22;
                } else {
                    state->spriteNo_0x14 = 0x23;
                }
                state->isSeated_0x28 = 1;
            }
        }
    }

    for (i = 0; i < count; i++) {
        randIdx = AsqGetRandomInRangeA_8c012178(count);
        tmp = matched[i];
        matched[i] = matched[randIdx];
        matched[randIdx] = tmp;
    }

    /* Drawn at the i-th seat, not their own; seat_0x24 is the one to free. */
    for (i = 0; i < count; i++) {
        TaskInstall_8c014ae8((Task *)var_stopTaskGroup_8c2288f8, &exitTask_8c02d46c, &task,
                           (void **)&state, sizeof(PassengerState));
        state->spot_0x00 = matched[i].spot_0x00;
        state->state_0x04 = 0;
        state->pos_0x08.x = init_seatPositions_8c04c3e4[i].x;
        state->pos_0x08.y = var_exitSpot1_8c228934.y;
        state->pos_0x08.z = init_seatPositions_8c04c3e4[i].z;
        if (i < 0x14) {
            state->spriteNo_0x14 = 0x20;
            state->pos_0x08.y -= 0.18f;
        } else if (i < 0x1a) {
            state->spriteNo_0x14 = 0x22;
        } else {
            state->spriteNo_0x14 = 0x23;
        }
        state->jitterX_0x18 = ((float)rand() / 32768.0f) * 0.2f;
        state->jitterZ_0x1c = ((float)rand() / 32768.0f) * 0.2f;
        state->delay_0x20 = i;
        state->seat_0x24 = matched[i].seat_0x04;
        state->isSeated_0x28 = 1;
        state->voice_0x2c = i % 4;
        state->soundIds_0x30[0] = init_passengerVoiceVariant_8c04c4dc[*(char *)state->spot_0x00] + 0x36;
        state->soundIds_0x30[1] = state->soundIds_0x30[0] - 8;
    }

    syFree(matched);
}
