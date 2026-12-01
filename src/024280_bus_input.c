/* @unit BusInput */
#include <shinobi.h>
#include <math.h>                 /* asinf */
#include "includes.h" /* TWO_PI, STATIC */

#include "serial_debug.h"
#include "024b4c_bus_camera.h"
#include "1ba1c8_globals.h"
#include "014a9c_tasks.h"         /* Task */
#include "026710_traffic.h"       /* TrafficEntry */
#include "0100bc_sound.h"         /* var_midiHandles_8c0fcd28 */
#include "024280_bus_input.h"
#include "02b2f0_grading.h"
#include "version.h"
#if NAOMI_CHANGE_ARCADE_BUS_CONTROLS || NAOMI_CHANGE_CABINET_VIB_PLAYER
#include "0129cc_game.h"
#endif
#if NAOMI_CHANGE_REVERSE_BEEP
#include "020214_drive_cue.h"
#include "023be8_cabinet.h"
#endif

/* ====================
 * Compiler Definitions
 * ====================
 */

#define PHYSICS_FPS 30

#define MAX_RPM 6000.0f

#define SPEED_PER_KMH (3.6f * PHYSICS_FPS)

#define KMH_TO_SPEED(kmh) \
    ((kmh) / SPEED_PER_KMH)

#define TOP_SPEED_TO_RATIO(topSpeed) \
    (KMH_TO_SPEED(topSpeed) / MAX_RPM)

/* Ramp time in seconds -> BAM units/frame. */
#define ACCEL_RATE_FROM_SECONDS(seconds) \
    (0x4000 / (PHYSICS_FPS * (seconds)))

/* =====================
 * Type Declarations
 * =====================
 */

typedef struct {
    int accelRate_0x00;    /* BAM units/frame */
    float speedRatio_0x04; /* speed per RPM */
    float upshiftSpeed_0x08;
} Gear;

/* =====================
 * Non-initialized Globals
 * =====================
 */

int var_brakePressPeak_8c227d8c;

/* =====================
 * Initialized Globals
 * =====================
 */

STATIC Gear init_gears_8c045638[5] = {
    {   /* [0] 1st gear */
        /* accelRate_0x00    */  ACCEL_RATE_FROM_SECONDS(1),
        /* speedRatio_0x04   */  TOP_SPEED_TO_RATIO(14.0f),
        /* upshiftSpeed_0x08 */  KMH_TO_SPEED(10.0f)
    },
    {   /* [1] 2nd gear */
        /* accelRate_0x00    */  ACCEL_RATE_FROM_SECONDS(4),
        /* speedRatio_0x04   */  TOP_SPEED_TO_RATIO(28.0f),
        /* upshiftSpeed_0x08 */  KMH_TO_SPEED(20.0f)
    },
    {   /* [2] 3rd gear */
        /* accelRate_0x00    */  ACCEL_RATE_FROM_SECONDS(8),
        /* speedRatio_0x04   */  TOP_SPEED_TO_RATIO(42.0f),
        /* upshiftSpeed_0x08 */  KMH_TO_SPEED(35.0f)
    },
    {   /* [3] 4th gear */
        /* accelRate_0x00    */  ACCEL_RATE_FROM_SECONDS(12),
        /* speedRatio_0x04   */  TOP_SPEED_TO_RATIO(56.0f),
        /* upshiftSpeed_0x08 */  KMH_TO_SPEED(50.0f)
    },
    {   /* [4] 5th gear */
        /* accelRate_0x00    */  ACCEL_RATE_FROM_SECONDS(16),
        /* speedRatio_0x04   */  TOP_SPEED_TO_RATIO(70.0f),
        /* upshiftSpeed_0x08 */  KMH_TO_SPEED(70.0f)
    },
};

/* =====================
 * Functions
 * =====================
 */

void BusInputCapMirrorTraffic_8c024280(void)
{
    Task *task;
    float speedCap;

    speedCap = var_busState_8c1bb9d0.base.speed_0x27c - KMH_TO_SPEED(20.0f);
    if (speedCap < 0.0f) {
        speedCap = 0.0f;
    }

    for (task = var_tasks_8c1bac28; task->action != NULL; task++) {
        if (task->action != (TaskAction)-1) {
            TrafficEntry *entry = (TrafficEntry *)task->state;
            if (entry->base.mirror_0x268 != 0) {
                int diff;
                if ((diff = var_busState_8c1bb9d0.base.heading_0x250 - entry->base.heading_0x250) < 0) {
                    diff = -diff;
                }
                if (diff < 0x4000) {
                    entry->followSpeedCap_0x418 = speedCap;
                }
            }
        }
    }
}

/* Manual drive mode only. Gear 5 is reverse. The racing controller reaches
 * this through inputManualTask_8c012504's Y-button remap. */
STATIC void updateGearSelector_8c0242ce(void)
{
#if NAOMI_CHANGE_ARCADE_BUS_CONTROLS
    /* The cabinet's reverse lever: switch 0x2000 out of reverse, 0x1000 in. */
    if (var_driveMode_8c1bb8c8 == 0 && !var_isAttractDemo_8c1bb8d4) {
        if (CabinetGetSwitches_8c024c7e(0, 0x2000) && var_busState_8c1bb9d0.gear_0x2f4 == 5) {
            var_busState_8c1bb9d0.gear_0x2f4 = 0;
#if NAOMI_CHANGE_REVERSE_BEEP
            DriveCueStopReverseBeep_8c0370c8();
#endif
        } else if (CabinetGetSwitches_8c024c7e(0, 0x1000) && var_busState_8c1bb9d0.gear_0x2f4 == 0) {
            var_busState_8c1bb9d0.gear_0x2f4 = 5;
#if NAOMI_CHANGE_REVERSE_BEEP
            DriveCueStartReverseBeep_8c0370e4();
#endif
        }
    }
#else
    if (var_driveMode_8c1bb8c8 == 0) {
        if ((var_peripherals_8c1ba35c.press & PDD_DGT_KU) != 0) {
            var_busState_8c1bb9d0.gear_0x2f4 = 0;
        } else if ((var_peripherals_8c1ba35c.press & PDD_DGT_KD) != 0) {
            var_busState_8c1bb9d0.gear_0x2f4 = 5;
        }
    }
#endif
}

STATIC void applyThrottle_8c024320(void)
{
    int step;

    step = (int)((float)(var_peripherals_8c1ba35c.r - var_progress_8c1ba1cc.accelSensitivity_0xd0) /
        (255.0f - var_progress_8c1ba1cc.accelSensitivity_0xd0) * 16384.0f);

    if (var_peripherals_8c1ba35c.r > var_progress_8c1ba1cc.accelSensitivity_0xd0 &&
        step >= var_busState_8c1bb9d0.rpmRampAngle_0x2e4) {
        var_busState_8c1bb9d0.rpmRampAngle_0x2e4 += init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].accelRate_0x00;
        if (var_busState_8c1bb9d0.rpmRampAngle_0x2e4 > step) {
            var_busState_8c1bb9d0.rpmRampAngle_0x2e4 = step;
        }

        var_busState_8c1bb9d0.targetRpm_0x2e8 =
            njSin(var_busState_8c1bb9d0.rpmRampAngle_0x2e4) * MAX_RPM;
        var_busState_8c1bb9d0.base.speed_0x27c =
            var_busState_8c1bb9d0.targetRpm_0x2e8 * init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].speedRatio_0x04;

        if (var_busState_8c1bb9d0.gear_0x2f4 < 4) {
            if (var_busState_8c1bb9d0.base.speed_0x27c > init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].upshiftSpeed_0x08) {
                /* Outside views play a different shift sound. */
                if (var_cameraMode_8c227d9c < BUS_CAMERA_THIRD_PERSON_NEAR) {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x26, 0);
                } else {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x25, 0);
                }

                if (var_busState_8c1bb9d0.gear_0x2f4 == 0) {
                    /* Arms the rapid-acceleration grading check. */
                    var_runState_8c2285c4.firstUpshift_0x88 = 1;
                }
                var_busState_8c1bb9d0.gear_0x2f4++;
            } else {
                return;
            }
        } else {
            if (var_busState_8c1bb9d0.base.speed_0x27c > KMH_TO_SPEED(70.0f)) {
                var_busState_8c1bb9d0.base.speed_0x27c = KMH_TO_SPEED(70.0f);
            }
            return;
        }
    } else {
        var_busState_8c1bb9d0.base.speed_0x27c -= 0.00025f;
        if (var_busState_8c1bb9d0.base.speed_0x27c < 0.0f) {
            var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
        }

        if (var_busState_8c1bb9d0.gear_0x2f4 != 0) {
            if (var_busState_8c1bb9d0.base.speed_0x27c < init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4 - 1].upshiftSpeed_0x08) {
                if (var_cameraMode_8c227d9c < BUS_CAMERA_THIRD_PERSON_NEAR) {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x26, 0);
                } else {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x25, 0);
                }
                var_busState_8c1bb9d0.gear_0x2f4--;
            }
        }
    }

    var_busState_8c1bb9d0.targetRpm_0x2e8 =
        var_busState_8c1bb9d0.base.speed_0x27c / init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].speedRatio_0x04;
    var_busState_8c1bb9d0.rpmRampAngle_0x2e4 =
        (int)((asinf(var_busState_8c1bb9d0.targetRpm_0x2e8 / MAX_RPM) * 65536.0f) / TWO_PI);
}

STATIC void applyBraking_8c024530(void)
{
    float ratio;
    float brakeAmount;

    ratio = (float)(var_peripherals_8c1ba35c.l - var_progress_8c1ba1cc.brakeSensitivity_0xd1) /
        (255.0f - var_progress_8c1ba1cc.brakeSensitivity_0xd1);
    brakeAmount = 0.002f + ratio * ratio * (var_busState_8c1bb9d0.base.speed_0x27c / 48.0f);

    var_busState_8c1bb9d0.base.speed_0x27c -= brakeAmount;
    if (var_busState_8c1bb9d0.base.speed_0x27c < 0.0f) {
        var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
    }

    if (var_busState_8c1bb9d0.gear_0x2f4 != 0) {
        if (var_busState_8c1bb9d0.base.speed_0x27c < init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4 - 1].upshiftSpeed_0x08) {
            var_busState_8c1bb9d0.gear_0x2f4--;
        }
    }

    var_busState_8c1bb9d0.targetRpm_0x2e8 =
        var_busState_8c1bb9d0.base.speed_0x27c / init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].speedRatio_0x04;
    var_busState_8c1bb9d0.rpmRampAngle_0x2e4 =
        (int)((asinf(var_busState_8c1bb9d0.targetRpm_0x2e8 / MAX_RPM) * 65536.0f) / TWO_PI);

    /* Graded as INSTR_HARD_BRAKE past 0.01. */
    var_runState_8c2285c4.brakeAverage_0x90 += brakeAmount;
    var_runState_8c2285c4.brakeAverage_0x90 /= 2.0f;
}

/* The brake sound plays on release, picked by how hard the press peaked. */
STATIC void applyBrakingSfx_8c024606(void)
{
    if (var_peripherals_8c1ba35c.l <= var_progress_8c1ba1cc.brakeSensitivity_0xd1) {
        if (var_brakePressPeak_8c227d8c != 0) {
            if (var_brakePressPeak_8c227d8c < 0x80) {
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x28, 0);
            } else {
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x27, 0);
            }
            var_brakePressPeak_8c227d8c = 0;
        }
    } else {
        int press;

        /* The press past the deadzone, rescaled to 0..255. */
        press = 255 - var_progress_8c1ba1cc.brakeSensitivity_0xd1;
        press = ((var_peripherals_8c1ba35c.l - var_progress_8c1ba1cc.brakeSensitivity_0xd1) * 255) / press;

        if (var_brakePressPeak_8c227d8c < press) {
            var_brakePressPeak_8c227d8c = press;
        }
    }
}

void BusInputUpdate_8c0246b2(void)
{
    applyBrakingSfx_8c024606();

    switch (var_busState_8c1bb9d0.engineState_0x2e0) {
    case 0: /* engine off */
        if (var_peripherals_8c1ba35c.l <= var_progress_8c1ba1cc.brakeSensitivity_0xd1) {
            if (var_peripherals_8c1ba35c.r > var_progress_8c1ba1cc.accelSensitivity_0xd0 / 2) {
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
                var_busState_8c1bb9d0.engineState_0x2e0 = 1;
#if NAOMI_CHANGE_CABINET_VIB_PLAYER
                CabinetVibStart_8c0242f4(1);
#else
                VibStart_8c010f7a(0);
#endif
            }
        } else {
            var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
        }
        updateGearSelector_8c0242ce();
        break;

    case 1: /* starting: a 30-frame crank */
        if (var_peripherals_8c1ba35c.l > var_progress_8c1ba1cc.brakeSensitivity_0xd1) {
            var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
        }

        if (var_busState_8c1bb9d0.idleFrameCounter_0x2ec++ > 30) {
            /* Stalls unless the throttle is still held without the brake. */
            if (var_peripherals_8c1ba35c.r > var_progress_8c1ba1cc.accelSensitivity_0xd0 &&
                var_peripherals_8c1ba35c.l <= var_progress_8c1ba1cc.brakeSensitivity_0xd1) {
                var_busState_8c1bb9d0.engineState_0x2e0 = 2;
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
                var_busState_8c1bb9d0.field_0x2f0 = 0;
            } else {
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
                var_busState_8c1bb9d0.engineState_0x2e0 = 0;
                if (var_vibport_8c1ba354 != (Uint32)-1) {
                    pdVibMxStop(var_vibport_8c1ba354);
                }
            }
        }
        updateGearSelector_8c0242ce();
        break;

    case 2: /* running */
        if (var_busState_8c1bb9d0.gear_0x2f4 != 5) {
            if (var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
                var_runState_8c2285c4.field_0x80 = 0;
            } else {
                var_runState_8c2285c4.field_0x80++;
            }

            if (var_peripherals_8c1ba35c.l <= var_progress_8c1ba1cc.brakeSensitivity_0xd1) {
                applyThrottle_8c024320();
                /* Resets rather than halving. */
                var_runState_8c2285c4.brakeAverage_0x90 = 0.0f;
            } else {
                applyBraking_8c024530();
                var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
            }
        } else {
            /* Reverse: speed runs negative; the brake pushes it back up
             * toward 0. */
            if (var_peripherals_8c1ba35c.l <= var_progress_8c1ba1cc.brakeSensitivity_0xd1) {
                if (var_peripherals_8c1ba35c.r > var_progress_8c1ba1cc.accelSensitivity_0xd0) {
                    float target = -((float)(var_peripherals_8c1ba35c.r - var_progress_8c1ba1cc.accelSensitivity_0xd0) /
                        (255.0f - var_progress_8c1ba1cc.accelSensitivity_0xd0) * KMH_TO_SPEED(20.0f));

                    if (var_busState_8c1bb9d0.base.speed_0x27c > target) {
                        var_busState_8c1bb9d0.base.speed_0x27c += -0.0015432097716256976f;
                        if (var_busState_8c1bb9d0.base.speed_0x27c < target) {
                            var_busState_8c1bb9d0.base.speed_0x27c = target;
                        }
                    } else {
                        var_busState_8c1bb9d0.base.speed_0x27c -= -0.0015432097716256976f;
                        if (var_busState_8c1bb9d0.base.speed_0x27c > target) {
                            var_busState_8c1bb9d0.base.speed_0x27c = target;
                        }
                    }
                } else {
                    var_busState_8c1bb9d0.base.speed_0x27c += 0.001f;
                    if (var_busState_8c1bb9d0.base.speed_0x27c > 0.0f) {
                        var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
                    }
                }
            } else {
                float step = (float)(var_peripherals_8c1ba35c.l - var_progress_8c1ba1cc.brakeSensitivity_0xd1) /
                    (255.0f - var_progress_8c1ba1cc.brakeSensitivity_0xd1) * 0.01f;
                var_busState_8c1bb9d0.base.speed_0x27c += step;
                if (var_busState_8c1bb9d0.base.speed_0x27c > 0.0f) {
                    var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
                }
                var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
            }

            var_busState_8c1bb9d0.targetRpm_0x2e8 =
                -(var_busState_8c1bb9d0.base.speed_0x27c * 16384.0f);
        }

        if (var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
            updateGearSelector_8c0242ce();
            if (var_busState_8c1bb9d0.idleFrameCounter_0x2ec < 30) {
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec++;
            } else {
                var_busState_8c1bb9d0.engineState_0x2e0 = 1;
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
#if NAOMI_CHANGE_CABINET_VIB_PLAYER
                CabinetVibStart_8c0242f4(1);
#else
                VibStart_8c010f7a(0);
#endif
            }
        } else {
            var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
        }
        break;

    }

    /* X/B signal left/right (signalSide_0x25c 1/2) and show that side's
     * mirror, unless already in the outermost lane on that side. In auto
     * drive mode, pressing the latched side again starts a lane change. */
    if (var_driveMode_8c1bb8c8 != 0) {
        var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
        if (var_busState_8c1bb9d0.laneTargetSearchDone_0x334 == 0) {
            if ((var_peripherals_8c1ba35c.press & PDD_DGT_TX) != 0) {
                switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
                case 0:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 1;
#if REV_A_FIX_MIRROR_ODD_LANE
                    if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != 0x10000000) {
#else
                    if (var_runState_8c2285c4.lane_0x6c != 0x10000000) {
#endif
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_LEFT;
                    }
                    break;
                case 1:
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 0;
                    break;
                case 2:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                    break;
                }
            } else if ((var_peripherals_8c1ba35c.press & PDD_DGT_TB) != 0) {
                switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
                case 0:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 2;
#if REV_A_FIX_MIRROR_ODD_LANE
                    if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != (var_runState_8c2285c4.laneFlags_0x70 << 4)) {
#else
                    if ((var_runState_8c2285c4.lane_0x6c & ~1) != (var_runState_8c2285c4.laneFlags_0x70 << 4)) {
#endif
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_RIGHT;
                    }
                    break;
                case 1:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                    break;
                case 2:
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 1;
                    break;
                }
            }
        }
    } else {
        int dev;
        int targetAngle;

        if ((var_peripherals_8c1ba35c.press & PDD_DGT_TX) != 0) {
            switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
            case 0:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 1;
#if REV_A_FIX_MIRROR_ODD_LANE
                if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != 0x10000000) {
#else
                if (var_runState_8c2285c4.lane_0x6c != 0x10000000) {
#endif
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_LEFT;
                }
                break;
            case 1:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                break;
            case 2:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                break;
            }
        } else if ((var_peripherals_8c1ba35c.press & PDD_DGT_TB) != 0) {
            switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
            case 0:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 2;
#if REV_A_FIX_MIRROR_ODD_LANE
                if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != (var_runState_8c2285c4.laneFlags_0x70 << 4)) {
#else
                if ((var_runState_8c2285c4.lane_0x6c & ~1) != (var_runState_8c2285c4.laneFlags_0x70 << 4)) {
#endif
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_RIGHT;
                }
                break;
            case 1:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                break;
            case 2:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                break;
            }
        }

        /* Eases the steering angle toward the stick (BAM). Steering out steps by
         * ~80.89 one way but 80 the other -- an original-code asymmetry. Steering
         * back steps by 182, or 364 when crossing or returning to center. */
        dev = -var_peripherals_8c1ba35c.x1;
        if (dev > 0) {
            /* steering left */
            if ((dev -= 8) > 0) {
                if (dev >= 127) {
                    targetAngle = 0x2aaa;
                } else {
                    targetAngle = (int)((float)(dev * 60 / 127) * 65536.0f / 360.0f);
                }
            } else {
                targetAngle = 0;
            }
        } else {
            /* steering right (or centered) */
            if ((dev += 8) >= 0) {
                targetAngle = 0;
            } else if (dev <= -127) {
                targetAngle = -0x2aaa;
            } else {
                targetAngle = (int)((float)(dev * 60 / 127) * 65536.0f / 360.0f);
            }
        }

        if (var_busState_8c1bb9d0.base.steering_0x258 > 0) {
            if (var_busState_8c1bb9d0.base.steering_0x258 < targetAngle) {
                var_busState_8c1bb9d0.base.steering_0x258 += 80.888885f;
                if (var_busState_8c1bb9d0.base.steering_0x258 > targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            } else {
                if (var_busState_8c1bb9d0.base.steering_0x258 * targetAngle > 0) {
                    var_busState_8c1bb9d0.base.steering_0x258 -= 182;
                } else {
                    var_busState_8c1bb9d0.base.steering_0x258 -= 364;
                }
                if (var_busState_8c1bb9d0.base.steering_0x258 < targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            }
        } else {
            if (var_busState_8c1bb9d0.base.steering_0x258 > targetAngle) {
                var_busState_8c1bb9d0.base.steering_0x258 -= 80;
                if (var_busState_8c1bb9d0.base.steering_0x258 < targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            } else {
                if (var_busState_8c1bb9d0.base.steering_0x258 * targetAngle > 0) {
                    var_busState_8c1bb9d0.base.steering_0x258 += 182;
                } else {
                    var_busState_8c1bb9d0.base.steering_0x258 += 364;
                }
                if (var_busState_8c1bb9d0.base.steering_0x258 > targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            }
        }
    }
}

#if NAOMI_CHANGE_ARCADE_BUS_CONTROLS
STATIC void applyThrottleCabinet_8c03b816(int max, int min)
{
    int step;

    step = (int)((float)(CabinetGetAxis_8c024c26(1) - min) / ((float)max - min) * 16384.0f);

    if (CabinetGetAxis_8c024c26(1) > min &&
        step >= var_busState_8c1bb9d0.rpmRampAngle_0x2e4) {
        var_busState_8c1bb9d0.rpmRampAngle_0x2e4 += init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].accelRate_0x00;
        if (var_busState_8c1bb9d0.rpmRampAngle_0x2e4 > step) {
            var_busState_8c1bb9d0.rpmRampAngle_0x2e4 = step;
        }

        var_busState_8c1bb9d0.targetRpm_0x2e8 =
            njSin(var_busState_8c1bb9d0.rpmRampAngle_0x2e4) * MAX_RPM;
        var_busState_8c1bb9d0.base.speed_0x27c =
            var_busState_8c1bb9d0.targetRpm_0x2e8 * init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].speedRatio_0x04;

        if (var_busState_8c1bb9d0.gear_0x2f4 < 4) {
            if (var_busState_8c1bb9d0.base.speed_0x27c > init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].upshiftSpeed_0x08) {
                /* Outside views play a different shift sound. */
                if (var_cameraMode_8c227d9c < BUS_CAMERA_THIRD_PERSON_NEAR) {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x26, 0);
                } else {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x25, 0);
                }

                if (var_busState_8c1bb9d0.gear_0x2f4 == 0) {
                    /* Arms the rapid-acceleration grading check. */
                    var_runState_8c2285c4.firstUpshift_0x88 = 1;
                }
                var_busState_8c1bb9d0.gear_0x2f4++;
            } else {
                return;
            }
        } else {
            if (var_busState_8c1bb9d0.base.speed_0x27c > KMH_TO_SPEED(70.0f)) {
                var_busState_8c1bb9d0.base.speed_0x27c = KMH_TO_SPEED(70.0f);
            }
            return;
        }
    } else {
        var_busState_8c1bb9d0.base.speed_0x27c -= 0.00025f;
        if (var_busState_8c1bb9d0.base.speed_0x27c < 0.0f) {
            var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
        }

        if (var_busState_8c1bb9d0.gear_0x2f4 != 0) {
            if (var_busState_8c1bb9d0.base.speed_0x27c < init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4 - 1].upshiftSpeed_0x08) {
                if (var_cameraMode_8c227d9c < BUS_CAMERA_THIRD_PERSON_NEAR) {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x26, 0);
                } else {
                    sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x25, 0);
                }
                var_busState_8c1bb9d0.gear_0x2f4--;
            }
        }
    }

    var_busState_8c1bb9d0.targetRpm_0x2e8 =
        var_busState_8c1bb9d0.base.speed_0x27c / init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].speedRatio_0x04;
    var_busState_8c1bb9d0.rpmRampAngle_0x2e4 =
        (int)((asinf(var_busState_8c1bb9d0.targetRpm_0x2e8 / MAX_RPM) * 65536.0f) / TWO_PI);
}

STATIC void applyBrakingCabinet_8c03ba24(int max, int min)
{
    float ratio;
    float brakeAmount;

    ratio = (float)(CabinetGetAxis_8c024c26(2) - min) / ((float)max - min);
    brakeAmount = 0.002f + ratio * ratio * (var_busState_8c1bb9d0.base.speed_0x27c / 48.0f);

    var_busState_8c1bb9d0.base.speed_0x27c -= brakeAmount;
    if (var_busState_8c1bb9d0.base.speed_0x27c < 0.0f) {
        var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
    }

    if (var_busState_8c1bb9d0.gear_0x2f4 != 0) {
        if (var_busState_8c1bb9d0.base.speed_0x27c < init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4 - 1].upshiftSpeed_0x08) {
            var_busState_8c1bb9d0.gear_0x2f4--;
        }
    }

    var_busState_8c1bb9d0.targetRpm_0x2e8 =
        var_busState_8c1bb9d0.base.speed_0x27c / init_gears_8c045638[var_busState_8c1bb9d0.gear_0x2f4].speedRatio_0x04;
    var_busState_8c1bb9d0.rpmRampAngle_0x2e4 =
        (int)((asinf(var_busState_8c1bb9d0.targetRpm_0x2e8 / MAX_RPM) * 65536.0f) / TWO_PI);

    var_runState_8c2285c4.brakeAverage_0x90 += brakeAmount;
    var_runState_8c2285c4.brakeAverage_0x90 /= 2.0f;
}

STATIC void applyBrakingSfxCabinet_8c03bafc(int max, int min)
{
    if (CabinetGetAxis_8c024c26(2) <= min) {
        if (var_brakePressPeak_8c227d8c != 0) {
            if (var_brakePressPeak_8c227d8c < 0x80) {
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x28, 0);
            } else {
                sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 0x27, 0);
            }
            var_brakePressPeak_8c227d8c = 0;
        }
    } else {
        int press;

        press = max - min;
        press = ((CabinetGetAxis_8c024c26(2) - min) * max) / press;

        if (var_brakePressPeak_8c227d8c < press) {
            var_brakePressPeak_8c227d8c = press;
        }
    }
}

/* BusInputUpdate_8c0246b2 on the cabinet's pedals, steering wheel and
 * signal switches. */
void BusInputUpdateCabinet_8c03bbaa(void)
{
    AxisRange accel;
    AxisRange brake;
    int accelMin;
    int brakeMin;

    accel = CabinetGetAxisRange_8c0249e4(1);
    brake = CabinetGetAxisRange_8c0249e4(2);
    accelMin = accel.min_0x01 + 16;
    brakeMin = brake.min_0x01 + 16;

    applyBrakingSfxCabinet_8c03bafc(brake.max_0x00, brakeMin);

    switch (var_busState_8c1bb9d0.engineState_0x2e0) {
    case 0: /* engine off */
        if (CabinetGetAxis_8c024c26(2) <= brakeMin) {
            if (CabinetGetAxis_8c024c26(1) > accelMin / 2) {
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
                var_busState_8c1bb9d0.engineState_0x2e0 = 1;
                CabinetVibStart_8c0242f4(1);
            }
        } else {
            var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
        }
        updateGearSelector_8c0242ce();
        break;

    case 1: /* starting: a 30-frame crank */
        if (CabinetGetAxis_8c024c26(2) > brakeMin) {
            var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
        }

        if (var_busState_8c1bb9d0.idleFrameCounter_0x2ec++ > 30) {
            /* Stalls unless the throttle is still held without the brake. */
            if (CabinetGetAxis_8c024c26(1) > accelMin &&
                CabinetGetAxis_8c024c26(2) <= brakeMin) {
                var_busState_8c1bb9d0.engineState_0x2e0 = 2;
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
                var_busState_8c1bb9d0.field_0x2f0 = 0;
            } else {
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
                var_busState_8c1bb9d0.engineState_0x2e0 = 0;
                if (var_vibport_8c1ba354 != (Uint32)-1) {
                    pdVibMxStop(var_vibport_8c1ba354);
                }
            }
        }
        updateGearSelector_8c0242ce();
        break;

    case 2: /* running */
        if (var_busState_8c1bb9d0.gear_0x2f4 != 5) {
            if (var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
                var_runState_8c2285c4.field_0x80 = 0;
            } else {
                var_runState_8c2285c4.field_0x80++;
            }

            if (CabinetGetAxis_8c024c26(2) <= brakeMin) {
                applyThrottleCabinet_8c03b816(accel.max_0x00 - accel.min_0x01, accelMin);
                /* Resets rather than halving. */
                var_runState_8c2285c4.brakeAverage_0x90 = 0.0f;
            } else {
                applyBrakingCabinet_8c03ba24(brake.max_0x00 - brake.min_0x01, brakeMin);
                var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
            }
        } else {
            /* Reverse: speed runs negative; the brake pushes it back up
             * toward 0. */
            if (CabinetGetAxis_8c024c26(2) <= brakeMin) {
                if (CabinetGetAxis_8c024c26(1) > accelMin) {
                    float target = -((float)(CabinetGetAxis_8c024c26(1) - accelMin) /
                        ((float)accel.max_0x00 - accelMin) * KMH_TO_SPEED(20.0f));

                    if (var_busState_8c1bb9d0.base.speed_0x27c > target) {
                        var_busState_8c1bb9d0.base.speed_0x27c += -0.0015432097716256976f;
                        if (var_busState_8c1bb9d0.base.speed_0x27c < target) {
                            var_busState_8c1bb9d0.base.speed_0x27c = target;
                        }
                    } else {
                        var_busState_8c1bb9d0.base.speed_0x27c -= -0.0015432097716256976f;
                        if (var_busState_8c1bb9d0.base.speed_0x27c > target) {
                            var_busState_8c1bb9d0.base.speed_0x27c = target;
                        }
                    }
                } else {
                    var_busState_8c1bb9d0.base.speed_0x27c += 0.001f;
                    if (var_busState_8c1bb9d0.base.speed_0x27c > 0.0f) {
                        var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
                    }
                }
            } else {
                float step = (float)(CabinetGetAxis_8c024c26(2) - brakeMin) /
                    ((float)brake.max_0x00 - brakeMin) * 0.01f;
                var_busState_8c1bb9d0.base.speed_0x27c += step;
                if (var_busState_8c1bb9d0.base.speed_0x27c > 0.0f) {
                    var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
                }
                var_busState_8c1bb9d0.base.blinker_0x080 |= 1;
            }

            var_busState_8c1bb9d0.targetRpm_0x2e8 =
                -(var_busState_8c1bb9d0.base.speed_0x27c * 16384.0f);
        }

        if (var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
            updateGearSelector_8c0242ce();
            if (var_busState_8c1bb9d0.idleFrameCounter_0x2ec < 30) {
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec++;
            } else {
                var_busState_8c1bb9d0.engineState_0x2e0 = 1;
                var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
                CabinetVibStart_8c0242f4(1);
            }
        } else {
            var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
        }
        break;

    }

    /* X/B signal left/right (signalSide_0x25c 1/2) and show that side's
     * mirror, unless already in the outermost lane on that side. In auto
     * drive mode, pressing the latched side again starts a lane change. */
    if (var_driveMode_8c1bb8c8 != 0) {
        var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 2;
        if (var_busState_8c1bb9d0.laneTargetSearchDone_0x334 == 0) {
            if ((var_peripherals_8c1ba35c.press & PDD_DGT_TX) != 0) {
                switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
                case 0:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 1;
                    if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != 0x10000000) {
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_LEFT;
                    }
                    break;
                case 1:
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 0;
                    break;
                case 2:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                    break;
                }
            } else if ((var_peripherals_8c1ba35c.press & PDD_DGT_TB) != 0) {
                switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
                case 0:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 2;
                    if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != (var_runState_8c2285c4.laneFlags_0x70 << 4)) {
                        var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_RIGHT;
                    }
                    break;
                case 1:
                    var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                    break;
                case 2:
                    var_busState_8c1bb9d0.laneTargetSearchSide_0x338 = 1;
                    break;
                }
            }
        }
    } else {
        int dev;
        int targetAngle;

        /* Switches 0x100/0x200 signal left/right; toward the side already
         * on does nothing. */
        if (CabinetGetSwitches_8c024c7e(1, 0x100)) {
            switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
            case 0:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 1;
                if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != 0x10000000) {
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_LEFT;
                }
                break;
            case 1:
                break;
            case 2:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                break;
            }
        } else if (CabinetGetSwitches_8c024c7e(1, 0x200)) {
            switch (var_busState_8c1bb9d0.base.signalSide_0x25c) {
            case 0:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 2;
                if ((var_runState_8c2285c4.lane_0x6c & 1) != 0 || var_runState_8c2285c4.lane_0x6c != (var_runState_8c2285c4.laneFlags_0x70 << 4)) {
                    var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_RIGHT;
                }
                break;
            case 1:
                var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
                var_busState_8c1bb9d0.base.mirror_0x268 = MIRROR_NONE;
                break;
            case 2:
                break;
            }
        }

        /* Eases the steering angle toward the stick (BAM). Steering out steps by
         * ~80.89 one way but 80 the other -- an original-code asymmetry. Steering
         * back steps by 182, or 364 when crossing or returning to center. */
        dev = -CabinetGetSteering_8c024c14();
        if (dev > 0) {
            /* steering left */
            if ((dev -= 4) > 0) {
                if (dev >= 127) {
                    targetAngle = 0x2aaa;
                } else {
                    targetAngle = (int)((float)(dev * 60 / 127) * 65536.0f / 360.0f);
                }
            } else {
                targetAngle = 0;
            }
        } else {
            /* steering right (or centered) */
            if ((dev += 4) >= 0) {
                targetAngle = 0;
            } else if (dev <= -127) {
                targetAngle = -0x2aaa;
            } else {
                targetAngle = (int)((float)(dev * 60 / 127) * 65536.0f / 360.0f);
            }
        }

        if (var_busState_8c1bb9d0.base.steering_0x258 > 0) {
            if (var_busState_8c1bb9d0.base.steering_0x258 < targetAngle) {
                var_busState_8c1bb9d0.base.steering_0x258 += 80.888885f;
                if (var_busState_8c1bb9d0.base.steering_0x258 > targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            } else {
                if (var_busState_8c1bb9d0.base.steering_0x258 * targetAngle > 0) {
                    var_busState_8c1bb9d0.base.steering_0x258 -= 182;
                } else {
                    var_busState_8c1bb9d0.base.steering_0x258 -= 364;
                }
                if (var_busState_8c1bb9d0.base.steering_0x258 < targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            }
        } else {
            if (var_busState_8c1bb9d0.base.steering_0x258 > targetAngle) {
                var_busState_8c1bb9d0.base.steering_0x258 -= 80;
                if (var_busState_8c1bb9d0.base.steering_0x258 < targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            } else {
                if (var_busState_8c1bb9d0.base.steering_0x258 * targetAngle > 0) {
                    var_busState_8c1bb9d0.base.steering_0x258 += 182;
                } else {
                    var_busState_8c1bb9d0.base.steering_0x258 += 364;
                }
                if (var_busState_8c1bb9d0.base.steering_0x258 > targetAngle) {
                    var_busState_8c1bb9d0.base.steering_0x258 = targetAngle;
                }
            }
        }
    }
}
#endif
