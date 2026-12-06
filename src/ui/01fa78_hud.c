/* @unit Hud */
#include <shinobi.h>

#include "01fa78_hud.h"
#include "014a9c_tasks.h"
#include "014f54_sprite.h"
#include "015034_text.h"
#include "02239c_render_queue.h"
#include "028258_signal.h"
#include "02b2f0_grading.h"
#include "1ba1c8_globals.h"
#include "includes.h" /* STATIC */
#include "serial_debug.h"
#include "version.h"
#if defined(NAOMI_ADD_SEGMENT_START_CARDS) || defined(NAOMI_ADD_HUD_OVERLAY)
#include <string.h>
#include "0129cc_game.h"
#include "012324_io.h"
#include "013ae8_route.h"
#include "020214_drive_cue.h"
#include "022464_render.h"
#include "02c884_stop.h"
#endif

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

#ifdef NAOMI_ADD_SEGMENT_START_CARDS
typedef struct {
    int phase_0x00; /* 0 = showing, 1 = fading out */
    int timer_0x04;
} StartCardState;
#endif

#ifdef NAOMI_ADD_HUD_OVERLAY
typedef struct {
    int flags_0x00; /* 1: the announcement was requested; 2: drive-mark arrow armed */
    int flags_0x04; /* 1: the bus has moved */
    int field_0x08;
    int field_0x0c;
    int mode_0x10; /* picks the phase table */
    int onTimeBlink_0x14;
    int field_0x18;
    int lampBlink_0x1c;
    int driveArrowTimer_0x20;
    int markArrowTimer_0x24;
    int arrowBlink_0x28;
    int spriteId_0x2c;
} HudOverlayState;

#endif

/* ====================
 * Non-initialized Globals
 * ====================
 */

void* var_8c226434;
void* var_8c226438;
HudState var_hudState_8c22643c;
STATIC NJS_POLYGON_VTX var_tachoNeedleVerts_8c226478[3];
STATIC HudMarkState var_hudMark_8c2264a8;
#ifdef NAOMI_ADD_HUD_OVERLAY
/* drawOverlaySprite_8c03676c's blink, restarted when its sprite changes. */
STATIC int var_spriteBlinkOn_8c242e24;
STATIC int var_spriteFrames_8c242e28;
/* From the map's cues, bits 8-11 of markAudioCue_0x3b8. */
STATIC int var_phase_8c242e2c;
/* A popup's frames for the overlay's arrow at it; -1 once taken. */
STATIC int var_pendingMarkArrow_8c242e30;
#endif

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
#ifdef NAOMI_FIX_HUD_PANEL_SCREEN_EDGE
    { 0.0f, 425.0f, 0.8064516f, 0x80000000 },
    { 0.0f, 480.0f, 0.8064516f, 0x80000000 },
    { 242.0f, 425.0f, 0.8064516f, 0x80000000 },
    { 640.0f, 480.0f, 0.8064516f, 0x80000000 },
    { 289.0f, 386.0f, 0.8064516f, 0x80000000 },
    { 640.0f, 386.0f, 0.8064516f, 0x80000000 },
#else
    { 0.0f, 425.0f, 0.8064516f, 0x80000000 },
    { 0.0f, 479.0f, 0.8064516f, 0x80000000 },
    { 242.0f, 425.0f, 0.8064516f, 0x80000000 },
    { 639.0f, 479.0f, 0.8064516f, 0x80000000 },
    { 289.0f, 386.0f, 0.8064516f, 0x80000000 },
    { 639.0f, 386.0f, 0.8064516f, 0x80000000 },
#endif
};

/* Tachometer needle triangle, in local space. */
STATIC NJS_POINT3 init_tachoNeedle_8c045414[3] = {
    { 0.0f, -2.0f, 0.8196721f },
    { 0.0f, 2.0f, 0.8196721f },
    { -40.0f, 0.0f, 0.8196721f },
};

#ifdef NAOMI_ADD_HUD_OVERLAY
/* Translucent octagons behind the guide's prompts. */
STATIC NJS_POLYGON_VTX init_overlayBackdrop0_8c063388[8] = {
    { 150.0f, 298.0f, 1.0f, 0x64000000 },
    { 150.0f, 342.0f, 1.0f, 0x64000000 },
    { 160.0f, 288.0f, 1.0f, 0x64000000 },
    { 160.0f, 352.0f, 1.0f, 0x64000000 },
    { 480.0f, 288.0f, 1.0f, 0x64000000 },
    { 480.0f, 352.0f, 1.0f, 0x64000000 },
    { 490.0f, 298.0f, 1.0f, 0x64000000 },
    { 490.0f, 342.0f, 1.0f, 0x64000000 },
};

STATIC NJS_POLYGON_VTX init_overlayBackdrop1_8c063408[8] = {
    { 140.0f, 292.0f, 1.0f, 0x64000000 },
    { 140.0f, 356.0f, 1.0f, 0x64000000 },
    { 160.0f, 272.0f, 1.0f, 0x64000000 },
    { 160.0f, 376.0f, 1.0f, 0x64000000 },
    { 480.0f, 272.0f, 1.0f, 0x64000000 },
    { 480.0f, 376.0f, 1.0f, 0x64000000 },
    { 500.0f, 292.0f, 1.0f, 0x64000000 },
    { 500.0f, 356.0f, 1.0f, 0x64000000 },
};

STATIC void phaseDoors_8c03688a(int arg);
STATIC void phaseAnnounce_8c036950(int arg);
STATIC void phaseLane_8c0369a4(int arg);
STATIC void phaseSprite5_8c036a2e(int arg);
STATIC void phaseSprite9_8c036a4e(int arg);
STATIC void phaseSprite7_8c036a6e(int arg);
STATIC void phaseSprite8_8c036a8e(int arg);
STATIC void phaseSprite10_8c036aae(int arg);

/* By var_phase_8c242e2c. */
STATIC DrawFn init_phases0_8c063488[6] = {
    phaseDoors_8c03688a,
    phaseAnnounce_8c036950,
    phaseLane_8c0369a4,
    phaseSprite5_8c036a2e,
    phaseSprite9_8c036a4e,
    phaseSprite7_8c036a6e,
};

STATIC DrawFn init_phases1_8c0634a0[8] = {
    phaseDoors_8c03688a,
    phaseAnnounce_8c036950,
    phaseSprite8_8c036a8e,
    phaseSprite9_8c036a4e,
    phaseLane_8c0369a4,
    phaseSprite10_8c036aae,
    phaseSprite9_8c036a4e,
    phaseSprite7_8c036a6e,
};

/* By HudOverlayState.mode_0x10. */
STATIC DrawFn *init_phaseTables_8c0634c0[2] = {
    init_phases0_8c063488,
    init_phases1_8c0634a0,
};
#endif

#ifdef NAOMI_ADD_HUD_OVERLAY
/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void setPhaseFromCue_8c036ace(int cue);
STATIC void setMarkArrowFrames_8c036aee(int frames);
#endif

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
    unsigned int driveMark = var_busState_8c1bb9d0.markDriveFlags_0x3b0 & ATTR_MARK_DRIVE_ICON_MASK;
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

    wiper = var_busState_8c1bb9d0.markDriveFlags_0x3b0 & ATTR_MARK_WIPER_MASK;
    if (wiper != 0) {
        switch (wiper) {
        case ATTR_MARK_WIPER(2):
            showMark_8c01fa78(0x18, 300);
#ifdef NAOMI_ADD_HUD_OVERLAY
            setMarkArrowFrames_8c036aee(300);
#endif
            break;
        case ATTR_MARK_WIPER(3):
            showMark_8c01fa78(0x19, 300);
#ifdef NAOMI_ADD_HUD_OVERLAY
            setMarkArrowFrames_8c036aee(300);
#endif
            break;
        case ATTR_MARK_WIPER(1):
            showMark_8c01fa78(0x17, 300);
#ifdef NAOMI_ADD_HUD_OVERLAY
            setMarkArrowFrames_8c036aee(300);
#endif
            break;
        }
    }

    gear = var_busState_8c1bb9d0.markDriveFlags_0x3b0 & ATTR_MARK_GEAR_MASK;
    if (var_hudState_8c22643c.gearLatch_0x34 == 0) {
        if (gear != 0) {
            /* A fresh gear change skips the headlight and lane-change checks
             * for this frame. */
            switch (gear) {
            case ATTR_MARK_GEAR(1):
                showMark_8c01fa78(0x1c, 0xb4);
#ifdef NAOMI_ADD_HUD_OVERLAY
                setMarkArrowFrames_8c036aee(0xb4);
#endif
                break;
            case ATTR_MARK_GEAR(2):
                showMark_8c01fa78(0x1d, 0xb4);
#ifdef NAOMI_ADD_HUD_OVERLAY
                setMarkArrowFrames_8c036aee(0xb4);
#endif
                break;
            }
            var_hudState_8c22643c.gearLatch_0x34 = 1;
            goto blink;
        }
    } else if (gear == 0) {
        var_hudState_8c22643c.gearLatch_0x34 = 0;
    }

    if ((var_busState_8c1bb9d0.markDriveFlags_0x3b0 & ATTR_MARK_HEADLIGHTS) != 0) {
        showMark_8c01fa78(0x1b, 0xb4);
    }

    lane = var_busState_8c1bb9d0.markAudioCue_0x3b8 & ATTR_MARK_LANE_ICON_MASK;
    if (var_hudState_8c22643c.laneLatch_0x38 == 0) {
        if (lane != 0) {
            lane >>= ATTR_MARK_LANE_ICON_SHIFT;
            showMark_8c01fa78(lane + 0x1e, 0x78);
#ifdef NAOMI_ADD_HUD_OVERLAY
            setMarkArrowFrames_8c036aee(0x78);
#endif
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

    signalMarkId = 0;
    if ((cue = var_busState_8c1bb9d0.markCueByte_0x3b4 & ATTR_MARK_SIGNAL_MASK) != 0) {
        TrafficSignal *sig;
        int frame;
        cue >>= ATTR_MARK_SIGNAL_SHIFT;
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

#ifdef NAOMI_ADD_RELINE_BUS
    /* The cue's low byte: the reline point being passed. */
    if ((Uint8)var_busState_8c1bb9d0.markAudioCue_0x3b8 != 0) {
        var_hudState_8c22643c.relinePoint_0x3c = (Uint8)var_busState_8c1bb9d0.markAudioCue_0x3b8;
    }
#endif
#ifdef NAOMI_ADD_HUD_OVERLAY
    setPhaseFromCue_8c036ace(var_busState_8c1bb9d0.markAudioCue_0x3b8);
#endif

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
#ifdef REV_A_FIX_HUD_MARK_TIMER_INIT
    var_hudMark_8c2264a8.displayTimer_0x08 = 0;
#endif

    var_tachoNeedleVerts_8c226478[0].col = 0xffff0000;
    var_tachoNeedleVerts_8c226478[1].col = 0xffff0000;
    var_tachoNeedleVerts_8c226478[2].col = 0xffff0000;
}

#ifdef NAOMI_ADD_SEGMENT_START_CARDS
STATIC void FUN_8c036578(Task *task, void *state)
{
    StartCardState *card = state;

    SpriteDraw_8c014f54(0.0f, 0.0f, -2.0f, &var_8c1d8d8c, 14);
    switch (card->phase_0x00) {
    case 0:
        if (--card->timer_0x04 <= 0) {
            RenderStartFadeOut_8c022b60(3);
            card->phase_0x00 = 1;
        }
        break;
    case 1:
        if (!var_isFading_8c226568) {
            TaskUninstall_8c014b66(task);
            GameEnterDrive_8c01306e();
            IoPollDrive_8c012970();
        }
        break;
    }
}

void FUN_8c0365e4(void)
{
    Task *task;
    StartCardState *card;

    if (var_currentSegment_8c228708 >= 1
        || var_currentCourseConfig_8c18ad18->timeOfDay_0x04 == TIME_OF_DAY_EVENING) {
        GameEnterDrive_8c01306e();
        IoPollDrive_8c012970();
        return;
    }

    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, FUN_8c036578, &task, (void **)&card, sizeof(StartCardState));
    card->phase_0x00 = 0;
    card->timer_0x04 = 180;
}

STATIC void FUN_8c036648(Task *task, void *state)
{
    StartCardState *card = state;

    SpriteDraw_8c014f54(0.0f, 0.0f, -2.0f, &var_8c1d8d8c, 13);
    switch (card->phase_0x00) {
    case 0:
        if (--card->timer_0x04 <= 0) {
            RenderStartFadeOut_8c022b60(3);
            card->phase_0x00 = 1;
        }
        break;
    case 1:
        if (!var_isFading_8c226568) {
            TaskUninstall_8c014b66(task);
            GameEnterDrive_8c01306e();
            IoPollDrive_8c012970();
        }
        break;
    }
}

void FUN_8c0366f4(void)
{
    Task *task;
    StartCardState *card;

    if (var_currentSegment_8c228708 != 1
        || var_currentCourseConfig_8c18ad18->timeOfDay_0x04 == TIME_OF_DAY_EVENING) {
        GameEnterDrive_8c01306e();
        IoPollDrive_8c012970();
        return;
    }

    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    var_runState_8c2285c4.runClock_0x18 =
        ((int *)var_currentCourseConfig_8c18ad18->ukn_0x0c)[var_currentSegment_8c228708] - 450;
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, FUN_8c036648, &task, (void **)&card, sizeof(StartCardState));
    card->phase_0x00 = 0;
    card->timer_0x04 = 180;
}
#endif

#ifdef NAOMI_ADD_HUD_OVERLAY
/* Blinks for its first 60 frames on screen. */
STATIC void drawOverlaySprite_8c03676c(HudOverlayState **overlay, int spriteId, float x, float y)
{
    if ((*overlay)->spriteId_0x2c != spriteId) {
        var_spriteBlinkOn_8c242e24 = 1;
        var_spriteFrames_8c242e28 = 0;
        (*overlay)->spriteId_0x2c = spriteId;
    }

    if (var_spriteFrames_8c242e28 > 60) {
        SpriteDraw_8c014f54(x, y, -1.0f, &var_8c1d8d8c, spriteId);
    } else {
        if (var_spriteBlinkOn_8c242e24) {
            SpriteDraw_8c014f54(x, y, -1.0f, &var_8c1d8d8c, spriteId);
        }
        if (++var_spriteFrames_8c242e28 % 6 == 0) {
            var_spriteBlinkOn_8c242e24 ^= 1;
        }
    }
}

STATIC void drawOverlayBackdrop_8c03681e(int i)
{
    NJS_POLYGON_VTX *backdrops[2] = { init_overlayBackdrop0_8c063388, init_overlayBackdrop1_8c063408 };

    njDrawPolygon(backdrops[i], 8, 1);
}

/* On for 18 frames, off for 9. */
STATIC void blinkLamp_8c03684c(int *frames, int lamp)
{
    if (++*frames < 18.0f) {
        IoSetLamps_8c024560(lamp, 0);
    } else if (*frames < 27.0f) {
        IoSetLamps_8c024560(~lamp, 1);
    } else {
        *frames = 0;
    }
}

/* At a stop with the doors open, the close-door prompt and lamp; stopped
 * with them shut, until the bus first moves, the next prompt. */
STATIC void phaseDoors_8c03688a(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    if (var_busState_8c1bb9d0.doorState_0x3c0 == 2 && var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
        drawOverlayBackdrop_8c03681e(0);
        drawOverlaySprite_8c03676c(&overlay, 0, 0.0f, 0.0f);
        blinkLamp_8c03684c(&overlay->lampBlink_0x1c, 4);
    } else if (var_busState_8c1bb9d0.doorState_0x3c0 == 0 && var_busState_8c1bb9d0.base.speed_0x27c == 0.0f
               && !(overlay->flags_0x04 & 1)) {
        IoSetLamps_8c024560(0, 1);
        drawOverlayBackdrop_8c03681e(1);
        drawOverlaySprite_8c03676c(&overlay, 1, 0.0f, 0.0f);
    }

    if (var_busState_8c1bb9d0.base.speed_0x27c > 0.0f) {
        overlay->flags_0x04 |= 1;
    }
    if (IoGetSwitches_8c024c7e(1, 4)) {
        IoSetLamps_8c024560(0, 1);
    }
}

/* Until the stop is announced, its prompt and lamp. */
STATIC void phaseAnnounce_8c036950(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    if (var_driveCueState_8c2264b8.announceRequested_0x0c != 1) {
        drawOverlayBackdrop_8c03681e(1);
        drawOverlaySprite_8c03676c(&overlay, 2, 0.0f, 0.0f);
        blinkLamp_8c03684c(&overlay->lampBlink_0x1c, 8);
    } else if (var_driveCueState_8c2264b8.announceRequested_0x0c == 1 && !(overlay->flags_0x00 & 1)) {
        IoSetLamps_8c024560(0, 1);
        overlay->flags_0x00 |= 1;
    }
}

/* While junction A's lane is below junction C's lane count: prompt 4 with
 * signalSide_0x25c 2, else 3. */
STATIC void phaseLane_8c0369a4(int arg)
{
    int target = (Sint8)((var_busState_8c1bb9d0.junctionCRoadFlags2_0x390 & ATTR_BUS_LANE_COUNT_MASK) >> ATTR_BUS_LANE_COUNT_SHIFT);
    unsigned int lane = (int)(var_busState_8c1bb9d0.junctionARoadFlags2_0x358 & ATTR_BUS_LANE_MASK) >> ATTR_BUS_LANE_SHIFT;
    HudOverlayState *overlay = (HudOverlayState *)arg;

    if (lane < target && var_busState_8c1bb9d0.base.signalSide_0x25c == 2) {
        drawOverlayBackdrop_8c03681e(1);
        drawOverlaySprite_8c03676c(&overlay, 4, 0.0f, 0.0f);
    } else if (lane < target && var_busState_8c1bb9d0.base.signalSide_0x25c != 2) {
        drawOverlayBackdrop_8c03681e(1);
        drawOverlaySprite_8c03676c(&overlay, 3, 0.0f, 0.0f);
    }
}

STATIC void phaseSprite5_8c036a2e(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    drawOverlayBackdrop_8c03681e(1);
    drawOverlaySprite_8c03676c(&overlay, 5, 0.0f, 0.0f);
}

STATIC void phaseSprite9_8c036a4e(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    drawOverlayBackdrop_8c03681e(1);
    drawOverlaySprite_8c03676c(&overlay, 9, 0.0f, 0.0f);
}

STATIC void phaseSprite7_8c036a6e(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    drawOverlayBackdrop_8c03681e(1);
    drawOverlaySprite_8c03676c(&overlay, 7, 0.0f, 0.0f);
}

STATIC void phaseSprite8_8c036a8e(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    drawOverlayBackdrop_8c03681e(1);
    drawOverlaySprite_8c03676c(&overlay, 8, 0.0f, 0.0f);
}

STATIC void phaseSprite10_8c036aae(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    drawOverlayBackdrop_8c03681e(1);
    drawOverlaySprite_8c03676c(&overlay, 10, 0.0f, 0.0f);
}

STATIC void setPhaseFromCue_8c036ace(int cue)
{
    unsigned int phase = cue & 0xf00;

    if (phase != 0) {
        IoSetLamps_8c024560(0, 1);
        var_phase_8c242e2c = phase >> 8;
    }
}

STATIC void setMarkArrowFrames_8c036aee(int frames)
{
    var_pendingMarkArrow_8c242e30 = frames;
}

/* Late: game's drain off the points every 30 frames. */
STATIC void drainLatePoints_8c036b08(RunState *runState)
{
    Sint16 drain = IoGetLateDrain_8c0249ac();

    if (runState->runClock_0x18 >= runState->scheduleTime_0x14) {
        GradeDrawLateBlink_8c042c94();
        if (runState->runClock_0x18 % 30 == 0) {
            runState->driverPoints_0x0c -= drain;
            IoSubtractTally_8c0246ea(-drain);
        }
        if (runState->driverPoints_0x0c < 0) {
            runState->driverPoints_0x0c = 0;
        }
    }
}

/* Blinking arrows at the signal mark, a popup and, for 150 frames after it
 * changes, the drive instruction. The `draw` local is a guess at the shape
 * (it orders the prologue's loads). */
STATIC void drawArrows_8c036b54(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;
    void (*draw)(float, float, float, ResourceGroup *, Sint32) = SpriteDraw_8c014f54;
    float z = -2.0f;
    float half = 6.0f;

    if ((var_busState_8c1bb9d0.markCueByte_0x3b4 & ATTR_MARK_SIGNAL_MASK) != 0 && !(overlay->arrowBlink_0x28 > half)) {
        draw(156.0f, 32.0f, z, &var_8c1d8d8c, 15);
    }
    if (--overlay->markArrowTimer_0x24 >= 0 && !(overlay->arrowBlink_0x28 > half)) {
        draw(66.0f, 72.0f, z, &var_8c1d8d8c, 16);
    }
    if (++overlay->arrowBlink_0x28 > 12.0f) {
        overlay->arrowBlink_0x28 = 0;
    }

    if ((var_busState_8c1bb9d0.markDriveFlags_0x3b0 & ATTR_MARK_DRIVE_ICON_MASK) != 0 && !(overlay->flags_0x00 & 2)) {
        overlay->driveArrowTimer_0x20 = 150;
        overlay->flags_0x00 |= 2;
    } else if (--overlay->driveArrowTimer_0x20 >= 0 && !(overlay->arrowBlink_0x28 > half)) {
        draw(534.0f, 294.0f, z, &var_8c1d8d8c, 16);
    }
}

STATIC void drawOnTime_8c036c54(int arg)
{
    HudOverlayState *overlay = (HudOverlayState *)arg;

    SpriteDraw_8c014f54(0.0f, 0.0f, -1.11f, &var_8c1d8d8c, 11);
    if (++overlay->onTimeBlink_0x14 < 21.0f) {
        SpriteDraw_8c014f54(10.0f, 0.0f, -1.1f, &var_8c1d8d8c, 12);
    } else if (overlay->onTimeBlink_0x14 > 30.0f) {
        overlay->onTimeBlink_0x14 = 0;
    }
}

STATIC void overlayTask_8c036cb2(Task *task, void *state)
{
    HudOverlayState *overlay = state;

    if (var_pendingMarkArrow_8c242e30 != -1) {
        overlay->markArrowTimer_0x24 = var_pendingMarkArrow_8c242e30;
        var_pendingMarkArrow_8c242e30 = -1;
    }

    if (var_busState_8c1bb9d0.base.driveState_0x2b4 == 1) {
        if (var_runState_8c2285c4.runClock_0x18 <= var_runState_8c2285c4.scheduleTime_0x14) {
            RenderQueueDrawAlt_8c038ff0(RENDER_LAYER_MAIN, drawOnTime_8c036c54, (int)overlay);
        }
        RenderQueueDrawAlt_8c038ff0(RENDER_LAYER_MAIN, drawArrows_8c036b54, (int)overlay);
        RenderQueueDrawAlt_8c038ff0(RENDER_LAYER_MAIN,
                                    init_phaseTables_8c0634c0[overlay->mode_0x10][var_phase_8c242e2c],
                                    (int)overlay);
    }

    drainLatePoints_8c036b08(&var_runState_8c2285c4);
}

void HudInstallOverlay_8c036d0e(int mode)
{
    Task *task;
    HudOverlayState *overlay;

    if (var_currentSegment_8c228708 >= 1) {
        return;
    }

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, overlayTask_8c036cb2, &task, (void **)&overlay, sizeof(HudOverlayState));
    memset(overlay, 0, sizeof(HudOverlayState));
    overlay->field_0x08 = 0;
    overlay->mode_0x10 = mode;
    overlay->onTimeBlink_0x14 = 0;
    overlay->spriteId_0x2c = -1;
    var_pendingMarkArrow_8c242e30 = -1;
    var_phase_8c242e2c = 0;
}
#endif
