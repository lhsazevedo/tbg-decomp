/* @unit Io */
#include <shinobi.h>
#include "0100bc_sound.h"
#include "010e90_vibration.h"
#include "011120_asset_queues.h"
#include "012324_io.h"
#include "014a9c_tasks.h"
#include "01bb48_vm_game.h"
#include "1ba1c8_globals.h"
#include "0129cc_game.h"
#include "version.h"
#include "includes.h" /* STATIC */
#include "serial_debug.h"
#if NAOMI_CHANGE_CABINET_IO
#include "0149b0_sbinit.h"
#include "028ce4_title.h"
#include "0475c4.h"
#include "049b60_coin.h"
#include "049d8c_jvs.h"
#endif

/* ====================
 * Compiler Definitions
 * ====================
 */

#define DGT_ABXY (PDD_DGT_TA | PDD_DGT_TB | PDD_DGT_TX | PDD_DGT_TY)
#define DGT_UDLR (PDD_DGT_KU | PDD_DGT_KD | PDD_DGT_KL | PDD_DGT_KR)

/* Stick deflection that counts as a dpad press. */
#define STICK_THRESHOLD 64

#define REPEAT_DELAY    15 /* frames held before the first repeat */
#define REPEAT_PERIOD    6 /* and between repeats after that */
#define REPEAT_RAMP     30 /* held this long, it goes to every frame */

#if NAOMI_CHANGE_CABINET_IO
#define REVERSE_BITS(x)                                                                            \
    (((x & 0x80) >> 7) + ((x & 0x40) >> 5) + ((x & 0x20) >> 3) + ((x & 0x10) >> 1) + ((x & 8) << 1) + \
     ((x & 4) << 3) + ((x & 2) << 5) + ((x & 1) << 7))
#endif

/* ====================
 * Type Declarations
 * ====================
 */

#if NAOMI_CHANGE_CABINET_IO
/* A file in the cart: IoLoadMacFiles' offset and size. */
typedef struct {
    int offset_0x00;
    int size_0x04;
} MacFile;

typedef struct {
    int file_0x00[10];
    void **dst_0x28[10];
    int count_0x50;
} MacFileQueue;

typedef struct {
    Uint8 cmd_0x00;
    Uint8 frames_0x01;
    Uint8 field_0x02[2];
} VibStep;

typedef struct {
    /* 6: none */
    int pattern_0x00;
    int step_0x04;
    Uint32 frame_0x08;
    int started_0x0c;
} VibPlayer;

typedef struct {
    int mode_0x00;
    int step_0x04;
    Uint32 timer_0x08;
    char mainId_0x0c[17];
    char romId_0x1d[19];
} IdCheckState;

typedef struct {
    int step_0x00;
    int field_0x04;
    int count_0x08;
} MotorSetupState;
#endif

/* =======================
 * Non-initialized Globals
 * =======================
 */

KeyRepeat var_keyRepeat_8c157ad4;

/* Last dpad direction the analog stick stood for, so a held stick presses once. */
Uint32 var_stickLatchX_8c157ae4;
Uint32 var_stickLatchY_8c157ae8;

#if NAOMI_CHANGE_BOOT_SENTINEL_8_BYTES
char var_bootSentinel_8c157aec[8];
#else
char var_bootSentinel_8c157aec[12];
#endif

#if NAOMI_CHANGE_CABINET_IO
Uint8 var_8c173d2c[2];
Uint8 var_switchBytes_8c173d2e[2][16];
CabinetSwitches var_switches_8c173d4e[2];
Uint8 var_systemSwitches_8c173d5e;
Uint32 var_8c173d60[128];
Uint16 var_analogs_8c173f60[0x100];
CabinetOutputs var_outputs_8c174160;
CabinetSettings var_settings_8c174164;
MotorLink var_motorLink_8c1742d8;
STATIC Uint32 var_linkCheckTimer_8c1742e4;
STATIC MacFileQueue var_macFiles_8c1742e8;
STATIC SystemSettings *var_8c17433c;
STATIC VibPlayer var_vibPlayer_8c174340;
STATIC int var_tally_8c174350;
STATIC Uint32 var_playStart_8c174354;
#endif

/* ====================
 * Forward Declarations
 * ====================
 */

#if NAOMI_CHANGE_MOTOR_STATUS
STATIC void FUN_8c023ab8(MotorLink *link);
STATIC void FUN_8c023a4e(MotorLink *link);
#endif
#if NAOMI_CHANGE_CABINET_IO
STATIC void motorPhaseStart_8c023be8(MotorLink *link, Uint8 status);
STATIC void motorPhaseSync_8c023c26(MotorLink *link, Uint8 status);
STATIC void motorPhaseAwaitReset_8c023c5e(MotorLink *link, Uint8 status);
STATIC void motorPhaseReset_8c023c88(MotorLink *link, Uint8 status);
STATIC void motorHandshake_8c023ca0(void);
STATIC void motorLinkReset_8c023d42(void);
STATIC void showIoError_8c023d9c(int error);
STATIC void idShowStep_8c024110(IdCheckState *state);
STATIC void idCodeStep_8c02416c(IdCheckState *state);
STATIC int compareStage_8c0246f4(int *keys);
STATIC int compareScore_8c024714(int *keys);
STATIC int compareTime_8c024758(int *keys);
#endif

/* ===================
 * Initialized Globals
 * ===================
 */

/* The base dir a queue carries when it holds nothing to load. */
char *init_dataEmpty_8c03be7c = "DATA EMPTY";

ButtonRemap init_btnRemapManual_8c03be80[7] = {
    /* physical, logical */
    { 0, PDD_DGT_TX },
    { 0, PDD_DGT_TB },
    { 0, PDD_DGT_TY },
    { 0, PDD_DGT_TA },
    { 0, PDD_DGT_KU },
    { 0, PDD_DGT_KD },
    { 0, PDD_DGT_ST },
};

ButtonRemap init_btnRemapAuto_8c03beb8[7] = {
    { 0, PDD_DGT_TX },
    { 0, PDD_DGT_TB },
    { 0, PDD_DGT_TY },
    { 0, PDD_DGT_TA },
    { 0, PDD_DGT_TX },
    { 0, PDD_DGT_TB },
    { 0, PDD_DGT_ST },
};

ButtonRemap init_btnRemapWheelManual_8c03bef0[5] = {
    { 0, PDD_DGT_TX },
    { 0, PDD_DGT_TB },
    { 0, PDD_DGT_TY },
    { 0, PDD_DGT_TA },
    { 0, PDD_DGT_ST },
};

ButtonRemap init_btnRemapWheelAuto_8c03bf18[5] = {
    { 0, PDD_DGT_TX },
    { 0, PDD_DGT_TB },
    { 0, PDD_DGT_TY },
    { 0, PDD_DGT_TA },
    { 0, PDD_DGT_ST },
};

STATIC const char *init_fortyFive_8c03bf40 = "FortyFive";

#if NAOMI_CHANGE_MOTOR_STATUS
/* By var_motorLink_8c1742d8.phase_0x04; game's motorHandshake_8c023ca0 takes phase 2 on. */
STATIC void (*init_8c0585bc[])(MotorLink *link) = {
    FUN_8c023ab8,
    FUN_8c023a4e,
};
#endif

#if NAOMI_CHANGE_CABINET_IO
/* by var_motorLink_8c1742d8.phase_0x04 */
STATIC void (*init_motorPhases_8c0585c4[])(MotorLink *link, Uint8 status) = {
    motorPhaseReset_8c023c88,
    motorPhaseAwaitReset_8c023c5e,
    motorPhaseSync_8c023c26,
    motorPhaseStart_8c023be8,
    FUN_8c023b84,
};

/* by var_motorLink_8c1742d8.ready_0x00 */
STATIC void (*init_motorModes_8c0585d8[])(void) = {
    motorHandshake_8c023ca0,
    FUN_8c023b74,
};

/* by file: the mac files */
STATIC MacFile init_macFiles_8c0585e0[24] = {
    { 0x200000, 0x0c8ec },
    { 0x20c8ec, 0x0c8ec },
    { 0x2191d8, 0x0c8ec },
    { 0x225ac4, 0x0d8bc },
    { 0x233380, 0x0d838 },
    { 0x240bb8, 0x0d838 },
    { 0x24e3f0, 0x099e0 },
    { 0x257dd0, 0x099b8 },
    { 0x261788, 0x099b8 },
    { 0x26b140, 0x0a5e8 },
    { 0x275728, 0x0a5c4 },
    { 0x27fcec, 0x0a5c4 },
    { 0x28a2b0, 0x20020 },
    { 0x2aa2d0, 0x01768 },
    { 0x2aba38, 0x00dc8 },
    { 0x2ac800, 0x20020 },
    { 0x2cc820, 0x0153c },
    { 0x2cdd5c, 0x0057c },
    { 0x2ce2d8, 0x0153c },
    { 0x2cf814, 0x0057c },
    { 0x2cfd90, 0x00834 },
    { 0x2d05c4, 0x00244 },
    { 0x2d0808, 0x00834 },
    { 0x2d103c, 0x00234 },
};

STATIC void (*init_idCheckSteps_8c0586a0[])(IdCheckState *state) = {
    idCodeStep_8c02416c,
    idShowStep_8c024110,
};

STATIC VibStep init_8c0586a8[] = {
    { 0xb9, 3 },
    { 0xb8, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c0586b4[] = {
    { 0x99, 3 },
    { 0x9a, 3 },
    { 0x99, 3 },
    { 0x98, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c0586c8[] = {
    { 0x9e, 3 },
    { 0x9f, 3 },
    { 0x9e, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c0586d8[] = {
    { 0xb2, 3 },
    { 0x92, 3 },
    { 0xaa, 3 },
    { 0x8c, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c0586f4[] = {
    { 0xb3, 3 },
    { 0x93, 3 },
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0x9d, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c058714[] = {
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0xb3, 3 },
    { 0x93, 3 },
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0x9d, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep *init_vibPatternsD_8c05873c[] = {
    init_8c0586a8,
    init_8c0586b4,
    init_8c0586c8,
    init_8c0586d8,
    init_8c0586f4,
    init_8c058714,
};

STATIC VibStep init_8c058754[] = {
    { 0xb9, 3 },
    { 0xb8, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c058760[] = {
    { 0x99, 3 },
    { 0x9a, 3 },
    { 0x99, 3 },
    { 0x98, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c058774[] = {
    { 0x9e, 3 },
    { 0x9f, 3 },
    { 0x9e, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c058784[] = {
    { 0xb2, 3 },
    { 0x92, 3 },
    { 0xaa, 3 },
    { 0x8c, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c0587a0[] = {
    { 0xb3, 3 },
    { 0x93, 3 },
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0x9d, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c0587c0[] = {
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0xb3, 3 },
    { 0x93, 3 },
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0x9d, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep *init_vibPatternsG_8c0587e8[] = {
    init_8c058754,
    init_8c058760,
    init_8c058774,
    init_8c058784,
    init_8c0587a0,
    init_8c0587c0,
};

STATIC VibStep init_8c058800[] = {
    { 0xb9, 3 },
    { 0xb8, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c05880c[] = {
    { 0x99, 3 },
    { 0x9a, 3 },
    { 0x99, 3 },
    { 0x98, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c058820[] = {
    { 0x9e, 3 },
    { 0x9f, 3 },
    { 0x9e, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c058830[] = {
    { 0xb2, 3 },
    { 0x92, 3 },
    { 0xaa, 3 },
    { 0x8c, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c05884c[] = {
    { 0xb3, 3 },
    { 0x93, 3 },
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0x9d, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep init_8c05886c[] = {
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0xb3, 3 },
    { 0x93, 3 },
    { 0xab, 3 },
    { 0x8b, 3 },
    { 0x9d, 3 },
    { 0x9c, 3 },
    { 0x9b, 3 },
    { 0, 0 },
};
STATIC VibStep *init_vibPatternsJ_8c058894[] = {
    init_8c058800,
    init_8c05880c,
    init_8c058820,
    init_8c058830,
    init_8c05884c,
    init_8c05886c,
};

/* by OperatorSettings.motorType_0x05 */
STATIC VibStep **init_vibPatterns_8c0588ac[] = {
    init_vibPatternsD_8c05873c,
    init_vibPatternsG_8c0587e8,
    init_vibPatternsJ_8c058894,
};

/* Over RankInsert's keys; each breaks a tie with the next. */
STATIC int (*init_compares_8c0588b8[])(int *keys) = {
    compareStage_8c0246f4,
    compareScore_8c024714,
    compareTime_8c024758,
};

STATIC CabinetRankEntry init_defaultRanking0_8c0588c4[10] = {
    { 1, { 8, 12, 0 }, 22, 330, 0 },
    { 2, { 18, 0, 12 }, 19, 300, 0 },
    { 3, { 4, 12, 2 }, 15, 260, 0 },
    { 4, { 11, 14, 18 }, 11, 220, 0 },
    { 5, { 19, 14, 7 }, 10, 210, 0 },
    { 6, { 8, 12, 6 }, 8, 190, 0 },
    { 7, { 18, 19, 21 }, 5, 160, 0 },
    { 8, { 1, 17, 3 }, 4, 140, 0 },
    { 9, { 12, 14, 17 }, 4, 150, 0 },
    { 10, { 3, 24, 20 }, 3, 140, 0 },
};
STATIC CabinetRankEntry init_defaultRanking1_8c058964[10] = {
    { 1, { 8, 12, 0 }, 15, 260, 0 },
    { 2, { 17, 0, 8 }, 13, 240, 0 },
    { 3, { 3, 14, 12 }, 11, 220, 0 },
    { 4, { 1, 0, 17 }, 10, 200, 0 },
    { 5, { 0, 2, 3 }, 10, 210, 0 },
    { 6, { 3, 20, 10 }, 8, 190, 0 },
    { 7, { 18, 4, 6 }, 6, 170, 0 },
    { 8, { 18, 4, 0 }, 5, 160, 0 },
    { 9, { 4, 15, 8 }, 3, 130, 0 },
    { 10, { 15, 4, 17 }, 3, 140, 0 },
};
Uint32 init_8c058a04[6] = {
    0x235101e4, 0x3d3fba8b, 0x60fceedc, 0x0d2a7e0d,
    0x0724687d, 0xb77390ef,
};
Uint32 init_8c058a1c[10] = {
    0xdb1d5ee3, 0x633d5ec2, 0xd853d3ad, 0x9e7774cd,
    0x28cfcae9, 0xd14c0f73, 0xbc993087, 0xd0aa87db,
    0xd602b715, 0x04d0ed36,
};
Uint32 init_8c058a44[14] = {
    0x9121c6e0, 0x8213aa59, 0x0f45f9ea, 0xc43bd350,
    0x34e9e9b3, 0x6e35af09, 0x5619af77, 0xc0e7b1f0,
    0x6a6c8e2c, 0x9b937062, 0xb142f2e3, 0x24cecbac,
    0x11c1a46c, 0x0a279d11,
};
#endif

/* =========
 * Functions
 * =========
 */

/* Port 0 as is, plus dpad presses from the analog stick and dpad key repeat. */
STATIC void inputMenuTask_8c012324(Task *task, void *state)
{
    Uint32 support;

    var_resetRequested_8c157a78 = 0;
    var_peripheral_8c1ba358 = pdGetPeripheral(0);

    support = var_peripheral_8c1ba358->support & BT_CONTROLLER;
    if (
        (var_peripheral_8c1ba358->info->type & PDD_DEVTYPE_CONTROLLER) &&
        (support == BT_CONTROLLER || support == BT_RACING)
    ) {
        var_peripherals_8c1ba35c = *var_peripheral_8c1ba358;
        var_activeCtrlType_8c157a70 = support;
        switch (support) {
        case BT_CONTROLLER:
            /* The racing controller has no stick to fold in. */
            if (var_peripherals_8c1ba35c.x1 < -STICK_THRESHOLD) {
                var_peripherals_8c1ba35c.on |= PDD_DGT_KL;
                if (!(var_stickLatchX_8c157ae4 & PDD_DGT_KL)) {
                    var_peripherals_8c1ba35c.press |= PDD_DGT_KL;
                }
                var_stickLatchX_8c157ae4 = PDD_DGT_KL;
            }
            else if (var_peripherals_8c1ba35c.x1 > STICK_THRESHOLD) {
                var_peripherals_8c1ba35c.on |= PDD_DGT_KR;
                if (!(var_stickLatchX_8c157ae4 & PDD_DGT_KR)) {
                    var_peripherals_8c1ba35c.press |= PDD_DGT_KR;
                }
                var_stickLatchX_8c157ae4 = PDD_DGT_KR;
            }
            else {
                var_stickLatchX_8c157ae4 = 0;
            }

            if (var_peripherals_8c1ba35c.y1 < -STICK_THRESHOLD) {
                var_peripherals_8c1ba35c.on |= PDD_DGT_KU;
                if (!(var_stickLatchY_8c157ae8 & PDD_DGT_KU)) {
                    var_peripherals_8c1ba35c.press |= PDD_DGT_KU;
                }
                var_stickLatchY_8c157ae8 = PDD_DGT_KU;
            }
            else if (var_peripherals_8c1ba35c.y1 > STICK_THRESHOLD) {
                var_peripherals_8c1ba35c.on |= PDD_DGT_KD;
                if (!(var_stickLatchY_8c157ae8 & PDD_DGT_KD)) {
                    var_peripherals_8c1ba35c.press |= PDD_DGT_KD;
                }
                var_stickLatchY_8c157ae8 = PDD_DGT_KD;
            }
            else {
                var_stickLatchY_8c157ae8 = 0;
            }

            /* Sega's mandatory soft-reset combo. */
            if (
                (var_peripheral_8c1ba358->press & PDD_DGT_ST) &&
                ((var_peripheral_8c1ba358->on & DGT_ABXY) == DGT_ABXY)
            ) {
                var_resetRequested_8c157a78 = 1;
            }
            break;

        case BT_RACING:
            /* The wheel has no X/Y, so the combo is Start + A + B. */
            if (
                (var_peripheral_8c1ba358->press & PDD_DGT_ST) &&
                ((var_peripheral_8c1ba358->on & (PDD_DGT_TA | PDD_DGT_TB)) ==
                    (PDD_DGT_TA | PDD_DGT_TB))
            ) {
                var_resetRequested_8c157a78 = 1;
            }
            break;
        }
    }
    else {
        var_peripherals_8c1ba35c = const_peripheralZero_8c033318;
        var_vibport_8c1ba354 = -1;
        var_activeCtrlType_8c157a70 = -1;
    }

    switch (var_keyRepeat_8c157ad4.active_0x00) {
        case 0:
            if (var_peripherals_8c1ba35c.on & DGT_UDLR) {
                var_keyRepeat_8c157ad4.active_0x00 = 1;
                var_keyRepeat_8c157ad4.counter_0x04 = 0;
                var_keyRepeat_8c157ad4.period_0x08 = REPEAT_DELAY;
                var_keyRepeat_8c157ad4.totalFrames_0x0c = 0;
            }
            break;

        case 1:
            if (var_peripherals_8c1ba35c.on & DGT_UDLR) {
                if (++var_keyRepeat_8c157ad4.counter_0x04 >= var_keyRepeat_8c157ad4.period_0x08) {
                    var_keyRepeat_8c157ad4.counter_0x04 = 0;
                    var_keyRepeat_8c157ad4.period_0x08 = REPEAT_PERIOD;
                    var_peripherals_8c1ba35c.press |=
                        var_peripherals_8c1ba35c.on & DGT_UDLR;
                }
                if (++var_keyRepeat_8c157ad4.totalFrames_0x0c > REPEAT_RAMP) {
                    var_keyRepeat_8c157ad4.period_0x08 = 1;
                }
            } else {
                var_keyRepeat_8c157ad4.active_0x00 = 0;
            }
            break;
    }

    VmGameUpdateLcd_8c01c910();
    SndUpdateAdxVolFade_8c010a40();
}

/* Drive input for manual transmission, through the configurable remap tables. */
STATIC void inputManualTask_8c012504(Task *task, void *state)
{
    Uint32 support;
    PDS_PERIPHERAL *per;
    int i;

    var_resetRequested_8c157a78 = 0;
    var_peripheral_8c1ba358 = pdGetPeripheral(0);

    support = var_peripheral_8c1ba358->support & BT_CONTROLLER;
    if (
        (var_peripheral_8c1ba358->info->type & PDD_DEVTYPE_CONTROLLER) &&
        (support == BT_CONTROLLER || support == BT_RACING)
    ) {
        var_peripherals_8c1ba35c.r = var_peripheral_8c1ba358->r;
        var_peripherals_8c1ba35c.l = var_peripheral_8c1ba358->l;
        var_peripherals_8c1ba35c.x1 = var_peripheral_8c1ba358->x1;
        var_peripherals_8c1ba35c.on = 0;
        var_peripherals_8c1ba35c.press = 0;
        var_activeCtrlType_8c157a70 = support;

        switch (support) {
        case BT_CONTROLLER:
            LOG_TRACE(("[IO] inputManualTask_8c012504: standard controller\n"))
            for (i = 0; i < 7; i++) {
                if (var_peripheral_8c1ba358->on & init_btnRemapManual_8c03be80[i].physical_0x00) {
                    var_peripherals_8c1ba35c.on |= init_btnRemapManual_8c03be80[i].logical_0x04;
                }
            }
            for (i = 0; i < 7; i++) {
                if (var_peripheral_8c1ba358->press & init_btnRemapManual_8c03be80[i].physical_0x00) {
                    var_peripherals_8c1ba35c.press |= init_btnRemapManual_8c03be80[i].logical_0x04;
                }
            }
            /* Sega's mandatory soft-reset combo. */
            if ((var_peripheral_8c1ba358->press & PDD_DGT_ST) &&
                (var_peripheral_8c1ba358->on & DGT_ABXY) == DGT_ABXY) {
                LOG_DEBUG(("[IO] inputManualTask_8c012504: soft-reset combo held\n"))
                var_resetRequested_8c157a78 = 1;
            }
            break;

        case BT_RACING:
            LOG_TRACE(("[IO] inputManualTask_8c012504: racing wheel\n"))
            for (i = 0; i < 5; i++) {
                if (var_peripheral_8c1ba358->on & init_btnRemapWheelManual_8c03bef0[i].physical_0x00) {
                    var_peripherals_8c1ba35c.on |= init_btnRemapWheelManual_8c03bef0[i].logical_0x04;
                }
            }
            for (i = 0; i < 5; i++) {
                if (var_peripheral_8c1ba358->press & init_btnRemapWheelManual_8c03bef0[i].physical_0x00) {
                    var_peripherals_8c1ba35c.press |= init_btnRemapWheelManual_8c03bef0[i].logical_0x04;
                }
            }
            /* Forward/reverse selector: at a standstill with the brake past
               half, Y becomes the dpad press updateGearSelector_8c0242ce reads --
               Up to leave reverse, Down to enter it. */
            if ((var_peripherals_8c1ba35c.press & PDD_DGT_TY) &&
                var_busState_8c1bb9d0.base.speed_0x27c == 0.0f &&
                var_peripherals_8c1ba35c.l > 0x80) {
                LOG_DEBUG(("[IO] inputManualTask_8c012504: gear selector (gear %d)\n", var_busState_8c1bb9d0.gear_0x2f4))
                if (var_busState_8c1bb9d0.gear_0x2f4 == 5) {
                    var_peripherals_8c1ba35c.press ^= (PDD_DGT_TY | PDD_DGT_KU);
                } else if (var_busState_8c1bb9d0.gear_0x2f4 == 0) {
                    var_peripherals_8c1ba35c.press ^= (PDD_DGT_TY | PDD_DGT_KD);
                }
            } else {
                /* The wheel has no X/Y, so the combo is Start + A + B. */
                if ((var_peripheral_8c1ba358->press & PDD_DGT_ST) &&
                    (var_peripheral_8c1ba358->on & (PDD_DGT_TA | PDD_DGT_TB)) ==
                        (PDD_DGT_TA | PDD_DGT_TB)) {
                    LOG_DEBUG(("[IO] inputManualTask_8c012504: soft-reset combo held (wheel)\n"))
                    var_resetRequested_8c157a78 = 1;
                }
            }
            break;
        }

#if !NAOMI_CHANGE_NO_PAD_VIB_PORT
        per = pdGetPeripheral(1);
        if (per->info->type & PDD_DEVTYPE_VIBRATION) {
            var_vibport_8c1ba354 = 1;
        } else {
            per = pdGetPeripheral(2);
            if (per->info->type & PDD_DEVTYPE_VIBRATION) {
                var_vibport_8c1ba354 = 2;
            } else {
                var_vibport_8c1ba354 = -1;
            }
        }
    } else {
        LOG_TRACE(("[IO] inputManualTask_8c012504: no supported controller on port 0\n"))
        var_peripherals_8c1ba35c = const_peripheralZero_8c033318;
        var_vibport_8c1ba354 = -1;
        var_activeCtrlType_8c157a70 = -1;
#endif
    }
#if NAOMI_CHANGE_NO_PAD_VIB_PORT
    var_vibport_8c1ba354 = -1;
#endif

    VmGameUpdateLcd_8c01c910();
}

/* The same for automatic transmission, without the forward/reverse selector. */
STATIC void inputAutoTask_8c012718(Task *task, void *state)
{
    Uint32 support;
    PDS_PERIPHERAL *per;
    int i;

    var_resetRequested_8c157a78 = 0;
    var_peripheral_8c1ba358 = pdGetPeripheral(0);

    support = var_peripheral_8c1ba358->support & BT_CONTROLLER;
    if (
        (var_peripheral_8c1ba358->info->type & PDD_DEVTYPE_CONTROLLER) &&
        (support == BT_CONTROLLER || support == BT_RACING)
    ) {
        var_peripherals_8c1ba35c.r = var_peripheral_8c1ba358->r;
        var_peripherals_8c1ba35c.l = var_peripheral_8c1ba358->l;
        var_peripherals_8c1ba35c.x1 = var_peripheral_8c1ba358->x1;
        var_peripherals_8c1ba35c.on = 0;
        var_peripherals_8c1ba35c.press = 0;
        var_activeCtrlType_8c157a70 = support;

        switch (support) {
        case BT_CONTROLLER:
            LOG_TRACE(("[IO] inputAutoTask_8c012718: standard controller\n"))
            for (i = 0; i < 7; i++) {
                if (var_peripheral_8c1ba358->on & init_btnRemapAuto_8c03beb8[i].physical_0x00) {
                    var_peripherals_8c1ba35c.on |= init_btnRemapAuto_8c03beb8[i].logical_0x04;
                }
            }
            for (i = 0; i < 7; i++) {
                if (var_peripheral_8c1ba358->press & init_btnRemapAuto_8c03beb8[i].physical_0x00) {
                    var_peripherals_8c1ba35c.press |= init_btnRemapAuto_8c03beb8[i].logical_0x04;
                }
            }
            /* Sega's mandatory soft-reset combo. */
            if ((var_peripheral_8c1ba358->press & PDD_DGT_ST) &&
                (var_peripheral_8c1ba358->on & DGT_ABXY) == DGT_ABXY) {
                LOG_DEBUG(("[IO] inputAutoTask_8c012718: soft-reset combo held\n"))
                var_resetRequested_8c157a78 = 1;
            }
            break;

        case BT_RACING:
            LOG_TRACE(("[IO] inputAutoTask_8c012718: racing wheel\n"))
            for (i = 0; i < 5; i++) {
                if (var_peripheral_8c1ba358->on & init_btnRemapWheelAuto_8c03bf18[i].physical_0x00) {
                    var_peripherals_8c1ba35c.on |= init_btnRemapWheelAuto_8c03bf18[i].logical_0x04;
                }
            }
            for (i = 0; i < 5; i++) {
                if (var_peripheral_8c1ba358->press & init_btnRemapWheelAuto_8c03bf18[i].physical_0x00) {
                    var_peripherals_8c1ba35c.press |= init_btnRemapWheelAuto_8c03bf18[i].logical_0x04;
                }
            }
            /* The wheel has no X/Y, so the combo is Start + A + B. */
            if ((var_peripheral_8c1ba358->press & PDD_DGT_ST) &&
                (var_peripheral_8c1ba358->on & (PDD_DGT_TA | PDD_DGT_TB)) ==
                    (PDD_DGT_TA | PDD_DGT_TB)) {
                LOG_DEBUG(("[IO] inputAutoTask_8c012718: soft-reset combo held (wheel)\n"))
                var_resetRequested_8c157a78 = 1;
            }
            break;
        }

#if !NAOMI_CHANGE_NO_PAD_VIB_PORT
        per = pdGetPeripheral(1);
        if (per->info->type & PDD_DEVTYPE_VIBRATION) {
            var_vibport_8c1ba354 = 1;
        } else {
            per = pdGetPeripheral(2);
            if (per->info->type & PDD_DEVTYPE_VIBRATION) {
                var_vibport_8c1ba354 = 2;
            } else {
                var_vibport_8c1ba354 = -1;
            }
        }
#endif
    } else {
#if !NAOMI_CHANGE_NO_PAD_VIB_PORT
        LOG_TRACE(("[IO] inputAutoTask_8c012718: no supported controller on port 0\n"))
        var_peripherals_8c1ba35c = const_peripheralZero_8c033318;
        var_vibport_8c1ba354 = -1;
        var_activeCtrlType_8c157a70 = -1;
#endif
    }

    VmGameUpdateLcd_8c01c910();
}

#if NAOMI_CHANGE_INPUT_RAW_TASK
/* Port 0's held buttons as they are. */
STATIC void inputRawTask_8c023956(Task *task, void *state)
{
    var_peripheral_8c1ba358 = pdGetPeripheral(0);
    var_peripherals_8c1ba35c.on = var_peripheral_8c1ba358->on;
}
#endif

/* mode: 0 menus, 1 drive; anything else installs nothing. */
void IoInstall_8c0128cc(int mode)
{
    void *installed_state;

    switch (mode) {
        case 0:
            LOG_DEBUG(("[IO] IoInstall_8c0128cc: queueing inputMenuTask_8c012324\n"))
            TaskInstall_8c014ae8(var_tasks_8c1ba3c8, inputMenuTask_8c012324,
                              &var_pushedTask_8c157a74, &installed_state, 0);
            var_stickLatchX_8c157ae4 = 0;
            var_stickLatchY_8c157ae8 = 0;
            var_keyRepeat_8c157ad4.active_0x00 = 0;
            break;

        case 1:
            if (var_driveMode_8c1bb8c8 == 0) {
                LOG_DEBUG(("[IO] IoInstall_8c0128cc: queueing inputManualTask_8c012504\n"))
                TaskInstall_8c014ae8(var_tasks_8c1ba3c8, inputManualTask_8c012504,
                                  &var_pushedTask_8c157a74, &installed_state, 0);
            } else {
                LOG_DEBUG(("[IO] IoInstall_8c0128cc: queueing inputAutoTask_8c012718\n"))
                TaskInstall_8c014ae8(var_tasks_8c1ba3c8, inputAutoTask_8c012718,
                                  &var_pushedTask_8c157a74, &installed_state, 0);
            }
            break;
#if NAOMI_CHANGE_INPUT_RAW_TASK

        case 2:
            TaskInstall_8c014ae8(var_tasks_8c1ba3c8, inputRawTask_8c023956,
                              &var_pushedTask_8c157a74, &installed_state, 0);
            break;
#endif
    }
}

/* One frame of drive input, so the drive's first frame already sees mapped
 * buttons. */
void IoPollDrive_8c012970(void)
{
    if (var_driveMode_8c1bb8c8 == 0) {
        LOG_TRACE(("[IO] IoPollDrive_8c012970: dispatch inputManualTask_8c012504\n"))
        inputManualTask_8c012504(NULL, NULL);
    } else {
        LOG_TRACE(("[IO] IoPollDrive_8c012970: dispatch inputAutoTask_8c012718\n"))
        inputAutoTask_8c012718(NULL, NULL);
    }
}

/* True only on the first call since power-on: the sentinel lives in BSS, which
 * a return to the title leaves standing. */
int IoCheckColdBoot_8c012984(void)
{
    if (strcmp(var_bootSentinel_8c157aec, init_fortyFive_8c03bf40) != 0) {
        LOG_DEBUG(("[IO] IoCheckColdBoot_8c012984: setting name to \"%s\"\n", init_fortyFive_8c03bf40))
        strcpy(var_bootSentinel_8c157aec, init_fortyFive_8c03bf40);
        return 1;
    }
    LOG_DEBUG(("[IO] IoCheckColdBoot_8c012984: name already \"%s\"\n", var_bootSentinel_8c157aec))
    return 0;
}

#if NAOMI_CHANGE_MOTOR_STATUS
STATIC void FUN_8c023a4e(MotorLink *link)
{
    njPrint(NJM_LOCATION(15, 28), "MOTOR TROUBLE CODE:%x", var_motorLink_8c1742d8.status_0x08);
}

STATIC void FUN_8c023ab8(MotorLink *link)
{
    if (var_outputs_8c174160.pending_0x02 == 0) {
        var_motorLink_8c1742d8.status_0x08 =
            ~(((var_switches_8c173d4e[0].held_0x00 & 0x8000) >> 15) + ((var_switches_8c173d4e[0].held_0x00 & 0x4000) >> 13) +
              ((var_switches_8c173d4e[0].held_0x00 & 0x2000) >> 11) + ((var_switches_8c173d4e[0].held_0x00 & 0x1000) >> 9) +
              ((var_switches_8c173d4e[1].held_0x00 & 0x8000) >> 11) + ((var_switches_8c173d4e[1].held_0x00 & 0x4000) >> 9) +
              ((var_switches_8c173d4e[1].held_0x00 & 0x2000) >> 7) + ((var_switches_8c173d4e[1].held_0x00 & 0x1000) >> 5));
        if (var_motorLink_8c1742d8.status_0x08 == 0xff) {
            if (++link->retries_0x0a > 30) {
                var_motorLink_8c1742d8.ready_0x00 = 0;
                var_motorLink_8c1742d8.phase_0x04 = 2;
            }
        } else if ((var_motorLink_8c1742d8.status_0x08 >= 0xe0 && var_motorLink_8c1742d8.status_0x08 <= 0xe3) ||
                   (var_motorLink_8c1742d8.status_0x08 >= 0xe6 && var_motorLink_8c1742d8.status_0x08 <= 0xe9) ||
                   var_motorLink_8c1742d8.status_0x08 == 0xea) {
            link->phase_0x04++;
        } else {
            link->retries_0x0a = 0;
        }
    }
}

void FUN_8c023b74(void)
{
    init_8c0585bc[var_motorLink_8c1742d8.phase_0x04](&var_motorLink_8c1742d8);
}

void FUN_8c023b84(MotorLink *link, Uint8 status)
{
    njPrint(NJM_LOCATION(4, 28), "MOTOR NETWORK ERROR IN:%x OUT:%x", link->sent_0x09, link->status_0x08);
}
#endif

#if NAOMI_CHANGE_CABINET_IO
STATIC void motorPhaseStart_8c023be8(MotorLink *link, Uint8 status) {
    if (++link->retries_0x0a < 30) {
        if (status == 0x3f) {
            motorLinkReset_8c023d42();
            link->ready_0x00 = 1;
        } else {
            IoMotorSend_8c024554(0x3f);
        }
    } else {
        link->status_0x08 = status;
        link->sent_0x09 = 0x3f;
        link->phase_0x04 = 4;
    }
}

STATIC void motorPhaseSync_8c023c26(MotorLink *link, Uint8 status) {
    if (++link->retries_0x0a < 30) {
        if (status == 0xf0) {
            link->phase_0x04 = 3;
            link->retries_0x0a = 0;
            IoMotorSend_8c024554(0x3f);
        } else {
            IoMotorSend_8c024554(0xf0);
        }
    } else {
        link->status_0x08 = status;
        link->sent_0x09 = 0xf0;
        link->phase_0x04 = 4;
    }
}

STATIC void motorPhaseAwaitReset_8c023c5e(MotorLink *link, Uint8 status) {
    if (status == 0xff || (status & 0x10) == 0x10 || (status & 8) == 8) {
        link->status_0x08 = status;
        link->phase_0x04 = 2;
    } else {
        IoMotorSend_8c024554(0xf1);
    }
}

STATIC void motorPhaseReset_8c023c88(MotorLink *link, Uint8 status) {
    IoMotorSend_8c024554(0xf1);
    link->phase_0x04 = 1;
}

/* The board's status: ~ of bits 15-12 of both players' switches. */
STATIC void motorHandshake_8c023ca0(void) {
    Uint8 status =
        ~(((var_switches_8c173d4e[0].held_0x00 & 0x8000) >> 15) + ((var_switches_8c173d4e[0].held_0x00 & 0x4000) >> 13) +
          ((var_switches_8c173d4e[0].held_0x00 & 0x2000) >> 11) + ((var_switches_8c173d4e[0].held_0x00 & 0x1000) >> 9) +
          ((var_switches_8c173d4e[1].held_0x00 & 0x8000) >> 11) + ((var_switches_8c173d4e[1].held_0x00 & 0x4000) >> 9) +
          ((var_switches_8c173d4e[1].held_0x00 & 0x2000) >> 7) + ((var_switches_8c173d4e[1].held_0x00 & 0x1000) >> 5));

    init_motorPhases_8c0585c4[var_motorLink_8c1742d8.phase_0x04](&var_motorLink_8c1742d8, status);
}

void IoMotorUpdate_8c023d34(void) {
    init_motorModes_8c0585d8[var_motorLink_8c1742d8.ready_0x00]();
}

STATIC void motorLinkReset_8c023d42(void) {
    var_motorLink_8c1742d8.ready_0x00 = 0;
    var_motorLink_8c1742d8.phase_0x04 = 0;
    var_motorLink_8c1742d8.status_0x08 = 0;
    var_motorLink_8c1742d8.retries_0x0a = 0;
}

void IoCheckLink_8c023d52(void) {
    int node = nlaJAMMANodes;
    int i;
    int errors;

    if (++var_linkCheckTimer_8c1742e4 > 1800) {
        var_linkCheckTimer_8c1742e4 = 0;
        errors = 0;
        for (i = 0; i < 8; i++) {
            if (nlaJAMMAAcknowError[node][i] > 360) {
                errors++;
            }
        }
        if (errors) {
            showIoError_8c023d9c(3);
        }
    }
}

/* Never returns: 1 no board, 2 the board falls short, 3 link errors. */
STATIC void showIoError_8c023d9c(int error) {
    int node = nlaJAMMANodes;
    Uint8 *system;
    int frame;

    if (error == 0) {
        return;
    }
    njPrintSize(16);
    system = &nlaInput6149[5];
    for (frame = 0;; frame++) {
        njWaitVSync();
        nlaOldJAMMAAccess();
        if (!(*system & 0x10)) {
            SbExitSystem_8c014a24();
            njWaitVSync();
            njWaitVSync();
            nlaJumpTestMode();
        }
        if (frame & 32) {
            njPrint(NJM_LOCATION(15, 18), "ERROR !!");
        }
        switch (error) {
        case 1:
            njPrint(NJM_LOCATION(2, 21), "I/O BD IS NOT CONNECTED TO NAOMI BD.");
            break;
        case 2:
            njPrint(NJM_LOCATION(0, 6), "I/O BOARD SPECIFICATION");
            njPrint(NJM_LOCATION(0, 7), "~~~~~~~~~~~~~~~~~~~~~~~");
            njPrint(NJM_LOCATION(0, 8), "PLAYERS       %d", nlaJAMMAInfo[node].switchInfo_0x94[0]);
            njPrint(NJM_LOCATION(0, 9), "   BITS       %d", nlaJAMMAInfo[node].switchInfo_0x94[1]);
            njPrint(NJM_LOCATION(0, 10), "   BYTES      %d", nlaJAMMAInfo[node].switchInfo_0x94[2]);
            njPrint(NJM_LOCATION(0, 11), "COIN CHUTES   %d", nlaJAMMAInfo[node].coinSlots_0x97);
            njPrint(NJM_LOCATION(0, 12), "A/D CHANNELS  %d", nlaJAMMAInfo[node].analogs_0x98);
            njPrint(NJM_LOCATION(0, 14), "I/O BD CONNECTED TO NAOMI BD DOES,");
            njPrint(NJM_LOCATION(0, 15), "NOT FULFILL");
            njPrint(NJM_LOCATION(0, 16), "THE GAME SPECS.");
            break;
        case 3:
            njPrint(NJM_LOCATION(0, 21), "ERROR OCCURED BETWEEN NAOMI BD AND I/O BD.");
            break;
        }
    }
}

/* 0 if the board has two players, 12 switches, 3 axes and a coin chute. */
STATIC int checkBoard_8c023f1a(void) {
    int node = nlaJAMMANodes;
    JvsBoard *board;
    Uint8 *switches;

    if (node == 0) {
        return 1;
    }
    nlaJAMMASetPrimaryNode(1);
    board = &nlaJAMMAInfo[node];
    switches = board->switchInfo_0x94;
    if (switches[0] < 2 || switches[1] < 12 || board->analogs_0x98 < 3 || board->coinSlots_0x97 < 1) {
        return 2;
    }
    return 0;
}

void IoReleaseTexture_8c023f7e(CabinetTexture *tex) {
    njReleaseTexture(&tex->list_0x38);
}

void IoLoadTexture_8c023fd4(void *data, CabinetTexture *tex, Uint32 globalIndex) {
    njSetTextureInfo(&tex->info_0x00, data, 0x102, 256, 256);
    njSetTextureName(&tex->name_0x2c, &tex->info_0x00, globalIndex, 0x40800000);
    njLoadTexture(&tex->list_0x38);
    syFree(data);
}

void IoLoadMacFiles_8c024012(void) {
    int i;

    for (i = 0; i < 10; i++) {
        if (var_macFiles_8c1742e8.file_0x00[i] == -1) {
            break;
        }
        if (var_macFiles_8c1742e8.file_0x00[i] > 24) {
            continue;
        }
        *var_macFiles_8c1742e8.dst_0x28[i] = syMalloc(init_macFiles_8c0585e0[var_macFiles_8c1742e8.file_0x00[i]].size_0x04);
        nlaReadROM(init_macFiles_8c0585e0[var_macFiles_8c1742e8.file_0x00[i]].offset_0x00, *var_macFiles_8c1742e8.dst_0x28[i],
                     init_macFiles_8c0585e0[var_macFiles_8c1742e8.file_0x00[i]].size_0x04);
    }
    IoClearMacFiles_8c0240c8();
}

void IoQueueMacFile_8c0240a0(int file, void **dst) {
    if (var_macFiles_8c1742e8.count_0x50 >= 10) {
        return;
    }
    var_macFiles_8c1742e8.file_0x00[var_macFiles_8c1742e8.count_0x50] = file;
    var_macFiles_8c1742e8.dst_0x28[var_macFiles_8c1742e8.count_0x50] = dst;
    var_macFiles_8c1742e8.count_0x50++;
}

void IoClearMacFiles_8c0240c8(void) {
    int *file;
    int i;

    file = var_macFiles_8c1742e8.file_0x00;
    var_macFiles_8c1742e8.count_0x50 = 0;
    for (i = 0; i < 10; i++, file++) {
        *file = -1;
    }
}

STATIC void idShowStep_8c024110(IdCheckState *state) {
    NJS_POLYGON_VTX box[4] = {
        { 176.0f, 400.0f, 5.0f, 0xff000000 },
        { 176.0f, 455.0f, 5.0f, 0xff000000 },
        { 607.0f, 400.0f, 5.0f, 0xff000000 },
        { 607.0f, 455.0f, 5.0f, 0xff000000 },
    };

    if (++state->timer_0x08 < 300) {
        njDrawPolygon(box, 4, 0);
        njPrint(NJM_LOCATION(11, 26), "MAIN BD ID %s", state->mainId_0x0c);
        njPrint(NJM_LOCATION(11, 27), "ROM  BD ID %s", state->romId_0x1d);
    } else {
        state->mode_0x00 = 0;
        state->step_0x04 = 0;
        state->timer_0x08 = 0;
    }
}

/* Player 2's switches 0x100, 8, 8, 8, 4 in turn, each within 150 frames. */
STATIC void idCodeStep_8c02416c(IdCheckState *state) {
    int code[5] = { 0x100, 8, 8, 8, 4 };
    int step = state->step_0x04;

    if (++state->timer_0x08 > 150) {
        state->step_0x04 = 0;
        state->timer_0x08 = 0;
    }
    if (IoGetSwitches_8c024c7e(1, code[step] < 0xff ? ~code[step] & 0xff : ~code[step]) ||
        IoGetSwitches_8c024c7e(1, code[state->step_0x04] > 0xff ? 0xff : 0xff00)) {
        state->step_0x04 = 0;
        state->timer_0x08 = 0;
    } else if (IoGetSwitches_8c024c7e(1, code[state->step_0x04])) {
        if (state->step_0x04 == 4) {
            state->mode_0x00++;
            state->timer_0x08 = 0;
            nlaGetSerialID(state->mainId_0x0c, state->romId_0x1d);
        } else {
            state->step_0x04++;
        }
    }
}

STATIC void idCheckTask_8c024258(Task *task, void *state) {
    IdCheckState *check = state;

    init_idCheckSteps_8c0586a0[check->mode_0x00](check);
}

void IoInstallIdCheck_8c02426a(void) {
    Task *task;
    void *state;
    IdCheckState *check;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, idCheckTask_8c024258, &task, &state, sizeof(IdCheckState));
    check = state;
    check->mode_0x00 = 0;
    check->step_0x04 = 0;
    check->timer_0x08 = 0;
}

/* Each arm of the original starts with dead code (empty here): it still
 * shapes the code. */
void IoApplyVolume_8c024294(int scene) {
    CabinetVolumes *volumes = &var_settings_8c174164.volumes_0x28;

    switch (scene) {
    case 0:
    case 2:
        if (var_8c17433c->field_0x04 != 0) {
            if (0) {
            }
            SndSetMidiVol_8c0109f4(volumes->midi_0x00);
            SndSetAdxVol_8c010972(volumes->adx_0x01, 0);
            SndSetAdxVol_8c010972(volumes->adx2_0x02, 1);
        } else {
            if (0) {
            }
            SndSetMidiVol_8c0109f4(0);
            SndSetAdxVol_8c010972(0, 0);
            SndSetAdxVol_8c010972(0, 1);
        }
        break;
    case 1:
        if (var_8c17433c->field_0x04 != 1) {
            if (0) {
            }
            SndSetMidiVol_8c0109f4(volumes->midi_0x00);
            SndSetAdxVol_8c010972(volumes->adx_0x01, 0);
            SndSetAdxVol_8c010972(volumes->adx2_0x02, 1);
        }
        break;
    }
}

void IoVibStart_8c0242f4(int pattern) {
    int started;

    if (pattern <= 6 && pattern > 2) {
        if (var_settings_8c174164.operator_0x16c.motorType_0x05 != 3) {
            started = var_vibPlayer_8c174340.started_0x0c;
            if (started != 0) {
                if (pattern > var_vibPlayer_8c174340.pattern_0x00) {
                    var_vibPlayer_8c174340.pattern_0x00 = pattern;
                }
            } else if (started == 0) {
                IoVibReset_8c0243a2();
                var_vibPlayer_8c174340.pattern_0x00 = pattern;
            }
        }
    }
}

void IoVibStep_8c024332(void) {
    VibStep **patterns = init_vibPatterns_8c0588ac[var_settings_8c174164.operator_0x16c.motorType_0x05];
    VibStep *steps;

    if (var_vibPlayer_8c174340.pattern_0x00 != 6) {
        steps = patterns[var_vibPlayer_8c174340.pattern_0x00];
        if (var_vibPlayer_8c174340.frame_0x08++ == 0) {
            IoMotorSend_8c024554(steps[var_vibPlayer_8c174340.step_0x04].cmd_0x00);
            var_vibPlayer_8c174340.started_0x0c = 1;
        } else if (steps[var_vibPlayer_8c174340.step_0x04].frames_0x01 < var_vibPlayer_8c174340.frame_0x08) {
            var_vibPlayer_8c174340.step_0x04++;
            var_vibPlayer_8c174340.frame_0x08 = 0;
            if (steps[var_vibPlayer_8c174340.step_0x04].cmd_0x00 == 0) {
                IoVibReset_8c0243a2();
            }
        }
    }
}

void IoVibReset_8c0243a2(void) {
    var_vibPlayer_8c174340.pattern_0x00 = 6;
    var_vibPlayer_8c174340.step_0x04 = 0;
    var_vibPlayer_8c174340.frame_0x08 = 0;
    var_vibPlayer_8c174340.started_0x0c = 0;
}

/* 1 once done: the model letter, then the steering centre a nibble at a
   time, each sent while count is at most 5. */
STATIC int motorSetupStep_8c0243e0(MotorSetupState *state) {
    Uint8 models[3] = { 'D', 'G', 'J' };
    Uint8 model = models[var_settings_8c174164.operator_0x16c.motorType_0x05];
    AxisRange *steering;

    switch (state->step_0x00) {
    case 0:
        IoMotorSend_8c024554(0xfe);
        state->step_0x00++;
        break;
    case 1:
        IoMotorSend_8c024554(model);
        state->step_0x00++;
        if (++state->count_0x08 > 5) {
            state->count_0x08 = 0;
            state->step_0x00++;
        }
        break;
    case 2:
        IoMotorSend_8c024554(0xf6);
        state->step_0x00++;
        if (++state->count_0x08 > 5) {
            state->count_0x08 = 0;
            state->step_0x00++;
        }
        break;
    case 3:
        steering = &var_settings_8c174164.steering_0x1c;
        IoMotorSend_8c024554(((steering->center_0x02 & 0xf0) >> 4) - 0x30);
        state->step_0x00++;
        if (++state->count_0x08 > 5) {
            state->count_0x08 = 0;
            state->step_0x00++;
        }
        break;
    case 4:
        steering = &var_settings_8c174164.steering_0x1c;
        IoMotorSend_8c024554((steering->center_0x02 & 0xf) - 0x40);
        state->step_0x00++;
        if (++state->count_0x08 > 5) {
            state->count_0x08 = 0;
            state->step_0x00++;
        }
        break;
    case 5:
        if (++state->count_0x08 > 30) {
            TitleShowCourseSelect_8c02b7ba();
            return 1;
        }
        break;
    }
    return 0;
}

STATIC void motorSetupTask_8c0244f4(Task *task, void *state) {
    MotorSetupState *setup = state;

    if (motorSetupStep_8c0243e0(setup)) {
        TaskUninstall_8c014b66(task);
    }
}

void IoInstallMotorSetup_8c024514(void) {
    Task *task;
    void *state;
    MotorSetupState *setup;

    if (var_settings_8c174164.operator_0x16c.motorType_0x05 == 3) {
        TitleShowCourseSelect_8c02b7ba();
        return;
    }
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, motorSetupTask_8c0244f4, &task, &state, sizeof(MotorSetupState));
    setup = state;
    setup->step_0x00 = 0;
    setup->count_0x08 = 0;
}

void IoMotorSend_8c024554(Sint8 cmd) {
    var_outputs_8c174160.motorCmd_0x01 = cmd;
    var_outputs_8c174160.pending_0x02 = 1;
}

void IoSetLamps_8c024560(int bits, int mode) {
    switch (mode) {
    case 0:
        var_outputs_8c174160.lamps_0x00 |= bits;
        break;
    case 1:
        var_outputs_8c174160.lamps_0x00 &= bits;
        break;
    }
}

/* Queues the general purpose output command (0x32) on the last board: the
   lamps, then the motor command bit-reversed and inverted. */
void IoSendOutputs_8c0245a0(void) {
    int node = nlaJAMMANodes;
    int len = nlaJAMMAAddCommandBytes[node];

    /* (int): SHC folds a bare len + k into the store's displacement; the
       original adds each index on its own. */
    nlaJAMMAAddCommand[node][len] = 0x32;
    nlaJAMMAAddCommand[node][(int)(len + 2)] = var_outputs_8c174160.lamps_0x00;
    nlaJAMMAAddCommand[node][(int)(len + 1)] = 3;
    nlaJAMMAAddCommand[node][(int)(len + 3)] = ~((REVERSE_BITS(var_outputs_8c174160.motorCmd_0x01) & 0xc0) >> 6);
    nlaJAMMAAddCommand[node][(int)(len + 4)] = ~(REVERSE_BITS(var_outputs_8c174160.motorCmd_0x01) << 2);
    nlaJAMMAAddCommandBytes[node] += 5;
    var_outputs_8c174160.motorCmd_0x01 = 0xf7;
    var_outputs_8c174160.pending_0x02 = 0;
    var_outputs_8c174160.lamps_0x00 = 0;
}

STATIC void resetOutputs_8c0246b0(void) {
    var_outputs_8c174160.lamps_0x00 = 0;
    var_outputs_8c174160.motorCmd_0x01 = 0xff;
    var_outputs_8c174160.pending_0x02 = 0;
    var_outputs_8c174160.field_0x03 = 0;
}

void IoSetRankName_8c0246c2(int table, int index, Uint8 *name) {
    CabinetRankEntry *entries = var_settings_8c174164.rankings_0x2c[table];

    entries[index].name_0x01[0] = name[0];
    entries[index].name_0x01[1] = name[1];
    entries[index].name_0x01[2] = name[2];
}

void IoSubtractTally_8c0246ea(int delta) {
    var_tally_8c174350 -= delta;
}

STATIC int compareStage_8c0246f4(int *keys) {
    int runStage = keys[1];
    int stage = keys[0];

    if (runStage > stage) {
        return 1;
    }
    if (runStage < stage) {
        return 0;
    }
    return init_compares_8c0588b8[1](keys);
}

/* Lower is better. */
STATIC int compareScore_8c024714(int *keys) {
    int runScore = keys[3];
    int score = keys[2];

    if (runScore < score) {
        return 1;
    }
    if (runScore > score) {
        return 0;
    }
    return init_compares_8c0588b8[2](keys);
}

STATIC int compareTime_8c024758(int *keys) {
    int runTime = keys[5];
    int time = keys[4];

    if (runTime > time) {
        return 1;
    }
    if (runTime < time) {
        return 0;
    }
    return 1;
}

int IoRankInsert_8c02476e(int table, int stage) {
    /* An entry's and the run's stage, score and time, in pairs. 6-9 unused. */
    int keys[10];
    int time = nlaGetTotalTime();
    CabinetRankEntry *entries = var_settings_8c174164.rankings_0x2c[table];
    int i;
    int j;

    time -= var_playStart_8c174354;
    for (i = 0; i < 10; i++) {
        keys[0] = entries[i].stage_0x04;
        keys[1] = stage;
        keys[2] = entries[i].score_0x08;
        keys[3] = var_tally_8c174350;
        keys[4] = entries[i].time_0x0c;
        keys[5] = time;
        if (init_compares_8c0588b8[0](keys)) {
            /* (int): as in IoSendOutputs, the original adds j + 1 and j + 2 on
               their own. */
            for (j = 8; j >= i; j--) {
                entries[(int)(j + 1)].name_0x01[0] = entries[j].name_0x01[0];
                entries[(int)(j + 1)].name_0x01[1] = entries[j].name_0x01[1];
                entries[(int)(j + 1)].name_0x01[2] = entries[j].name_0x01[2];
                entries[(int)(j + 1)].stage_0x04 = entries[j].stage_0x04;
                entries[(int)(j + 1)].score_0x08 = entries[j].score_0x08;
                entries[(int)(j + 1)].time_0x0c = entries[j].time_0x0c;
            }
            entries[i].stage_0x04 = keys[1];
            entries[i].score_0x08 = keys[3];
            entries[i].time_0x0c = keys[5];
            for (j = 0; j < 9; j++) {
                if (entries[j].stage_0x04 == entries[(int)(j + 1)].stage_0x04 &&
                    entries[j].score_0x08 == entries[(int)(j + 1)].score_0x08 &&
                    entries[j].time_0x0c == entries[(int)(j + 1)].time_0x0c) {
                    entries[(int)(j + 1)].rank_0x00 = entries[j].rank_0x00;
                } else {
                    entries[(int)(j + 1)].rank_0x00 = (int)(j + 2);
                }
            }
            return i;
        }
    }
    return -1;
}

void IoRecordPlay_8c0248d8(int mode) {
    CabinetPlayTimes *times = &var_settings_8c174164.times_0x10;
    CabinetPlayCounts *counts = &var_settings_8c174164.counts_0x08;
    Uint32 time;
    Uint32 next;
    SYS_RTC_DATE date;

    syRtcGetDate(&date);
    syRtcDateToCount(&date, &time);
    time -= var_playStart_8c174354;
    next = times->total_0x00 + time;
    if (next < times->total_0x00) {
        times->total_0x00 = 0xffffffff;
    } else {
        times->total_0x00 += time;
    }
    if (time < times->min_0x04 || times->min_0x04 == 0) {
        times->min_0x04 = time;
    }
    if (time > times->max_0x08) {
        times->max_0x08 = time;
    }
    next = counts->plays_0x00 + 1;
    if (next < counts->plays_0x00) {
        counts->plays_0x00 = 0xffffffff;
    } else {
        counts->plays_0x00 = next;
    }
    if (mode == 1) {
        next = counts->field_0x04 + 1;
        if (next < counts->field_0x04) {
            counts->field_0x04 = 0xffffffff;
        } else {
            counts->field_0x04++;
        }
    }
    nlaUpdateUserBackup();
}

void IoStartPlay_8c024976(void) {
    SYS_RTC_DATE date;

    syRtcGetDate(&date);
    syRtcDateToCount(&date, &var_playStart_8c174354);
    var_tally_8c174350 = 0;
}

void IoMarkWarningShown_8c024996(void) {
    var_settings_8c174164.warningShown_0x04 = 1;
    nlaUpdateUserBackup();
}

int IoShouldShowWarning_8c0249a0(void) {
    if (var_settings_8c174164.warningShown_0x04 == 0) {
        return 1;
    }
    return 0;
}

Sint16 IoGetLateDrain_8c0249ac(void) {
    return var_settings_8c174164.operator_0x16c.lateDrain_0x06;
}

Sint8 IoGetMotorType_8c0249b2(void) {
    return var_settings_8c174164.operator_0x16c.motorType_0x05;
}

int IoGetSegmentRefund_8c0249b8(void) {
    return var_settings_8c174164.operator_0x16c.segmentRefund_0x04;
}

OperatorSettings IoGetOperatorSettings_8c0249be(void) {
    return var_settings_8c174164.operator_0x16c;
}

CabinetRankEntry *IoGetRanking_8c0249d0(int table) {
    return var_settings_8c174164.rankings_0x2c[table];
}

AxisRange IoGetAxisRange_8c0249e4(int axis) {
    switch (axis) {
    case 0:
        return var_settings_8c174164.steering_0x1c;
    case 1:
        return var_settings_8c174164.accel_0x20;
    case 2:
        return var_settings_8c174164.brake_0x24;
    }
}

STATIC void defaultSettings_8c024a68(CabinetSettings *settings) {
    AxisRange *steering;
    AxisRange *accel;
    AxisRange *brake;

    memset(settings, 0, sizeof(CabinetSettings));
    steering = &settings->steering_0x1c;
    accel = &settings->accel_0x20;
    brake = &settings->brake_0x24;
    var_settings_8c174164.magic_0x00 = 0x01010102;
    var_settings_8c174164.warningShown_0x04 = 0;
    steering->min_0x01 = 0;
    steering->max_0x00 = 0xff;
    steering->center_0x02 = 127;
    accel->min_0x01 = 0;
    accel->max_0x00 = 0xff;
    brake->min_0x01 = 0;
    brake->max_0x00 = 0xff;
    var_settings_8c174164.volumes_0x28.adx_0x01 = 9;
    var_settings_8c174164.volumes_0x28.midi_0x00 = 9;
    var_settings_8c174164.volumes_0x28.adx2_0x02 = 9;
    var_settings_8c174164.operator_0x16c.schedule_0x00 = 1;
    var_settings_8c174164.operator_0x16c.segmentRefund_0x04 = 15;
    var_settings_8c174164.operator_0x16c.motorType_0x05 = 1;
    var_settings_8c174164.operator_0x16c.lateDrain_0x06 = 3;
    njMemCopy(settings->rankings_0x2c[0], init_defaultRanking0_8c0588c4, sizeof(init_defaultRanking0_8c0588c4));
    njMemCopy(settings->rankings_0x2c[1], init_defaultRanking1_8c058964, sizeof(init_defaultRanking1_8c058964));
}

/* 0 if the backup was unreadable and is defaulted. */
STATIC int loadSettings_8c024aee(void) {
    int result;

    nlaCheckUserBackupArea();
    result = nlaInitUserBackup(sizeof(CabinetSettings), &var_settings_8c174164);
    if (result == 3 || var_settings_8c174164.magic_0x00 != 0x01010102) {
        defaultSettings_8c024a68(&var_settings_8c174164);
        nlaUpdateUserBackup();
        return 0;
    }
    nlaGetTestModeCount();
    if (nlaGetTestModeCount() == 0) {
        var_settings_8c174164.warningShown_0x04 = 0;
        nlaUpdateUserBackup();
    }
    return 1;
}

STATIC int coinInserted_8c024b44(void) {
    int coin = nlaGetCreditSound();

    if (coin == 1 || coin == 2) {
        return 1;
    }
    return 0;
}

void IoUpdateCredits_8c024ba0(void) {
    nlaGetCreditData(&var_creditInfo_8c1d8d20);
    if (var_creditInfo_8c1d8d20.coinFlag_0x40 == 1) {
        return;
    }
    if (coinInserted_8c024b44()) {
        sdMidiSetVol(var_midiHandles_8c0fcd28[0], 0, 0);
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 24, 0);
    }
    if ((var_systemSwitches_8c173d5e & 0x40) && var_creditInfo_8c1d8d20.player_0x00[0].credit_0x00 <= 9) {
        sdMidiSetVol(var_midiHandles_8c0fcd28[0], 0, 0);
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 24, 0);
    }
}

int IoGetSteering_8c024c14(void) {
    return IoGetAxis_8c024c26(0) - var_settings_8c174164.steering_0x1c.center_0x02;
}

int IoGetAxis_8c024c26(int axis) {
    int raw = var_analogs_8c173f60[axis] >> 8;
    int min;
    int max;
    int range;

    switch (axis) {
    case 1:
        min = var_settings_8c174164.accel_0x20.min_0x01;
        max = var_settings_8c174164.accel_0x20.max_0x00;
        if ((range = max - min) <= 0) {
            range = 1;
        }
        return (raw - min) * (0xff / range);
    case 2:
        min = var_settings_8c174164.brake_0x24.min_0x01;
        max = var_settings_8c174164.brake_0x24.max_0x00;
        if ((range = max - min) <= 0) {
            range = 1;
        }
        return (raw - min) * (0xff / range);
    }
    return raw;
}

int IoGetSwitches_8c024c7e(int edge, int mask) {
    int player = 0;

    if ((Uint32)mask > 0xff) {
        mask = (Uint32)mask >> 8;
        player = 1;
    }
    switch (edge) {
    case 0:
        return var_switches_8c173d4e[player].held_0x00 & mask;
    case 1:
        return var_switches_8c173d4e[player].pressed_0x04 & mask;
    }
    return 0;
}

/* From the switch (0x20) and analog (0x22) reports of board 1, or 0 if none. */
STATIC void readReplies_8c024ce6(void) {
    int node = nlaJAMMANodes ? 1 : 0;
    JvsBoard *board = &nlaJAMMAInfo[node];
    int bytes = board->switchInfo_0x94[2];
    int players = board->switchInfo_0x94[0];
    int analogs = board->analogs_0x98;
    Sint8 *reply;
    int i;
    int j;
    int offset;

    /* As nlajamma.c reads a reply: the row, then its offset added. */
    reply = (Sint8 *)nlaJAMMAInput[node];
    offset = nlaJAMMAAcknowledgeIndex[node][0x20];
    reply += offset;
    if (*reply == 1) {
        reply++;
        var_systemSwitches_8c173d5e = *reply++;
        for (i = 0; i < players; i++) {
            for (j = 0; j < bytes; j++) {
                var_switchBytes_8c173d2e[i][j] = *reply++;
            }
        }
    }
    if (analogs >= 1) {
        reply = (Sint8 *)nlaJAMMAInput[node];
        offset = nlaJAMMAAcknowledgeIndex[node][0x22];
        reply += offset;
        if (*reply == 1) {
            reply++;
            for (i = 0; i < analogs; i++) {
                var_analogs_8c173f60[i] = (*reply++ << 8) + *reply++;
            }
        }
    }
}

void IoReadSwitches_8c024dd4(void) {
    CabinetSwitches *switches;
    int i;

    readReplies_8c024ce6();
    switches = var_switches_8c173d4e;
    for (i = 0; i < 2; i++, switches++) {
        switches->prev_0x02 = switches->held_0x00;
        switches->held_0x00 = (var_switchBytes_8c173d2e[i][1] << 8) | var_switchBytes_8c173d2e[i][0];
        switches->pressed_0x04 = ~switches->prev_0x02 & switches->held_0x00;
        switches->released_0x06 = ~switches->held_0x00 & switches->prev_0x02;
    }
    if (!(nlaInput6149[5] & 0x10) || (var_systemSwitches_8c173d5e & 0x80)) {
        SbExitSystem_8c014a24();
        njWaitVSync();
        njWaitVSync();
        nlaJumpTestMode();
    }
}

void IoStart_8c024e4c(void) {
    nlaInitSystem();
    nlaJAMMAInit();
    nlaJAMMACreditInit();
    showIoError_8c023d9c(checkBoard_8c023f1a());
    readReplies_8c024ce6();
    memset(&var_creditInfo_8c1d8d20, 0, sizeof(CreditInfo));
    var_8c17433c = nlaGetSystemFlag();
    loadSettings_8c024aee();
    resetOutputs_8c0246b0();
    motorLinkReset_8c023d42();
}

void IoInit_8c024e8e(void) {
    FUN_8c0487f8();
    memset(&var_settings_8c174164, 0, sizeof(CabinetSettings));
}
#endif
