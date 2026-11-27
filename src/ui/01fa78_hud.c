/* @unit Hud */
#include <shinobi.h>

#include "01fa78_hud.h"
#include "014a9c_tasks.h"
#include "014f54_sprite.h"
#include "015034_text.h"
#include "02239c_render_queue.h"
#include "028258_signal.h"
#include "02b464_grading.h"
#include "1ba1c8_globals.h"
#include "includes.h" /* STATIC, VERSION */
#include "serial_debug.h"

/* ====================
 * Type Declarations
 * ====================
 */

/* The driver-comment popup on screen. blinkIconId_0x04 blinks on top of
 * marks 0x1e-0x50, the lane changes. */
typedef struct {
    int markSpriteId_0x00;
    int blinkIconId_0x04;
    int displayTimer_0x08;
    int blinkCounter_0x0c;
} HudMarkState;

/* ====================
 * Non-initialized Globals
 * ====================
 */

void* var_8c226434;
void* var_8c226438;
HudState var_hudState_8c22643c;
STATIC NJS_POLYGON_VTX var_tachoNeedleVerts_8c226478[3];
STATIC HudMarkState var_hudMark_8c2264a8;

/* ====================
 * Initialized Globals
 * ====================
 */

/* Green fill of the driver-points meter; drawHud_8c01fbac moves its right
 * edge. */
STATIC NJS_POLYGON_VTX init_pointsMeterFill_8c045334[4] = {
    { 38.0f, 432.0f, 0.82644624f, 0xFF00F400 },
    { 38.0f, 444.0f, 0.82644624f, 0xFF00F400 },
    { 0.0f, 432.0f, 0.82644624f, 0xFF00F400 },
    { 0.0f, 444.0f, 0.82644624f, 0xFF00F400 },
};

/* The meter's red full-scale track, x=38..240, behind the fill. */
STATIC NJS_POLYGON_VTX init_pointsMeterTrack_8c045374[4] = {
    { 38.0f, 432.0f, 0.8130081f, 0xFFB80000 },
    { 38.0f, 444.0f, 0.8130081f, 0xFFB80000 },
    { 240.0f, 432.0f, 0.8130081f, 0xFFB80000 },
    { 224.0f, 444.0f, 0.8130081f, 0xFFB80000 },
};

/* Half-transparent backdrop under the bottom HUD strip. */
STATIC NJS_POLYGON_VTX init_hudPanel_8c0453b4[6] = {
    { 0.0f, 425.0f, 0.8064516f, 0x80000000 },
    { 0.0f, 479.0f, 0.8064516f, 0x80000000 },
    { 242.0f, 425.0f, 0.8064516f, 0x80000000 },
    { 639.0f, 479.0f, 0.8064516f, 0x80000000 },
    { 289.0f, 386.0f, 0.8064516f, 0x80000000 },
    { 639.0f, 386.0f, 0.8064516f, 0x80000000 },
};

/* Tachometer needle triangle, in local space. */
STATIC NJS_POINT3 init_tachoNeedle_8c045414[3] = {
    { 0.0f, -2.0f, 0.8196721f },
    { 0.0f, 2.0f, 0.8196721f },
    { -40.0f, 0.0f, 0.8196721f },
};

/* ====================
 * Functions
 * ====================
 */

STATIC void showMark_8c01fa78(int spriteId, int frames) {
    var_hudMark_8c2264a8.markSpriteId_0x00 = spriteId;
    var_hudMark_8c2264a8.displayTimer_0x08 = frames;
}

/* HH:MM:SS from a 30fps frame count. */
STATIC void drawTimeDigits_8c01fa80(int frames, float y, int spriteBase) {
    int hours = frames / 108000;
    int minutes = (frames % 108000) / 1800;
    int seconds = (frames % 1800) / 30;

    SpriteDraw_8c014f54(448.0f, y, -1.21f, &var_busStopTexlist_8c1bc424, spriteBase + hours % 10);
    SpriteDraw_8c014f54(436.0f, y, -1.21f, &var_busStopTexlist_8c1bc424, spriteBase + hours / 10);
    SpriteDraw_8c014f54(477.0f, y, -1.21f, &var_busStopTexlist_8c1bc424, spriteBase + minutes % 10);
    SpriteDraw_8c014f54(465.0f, y, -1.21f, &var_busStopTexlist_8c1bc424, spriteBase + minutes / 10);
    SpriteDraw_8c014f54(506.0f, y, -1.21f, &var_busStopTexlist_8c1bc424, spriteBase + seconds % 10);
    SpriteDraw_8c014f54(494.0f, y, -1.21f, &var_busStopTexlist_8c1bc424, spriteBase + seconds / 10);
}

STATIC void drawHud_8c01fbac(int signalMarkId) {
    Angle angle;
    Sint32 speed;
    NJS_POINT3 *needle;

    if (var_playMode_8c1bb8d0 == PLAY_MODE_DEMO) {
        return;
    }

    if (var_hudMark_8c2264a8.displayTimer_0x08 != 0) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -1.21f, &var_markTexlist_8c1bc418, var_hudMark_8c2264a8.markSpriteId_0x00);
    }
    if (var_hudMark_8c2264a8.blinkIconId_0x04 != 0) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -1.2f, &var_markTexlist_8c1bc418, var_hudMark_8c2264a8.blinkIconId_0x04);
    }
    if (signalMarkId != 0) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -1.21f, &var_markTexlist_8c1bc418, signalMarkId);
    }

    /* One slot, by stopPhase_0x20: the drive instruction, a fixed
     * signal-reminder icon, or the next-stop icon. Hidden 2 frames in every 8
     * for its first 60 frames. */
    switch (var_runState_8c2285c4.stopPhase_0x20) {
    case 0:
    case 4:
        if (var_hudState_8c22643c.driveMarkIcon_0x14 != -1) {
            if (var_hudState_8c22643c.blinkTimer_0x18 > 60 || (var_hudState_8c22643c.blinkTimer_0x18 & 6) != 0) {
                SpriteDraw_8c014f54(0.0f, 0.0f, -1.2f, &var_busStopTexlist_8c1bc424, var_hudState_8c22643c.driveMarkIcon_0x14);
            }
        }
        break;
    case 1:
        if (var_hudState_8c22643c.driveMarkIcon_0x14 != -1) {
            if (var_hudState_8c22643c.blinkTimer_0x18 > 60 || (var_hudState_8c22643c.blinkTimer_0x18 & 6) != 0) {
                SpriteDraw_8c014f54(0.0f, 0.0f, -1.2f, &var_busStopTexlist_8c1bc424, 0x1e);
            }
        }
        break;
    case 2:
        if (var_hudState_8c22643c.blinkTimer_0x18 > 60 || (var_hudState_8c22643c.blinkTimer_0x18 & 6) != 0) {
            SpriteDraw_8c014f54(0.0f, 0.0f, -1.2f, &var_busStopTexlist_8c1bc424, 0x1f);
        }
        break;
    }

    /* The bottom corner sits 16px left of the top, for the track's slanted
     * end. */
    init_pointsMeterFill_8c045334[2].x =
        (var_hudState_8c22643c.pointsMeter_0x1c.displayedValue_0x00 * 202.0f)
        / (float)var_runState_8c2285c4.driverPointsMax_0x10 + 38.0f;
    init_pointsMeterFill_8c045334[3].x = init_pointsMeterFill_8c045334[2].x - 16.0f;
    if (init_pointsMeterFill_8c045334[3].x < 38.0f) {
        init_pointsMeterFill_8c045334[3].x = 38.0f;
    }
    njDrawPolygon(init_pointsMeterFill_8c045334, 4, 0);
    njDrawPolygon(init_pointsMeterTrack_8c045374, 4, 0);
    njDrawPolygon(init_hudPanel_8c0453b4, 6, 1);

    if (var_busState_8c1bb9d0.base.blinker_0x080 & 2) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -1.21f, &var_busStopTexlist_8c1bc424, 0x25);
    }
    if (var_busState_8c1bb9d0.base.blinker_0x080 & 4) {
        SpriteDraw_8c014f54(0.0f, 0.0f, -1.21f, &var_busStopTexlist_8c1bc424, 0x26);
    }

    /* The original has dead code around here calling one function twice
     * (it still shapes the code); these statements are a guess. */
    if (0) {
        njPrintF(NJM_LOCATION(1, 1), var_hudState_8c22643c.engineRpm_0x2c, 4);
        njPrintF(NJM_LOCATION(1, 2), var_busState_8c1bb9d0.targetRpm_0x2e8, 4);
    }

    /* The needle eases 200 rpm/frame toward 0 when off, 500 when cranking,
     * and targetRpm_0x2e8 (floored at 500) when running. */
    switch (var_busState_8c1bb9d0.engineState_0x2e0) {
    case 0:
        if (var_hudState_8c22643c.engineRpm_0x2c > 0.0f) {
            var_hudState_8c22643c.engineRpm_0x2c -= 200.0f;
            if (var_hudState_8c22643c.engineRpm_0x2c < 0.0f) {
                var_hudState_8c22643c.engineRpm_0x2c = 0.0f;
            }
        }
        break;

    case 1:
        if (var_hudState_8c22643c.engineRpm_0x2c <= 500.0f) {
            var_hudState_8c22643c.engineRpm_0x2c += 200.0f;
            if (var_hudState_8c22643c.engineRpm_0x2c > 500.0f) {
                var_hudState_8c22643c.engineRpm_0x2c = 500.0f;
            }
        } else {
            var_hudState_8c22643c.engineRpm_0x2c -= 200.0f;
            if (var_hudState_8c22643c.engineRpm_0x2c >= 500.0f) break;
            var_hudState_8c22643c.engineRpm_0x2c = 500.0f;
        }
        break;

    case 2:
        if (var_busState_8c1bb9d0.targetRpm_0x2e8 <= 500.0f) {
            var_hudState_8c22643c.engineRpm_0x2c = 500.0f;
        } else if (var_hudState_8c22643c.engineRpm_0x2c <= var_busState_8c1bb9d0.targetRpm_0x2e8) {
            var_hudState_8c22643c.engineRpm_0x2c += 200.0f;
            if (var_hudState_8c22643c.engineRpm_0x2c > var_busState_8c1bb9d0.targetRpm_0x2e8) {
                var_hudState_8c22643c.engineRpm_0x2c = var_busState_8c1bb9d0.targetRpm_0x2e8;
            }
        } else {
            var_hudState_8c22643c.engineRpm_0x2c -= 200.0f;
            if (var_hudState_8c22643c.engineRpm_0x2c < var_busState_8c1bb9d0.targetRpm_0x2e8) {
                var_hudState_8c22643c.engineRpm_0x2c = var_busState_8c1bb9d0.targetRpm_0x2e8;
            }
        }
        break;
    }

    njUnitMatrix(&var_scratchMatrix_8c1bc46c);
    njTranslate(&var_scratchMatrix_8c1bc46c, 320.0f, 436.0f, 0.0f);
    angle = ((Sint32)var_hudState_8c22643c.engineRpm_0x2c * 32768) / 6000;
    njRotateZ(&var_scratchMatrix_8c1bc46c, angle);
    needle = init_tachoNeedle_8c045414;
    njCalcPoint(&var_scratchMatrix_8c1bc46c, &needle[0], (NJS_POINT3 *)&var_tachoNeedleVerts_8c226478[0]);
    njCalcPoint(&var_scratchMatrix_8c1bc46c, &needle[1], (NJS_POINT3 *)&var_tachoNeedleVerts_8c226478[1]);
    njCalcPoint(&var_scratchMatrix_8c1bc46c, &needle[2], (NJS_POINT3 *)&var_tachoNeedleVerts_8c226478[2]);
    njDrawPolygon(var_tachoNeedleVerts_8c226478, 3, 0);

    speed = (Sint32)((var_busState_8c1bb9d0.base.speed_0x27c * 108000.0f) / 1000.0f);
    if (speed < 0) {
        speed = -speed;
    }

    SpriteDraw_8c014f54(320.0f, 420.0f, -1.21f, &var_busStopTexlist_8c1bc424, speed % 10);
    SpriteDraw_8c014f54(308.0f, 420.0f, -1.21f, &var_busStopTexlist_8c1bc424, speed / 10);

    drawTimeDigits_8c01fa80(var_runState_8c2285c4.scheduleTime_0x14, 402.0f, 10);
    drawTimeDigits_8c01fa80(var_runState_8c2285c4.runClock_0x18, 423.0f, 20);

    SpriteDraw_8c014f54(0.0f, 0.0f, -1.23f, &var_busStopTexlist_8c1bc424, 0x24);
}

/* Turns the map's marks (wipers, gear, headlights, lane change) into
 * driver-comment popups, ramps the points meter and queues drawHud_8c01fbac. */
STATIC void updateTask_8c01ff48() {
    unsigned int driveMark = var_busState_8c1bb9d0.markDriveFlags_0x3b0 & 7;
    unsigned int wiper;
    unsigned int gear;
    int lane;
    int cue;
    int signalMarkId;

    if (var_hudState_8c22643c.driveMarkLatched_0x10 == 0) {
        if (driveMark != 0) {
            var_hudState_8c22643c.driveMarkIcon_0x14 = driveMark + 0x1f;
            var_hudState_8c22643c.driveMarkLatched_0x10 = 1;
            var_hudState_8c22643c.blinkTimer_0x18 = 0;
        }
    } else if (driveMark == 0) {
        var_hudState_8c22643c.driveMarkLatched_0x10 = 0;
    }

    wiper = var_busState_8c1bb9d0.markDriveFlags_0x3b0 & 0x30000;
    if (wiper != 0) {
        switch (wiper) {
        case 0x20000:
            showMark_8c01fa78(0x18, 300);
            break;
        case 0x30000:
            showMark_8c01fa78(0x19, 300);
            break;
        case 0x10000:
            showMark_8c01fa78(0x17, 300);
            break;
        }
    }

    gear = var_busState_8c1bb9d0.markDriveFlags_0x3b0 & 0xc0000;
    if (var_hudState_8c22643c.gearLatch_0x34 == 0) {
        if (gear != 0) {
            /* A fresh gear change skips the headlight and lane-change checks
             * for this frame. */
            switch (gear) {
            case 0x40000:
                showMark_8c01fa78(0x1c, 0xb4);
                break;
            case 0x80000:
                showMark_8c01fa78(0x1d, 0xb4);
                break;
            }
            var_hudState_8c22643c.gearLatch_0x34 = 1;
            goto blink;
        }
    } else if (gear == 0) {
        var_hudState_8c22643c.gearLatch_0x34 = 0;
    }

    if ((var_busState_8c1bb9d0.markDriveFlags_0x3b0 & 0x100) != 0) {
        showMark_8c01fa78(0x1b, 0xb4);
    }

    lane = var_busState_8c1bb9d0.markAudioCue_0x3b8 & 0xff0000;
    if (var_hudState_8c22643c.laneLatch_0x38 == 0) {
        if (lane != 0) {
            lane >>= 0x10;
            showMark_8c01fa78(lane + 0x1e, 0x78);
            var_hudState_8c22643c.laneLatch_0x38 = 1;
            var_hudMark_8c2264a8.blinkCounter_0x0c = 0;
        }
    } else if (lane == 0) {
        var_hudState_8c22643c.laneLatch_0x38 = 0;
    }

blink:
    if (var_hudMark_8c2264a8.markSpriteId_0x00 >= 0x1e && var_hudMark_8c2264a8.markSpriteId_0x00 <= 0x50
        && var_hudMark_8c2264a8.displayTimer_0x08 != 0) {
        if ((++var_hudMark_8c2264a8.blinkCounter_0x0c & 4) != 0) {
            var_hudMark_8c2264a8.blinkIconId_0x04 = (Uint8)var_busState_8c1bb9d0.scenePresetIds_0x3bc + 0x51;
        } else {
            var_hudMark_8c2264a8.blinkIconId_0x04 = 0;
        }
    } else {
        var_hudMark_8c2264a8.blinkIconId_0x04 = 0;
    }

    cue = var_busState_8c1bb9d0.markCueByte_0x3b4 & 0xff000000U;
    signalMarkId = 0;
    if (cue != 0) {
        TrafficSignal *sig;
        int frame;
        cue >>= 0x18;
        sig = SignalGet_8c0288b2(cue);
        frame = SignalGetFrame_8c028900(cue);
        signalMarkId = frame + 1;

        if (sig->attachedType2_0xbc != 0) {
            signalMarkId += 7;
            if (frame == 0) {
                TrafficSignal *attached = sig->attachedType2_0xbc;
                if (attached->frame_0x0c == 1) {
                    signalMarkId += 3;
                }
            }
        } else if (sig->attachedType4_0xc4 != 0) {
            signalMarkId += 3;
            if (frame == 0) {
                TrafficSignal *attached = sig->attachedType4_0xc4;
                if (attached->frame_0x0c == 1) {
                    signalMarkId += 3;
                }
            }
        }
    }

    if (var_hudMark_8c2264a8.displayTimer_0x08 != 0) {
        var_hudMark_8c2264a8.displayTimer_0x08 -= 1;
    }
    var_hudState_8c22643c.blinkTimer_0x18 += 1;

    {
        float driverPointsF = (float)var_runState_8c2285c4.driverPoints_0x0c;
        if (driverPointsF != var_hudState_8c22643c.pointsMeter_0x1c.displayedValue_0x00) {
            if (driverPointsF != var_hudState_8c22643c.pointsMeter_0x1c.lastSample_0x04) {
                var_hudState_8c22643c.pointsMeter_0x1c.rampStep_0x08 =
                    (driverPointsF - var_hudState_8c22643c.pointsMeter_0x1c.lastSample_0x04) / 20.0f;
                var_hudState_8c22643c.pointsMeter_0x1c.lastSample_0x04 = driverPointsF;
            }
            var_hudState_8c22643c.pointsMeter_0x1c.displayedValue_0x00 +=
                var_hudState_8c22643c.pointsMeter_0x1c.rampStep_0x08;
            if ((var_hudState_8c22643c.pointsMeter_0x1c.rampStep_0x08 > 0.0f
                    && driverPointsF < var_hudState_8c22643c.pointsMeter_0x1c.displayedValue_0x00)
                || (var_hudState_8c22643c.pointsMeter_0x1c.rampStep_0x08 < 0.0f
                    && var_hudState_8c22643c.pointsMeter_0x1c.displayedValue_0x00 < driverPointsF)) {
                var_hudState_8c22643c.pointsMeter_0x1c.displayedValue_0x00 = driverPointsF;
            }
        }
    }

    RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawHud_8c01fbac, signalMarkId);
}

void HudInstall_8c02018c(void) {
    Task *installedTask;
    void *installedState;

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, updateTask_8c01ff48, &installedTask, &installedState, 0);

    var_hudState_8c22643c.field_0x00 = 0;
    var_hudState_8c22643c.field_0x04 = 0;
    var_hudState_8c22643c.driveMarkLatched_0x10 = 0;
    var_hudState_8c22643c.driveMarkIcon_0x14 = -1;
    var_hudState_8c22643c.blinkTimer_0x18 = 0;

    var_hudState_8c22643c.pointsMeter_0x1c.displayedValue_0x00 =
        var_hudState_8c22643c.pointsMeter_0x1c.lastSample_0x04 =
            (float)var_runState_8c2285c4.driverPoints_0x0c;
    var_hudState_8c22643c.pointsMeter_0x1c.field_0x0c = 1.0f;

    var_hudState_8c22643c.engineRpm_0x2c = 0.0f;
    var_hudState_8c22643c.field_0x30 = 0;
    var_hudState_8c22643c.gearLatch_0x34 = 0;
    var_hudState_8c22643c.laneLatch_0x38 = 0;
#if VERSION >= VERSION_REVA
    var_hudMark_8c2264a8.displayTimer_0x08 = 0;
#endif

    var_tachoNeedleVerts_8c226478[0].col = 0xffff0000;
    var_tachoNeedleVerts_8c226478[1].col = 0xffff0000;
    var_tachoNeedleVerts_8c226478[2].col = 0xffff0000;
}
