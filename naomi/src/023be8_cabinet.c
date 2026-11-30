/* @unit Cabinet */
/* 8c023be8: NAOMI-only. */
#include <shinobi.h>
#include "includes.h"
#include "0100bc_sound.h"
#include "012324_input.h"
#include "0149b0_sbinit.h"
#include "014a9c_tasks.h"
#include "1ba1c8_globals.h"
#include "023be8_cabinet.h"
#include "028ce4_title.h"
#include "0475c4.h"
#include "049b60_coin.h"
#include "049d8c_jvs.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

#define REVERSE_BITS(x)                                                                            \
    (((x & 0x80) >> 7) + ((x & 0x40) >> 5) + ((x & 0x20) >> 3) + ((x & 0x10) >> 1) + ((x & 8) << 1) + \
     ((x & 4) << 3) + ((x & 2) << 5) + ((x & 1) << 7))

/* ====================
 * Type Declarations
 * ====================
 */

/* A file in the cart: CabinetLoadMacFiles' offset and size. */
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

/* An entry's rank keys against the run's, in comparison order. */
typedef struct {
    int stage_0x00;
    int runStage_0x04;
    int score_0x08;
    int runScore_0x0c;
    int time_0x10;
    int runTime_0x14;
} RankKeys;

/* ====================
 * Non-initialized Globals
 * ====================
 */

Uint8 var_8c173d2c[2];
Uint8 var_switchBytes_8c173d2e[2][16];
CabinetSwitches var_switches_8c173d4e[2];
Uint8 var_systemSwitches_8c173d5e[0x202];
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

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void motorPhaseStart_8c023be8(MotorLink *link, Uint8 status);
STATIC void motorPhaseSync_8c023c26(MotorLink *link, Uint8 status);
STATIC void motorPhaseAwaitReset_8c023c5e(MotorLink *link, Uint8 status);
STATIC void motorPhaseReset_8c023c88(MotorLink *link, Uint8 status);
STATIC void motorHandshake_8c023ca0(void);
STATIC void motorLinkReset_8c023d42(void);
STATIC void showIoError_8c023d9c(int error);
STATIC void idShowStep_8c024110(IdCheckState *state);
STATIC void idCodeStep_8c02416c(IdCheckState *state);
STATIC int compareStage_8c0246f4(RankKeys *keys);
STATIC int compareScore_8c024714(RankKeys *keys);
STATIC int compareTime_8c024758(RankKeys *keys);

/* ====================
 * Initialized Globals
 * ====================
 */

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

/* A run's rank keys: each entry's, then the run's. */
STATIC int (*init_compareFirst_8c0588b8)(RankKeys *keys) = compareStage_8c0246f4;
STATIC int (*init_compareSecond_8c0588bc)(RankKeys *keys) = compareScore_8c024714;
STATIC int (*init_compareThird_8c0588c0)(RankKeys *keys) = compareTime_8c024758;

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

/* ====================
 * Functions
 * ====================
 */

STATIC void motorPhaseStart_8c023be8(MotorLink *link, Uint8 status) {
    if (++link->retries_0x0a < 30) {
        if (status == 0x3f) {
            motorLinkReset_8c023d42();
            link->ready_0x00 = 1;
        } else {
            CabinetMotorSend_8c024554(0x3f);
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
            CabinetMotorSend_8c024554(0x3f);
        } else {
            CabinetMotorSend_8c024554(0xf0);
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
        CabinetMotorSend_8c024554(0xf1);
    }
}

STATIC void motorPhaseReset_8c023c88(MotorLink *link, Uint8 status) {
    CabinetMotorSend_8c024554(0xf1);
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

void CabinetMotorUpdate_8c023d34(void) {
    init_motorModes_8c0585d8[var_motorLink_8c1742d8.ready_0x00]();
}

STATIC void motorLinkReset_8c023d42(void) {
    var_motorLink_8c1742d8.ready_0x00 = 0;
    var_motorLink_8c1742d8.phase_0x04 = 0;
    var_motorLink_8c1742d8.status_0x08 = 0;
    var_motorLink_8c1742d8.retries_0x0a = 0;
}

void CabinetCheckLink_8c023d52(void) {
    int node = var_boardCount_8c253600;
    int i;
    int errors;

    if (++var_linkCheckTimer_8c1742e4 > 1800) {
        var_linkCheckTimer_8c1742e4 = 0;
        errors = 0;
        for (i = 0; i < 8; i++) {
            if (var_statusErrors_8c2604e4[node][i] > 360) {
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
    int node = var_boardCount_8c253600;
    Uint8 *system;
    int frame;

    if (error == 0) {
        return;
    }
    njPrintSize(16);
    system = &var_8c252661;
    for (frame = 0;; frame++) {
        njWaitVSync();
        FUN_8c0493ca();
        if (!(*system & 0x10)) {
            SbExitSystem_8c014a24();
            njWaitVSync();
            njWaitVSync();
            FUN_8c048076();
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
            njPrint(NJM_LOCATION(0, 8), "PLAYERS       %d", var_boards_8c253608[node].players_0x94);
            njPrint(NJM_LOCATION(0, 9), "   BITS       %d", var_boards_8c253608[node].switches_0x95);
            njPrint(NJM_LOCATION(0, 10), "   BYTES      %d", var_boards_8c253608[node].switchBytes_0x96);
            njPrint(NJM_LOCATION(0, 11), "COIN CHUTES   %d", var_boards_8c253608[node].coinSlots_0x97);
            njPrint(NJM_LOCATION(0, 12), "A/D CHANNELS  %d", var_boards_8c253608[node].analogs_0x98);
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
    int node = var_boardCount_8c253600;
    JvsBoard *board;
    Uint8 *switches;

    if (node == 0) {
        return 1;
    }
    JvsSetPollBoard_8c04a504(1);
    board = &var_boards_8c253608[node];
    /* the switch feature: players, then switches per player */
    switches = &board->players_0x94;
    if (switches[0] < 2 || switches[1] < 12 || board->analogs_0x98 < 3 || board->coinSlots_0x97 < 1) {
        return 2;
    }
    return 0;
}

void CabinetReleaseTexture_8c023f7e(CabinetTexture *tex) {
    njReleaseTexture(&tex->list_0x38);
}

void CabinetLoadTexture_8c023fd4(void *data, CabinetTexture *tex, Uint32 globalIndex) {
    njSetTextureInfo(&tex->info_0x00, data, 0x102, 256, 256);
    njSetTextureName(&tex->name_0x2c, &tex->info_0x00, globalIndex, 0x40800000);
    njLoadTexture(&tex->list_0x38);
    syFree(data);
}

void CabinetLoadMacFiles_8c024012(void) {
    int i;

    for (i = 0; i < 10; i++) {
        if (var_macFiles_8c1742e8.file_0x00[i] == -1) {
            break;
        }
        if (var_macFiles_8c1742e8.file_0x00[i] > 24) {
            continue;
        }
        *var_macFiles_8c1742e8.dst_0x28[i] = syMalloc(init_macFiles_8c0585e0[var_macFiles_8c1742e8.file_0x00[i]].size_0x04);
        FUN_8c04826e(init_macFiles_8c0585e0[var_macFiles_8c1742e8.file_0x00[i]].offset_0x00, *var_macFiles_8c1742e8.dst_0x28[i],
                     init_macFiles_8c0585e0[var_macFiles_8c1742e8.file_0x00[i]].size_0x04);
    }
    CabinetClearMacFiles_8c0240c8();
}

void CabinetQueueMacFile_8c0240a0(int file, void **dst) {
    if (var_macFiles_8c1742e8.count_0x50 >= 10) {
        return;
    }
    var_macFiles_8c1742e8.file_0x00[var_macFiles_8c1742e8.count_0x50] = file;
    var_macFiles_8c1742e8.dst_0x28[var_macFiles_8c1742e8.count_0x50] = dst;
    var_macFiles_8c1742e8.count_0x50++;
}

void CabinetClearMacFiles_8c0240c8(void) {
    int *file;
    int i;

    var_macFiles_8c1742e8.count_0x50 = 0;
    file = var_macFiles_8c1742e8.file_0x00;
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
    if (CabinetGetSwitches_8c024c7e(1, code[step] < 0xff ? ~code[step] & 0xff : ~code[step]) ||
        CabinetGetSwitches_8c024c7e(1, code[state->step_0x04] > 0xff ? 0xff : 0xff00)) {
        state->step_0x04 = 0;
        state->timer_0x08 = 0;
    } else if (CabinetGetSwitches_8c024c7e(1, code[state->step_0x04])) {
        if (state->step_0x04 == 4) {
            state->mode_0x00++;
            state->timer_0x08 = 0;
            FUN_8c0480d6(state->mainId_0x0c, state->romId_0x1d);
        } else {
            state->step_0x04++;
        }
    }
}

STATIC void idCheckTask_8c024258(Task *task, void *state) {
    IdCheckState *check = state;

    init_idCheckSteps_8c0586a0[check->mode_0x00](check);
}

void CabinetInstallIdCheck_8c02426a(void) {
    Task *task;
    void *state;
    IdCheckState *check;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, idCheckTask_8c024258, &task, &state, sizeof(IdCheckState));
    check = state;
    check->mode_0x00 = 0;
    check->step_0x04 = 0;
    check->timer_0x08 = 0;
}

void CabinetApplyVolume_8c024294(Uint32 scene) {
    CabinetVolumes *volumes = &var_settings_8c174164.volumes_0x28;

    switch (scene) {
    case 0:
    case 2:
        if (var_8c17433c->field_0x04 != 0) {
            SndSetMidiVol_8c0109f4(volumes->midi_0x00);
            SndSetAdxVol_8c010972(volumes->adx_0x01, 0);
            SndSetAdxVol_8c010972(volumes->adx2_0x02, 1);
        } else {
            SndSetMidiVol_8c0109f4(0);
            SndSetAdxVol_8c010972(0, 0);
            SndSetAdxVol_8c010972(0, 1);
        }
        break;
    case 1:
        if (var_8c17433c->field_0x04 != 1) {
            SndSetMidiVol_8c0109f4(volumes->midi_0x00);
            SndSetAdxVol_8c010972(volumes->adx_0x01, 0);
            SndSetAdxVol_8c010972(volumes->adx2_0x02, 1);
        }
        break;
    }
}

void CabinetVibStart_8c0242f4(int pattern) {
    int started;

    if (pattern <= 6 && pattern > 2 && var_settings_8c174164.operator_0x16c.motorType_0x05 != 3) {
        started = var_vibPlayer_8c174340.started_0x0c;
        if (started != 0) {
            if (pattern > var_vibPlayer_8c174340.pattern_0x00) {
                var_vibPlayer_8c174340.pattern_0x00 = pattern;
            }
        } else if (started == 0) {
            CabinetVibReset_8c0243a2();
            var_vibPlayer_8c174340.pattern_0x00 = pattern;
        }
    }
}

void CabinetVibStep_8c024332(void) {
    VibStep **patterns = init_vibPatterns_8c0588ac[var_settings_8c174164.operator_0x16c.motorType_0x05];
    VibStep *steps;

    if (var_vibPlayer_8c174340.pattern_0x00 == 6) {
        return;
    }
    steps = patterns[var_vibPlayer_8c174340.pattern_0x00];
    if (var_vibPlayer_8c174340.frame_0x08++ == 0) {
        CabinetMotorSend_8c024554(steps[var_vibPlayer_8c174340.step_0x04].cmd_0x00);
        var_vibPlayer_8c174340.started_0x0c = 1;
    } else if (steps[var_vibPlayer_8c174340.step_0x04].frames_0x01 < var_vibPlayer_8c174340.frame_0x08) {
        var_vibPlayer_8c174340.step_0x04++;
        var_vibPlayer_8c174340.frame_0x08 = 0;
        if (steps[var_vibPlayer_8c174340.step_0x04].cmd_0x00 == 0) {
            CabinetVibReset_8c0243a2();
        }
    }
}

void CabinetVibReset_8c0243a2(void) {
    var_vibPlayer_8c174340.pattern_0x00 = 6;
    var_vibPlayer_8c174340.step_0x04 = 0;
    var_vibPlayer_8c174340.frame_0x08 = 0;
    var_vibPlayer_8c174340.started_0x0c = 0;
}

/* 1 once done: the model letter, then the steering centre a nibble at a
   time, each sent while count is at most 5. */
STATIC int motorSetupStep_8c0243e0(MotorSetupState *state) {
    char models[3] = { 'D', 'G', 'J' };
    char model = models[var_settings_8c174164.operator_0x16c.motorType_0x05];

    switch (state->step_0x00) {
    case 0:
        CabinetMotorSend_8c024554(0xfe);
        state->step_0x00++;
        break;
    case 1:
        CabinetMotorSend_8c024554(model);
        state->step_0x00++;
        if (++state->count_0x08 > 5) {
            state->count_0x08 = 0;
            state->step_0x00++;
        }
        break;
    case 2:
        CabinetMotorSend_8c024554(0xf6);
        state->step_0x00++;
        if (++state->count_0x08 > 5) {
            state->count_0x08 = 0;
            state->step_0x00++;
        }
        break;
    case 3:
        CabinetMotorSend_8c024554(((var_settings_8c174164.steering_0x1c.center_0x02 & 0xf0) >> 4) - 0x30);
        state->step_0x00++;
        if (++state->count_0x08 > 5) {
            state->count_0x08 = 0;
            state->step_0x00++;
        }
        break;
    case 4:
        CabinetMotorSend_8c024554((var_settings_8c174164.steering_0x1c.center_0x02 & 0xf) - 0x40);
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

void CabinetInstallMotorSetup_8c024514(void) {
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

void CabinetMotorSend_8c024554(Sint8 cmd) {
    var_outputs_8c174160.motorCmd_0x01 = cmd;
    var_outputs_8c174160.pending_0x02 = 1;
}

void CabinetSetLamps_8c024560(int bits, int mode) {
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
void CabinetSendOutputs_8c0245a0(void) {
    int node = var_boardCount_8c253600;
    int len = var_queuedLen_8c261100[node];

    var_queued_8c26117c[node][len] = 0x32;
    var_queued_8c26117c[node][len + 2] = var_outputs_8c174160.lamps_0x00;
    var_queued_8c26117c[node][len + 1] = 3;
    var_queued_8c26117c[node][len + 3] = ~((REVERSE_BITS(var_outputs_8c174160.motorCmd_0x01) & 0xc0) >> 6);
    var_queued_8c26117c[node][len + 4] = ~(REVERSE_BITS(var_outputs_8c174160.motorCmd_0x01) << 2);
    var_queuedLen_8c261100[node] += 5;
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

void CabinetSetRankName_8c0246c2(int table, int index, Uint8 *name) {
    CabinetRankEntry *entries = var_settings_8c174164.rankings_0x2c[table];

    entries[index].name_0x01[0] = name[0];
    entries[index].name_0x01[1] = name[1];
    entries[index].name_0x01[2] = name[2];
}

void CabinetSubtractTally_8c0246ea(int delta) {
    var_tally_8c174350 -= delta;
}

STATIC int compareStage_8c0246f4(RankKeys *keys) {
    int runStage = keys->runStage_0x04;
    int stage = keys->stage_0x00;

    if (runStage > stage) {
        return 1;
    }
    if (runStage < stage) {
        return 0;
    }
    return init_compareSecond_8c0588bc(keys);
}

/* Lower is better. */
STATIC int compareScore_8c024714(RankKeys *keys) {
    int score = keys->score_0x08;
    int runScore = keys->runScore_0x0c;

    if (runScore < score) {
        return 1;
    }
    if (runScore > score) {
        return 0;
    }
    return (*init_compareThird_8c0588c0)(keys);
}

STATIC int compareTime_8c024758(RankKeys *keys) {
    int runTime = keys->runTime_0x14;
    int time = keys->time_0x10;

    if (runTime > time) {
        return 1;
    }
    if (runTime < time) {
        return 0;
    }
    return 1;
}

int CabinetRankInsert_8c02476e(int table, int stage) {
    RankKeys keys;
    int now = FUN_8c048f4c();
    CabinetRankEntry *entries = var_settings_8c174164.rankings_0x2c[table];
    int time = now - var_playStart_8c174354;
    CabinetRankEntry *entry;
    int i;
    int j;

    for (i = 0; i < 10; i++) {
        entry = &entries[i];
        keys.stage_0x00 = entry->stage_0x04;
        keys.runStage_0x04 = stage;
        keys.score_0x08 = entry->score_0x08;
        keys.runScore_0x0c = var_tally_8c174350;
        keys.time_0x10 = entry->time_0x0c;
        keys.runTime_0x14 = time;
        if ((*init_compareFirst_8c0588b8)(&keys)) {
            for (j = 8; j >= i; j--) {
                entries[j + 1].name_0x01[0] = entries[j].name_0x01[0];
                entries[j + 1].name_0x01[1] = entries[j].name_0x01[1];
                entries[j + 1].name_0x01[2] = entries[j].name_0x01[2];
                entries[j + 1].stage_0x04 = entries[j].stage_0x04;
                entries[j + 1].score_0x08 = entries[j].score_0x08;
                entries[j + 1].time_0x0c = entries[j].time_0x0c;
            }
            entry->stage_0x04 = keys.runStage_0x04;
            entry->score_0x08 = keys.runScore_0x0c;
            entry->time_0x0c = keys.runTime_0x14;
            for (j = 0; j < 9; j++) {
                if (entries[j].stage_0x04 == entries[j + 1].stage_0x04 &&
                    entries[j].score_0x08 == entries[j + 1].score_0x08 &&
                    entries[j].time_0x0c == entries[j + 1].time_0x0c) {
                    entries[j + 1].rank_0x00 = entries[j].rank_0x00;
                } else {
                    entries[j + 1].rank_0x00 = j + 2;
                }
            }
            return i;
        }
    }
    return -1;
}

void CabinetRecordPlay_8c0248d8(int mode) {
    CabinetPlayTimes *times = &var_settings_8c174164.times_0x10;
    CabinetPlayCounts *counts = &var_settings_8c174164.counts_0x08;
    Uint32 time;
    SYS_RTC_DATE date;

    syRtcGetDate(&date);
    syRtcDateToCount(&date, &time);
    time -= var_playStart_8c174354;
    if (times->total_0x00 + time < times->total_0x00) {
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
    if (counts->plays_0x00 + 1 < counts->plays_0x00) {
        counts->plays_0x00 = 0xffffffff;
    } else {
        counts->plays_0x00 = counts->plays_0x00 + 1;
    }
    if (mode == 1) {
        if (counts->field_0x04 + 1 < counts->field_0x04) {
            counts->field_0x04 = 0xffffffff;
        } else {
            counts->field_0x04++;
        }
    }
    FUN_8c04984e();
}

void CabinetStartPlay_8c024976(void) {
    SYS_RTC_DATE date;

    syRtcGetDate(&date);
    syRtcDateToCount(&date, &var_playStart_8c174354);
    var_tally_8c174350 = 0;
}

void CabinetMarkWarningShown_8c024996(void) {
    var_settings_8c174164.warningShown_0x04 = 1;
    FUN_8c04984e();
}

int CabinetShouldShowWarning_8c0249a0(void) {
    if (var_settings_8c174164.warningShown_0x04 == 0) {
        return 1;
    }
    return 0;
}

Sint16 CabinetGetLateDrain_8c0249ac(void) {
    return var_settings_8c174164.operator_0x16c.lateDrain_0x06;
}

Sint8 CabinetGetMotorType_8c0249b2(void) {
    return var_settings_8c174164.operator_0x16c.motorType_0x05;
}

int CabinetGetSegmentRefund_8c0249b8(void) {
    return var_settings_8c174164.operator_0x16c.segmentRefund_0x04;
}

OperatorSettings CabinetGetOperatorSettings_8c0249be(void) {
    return var_settings_8c174164.operator_0x16c;
}

CabinetRankEntry *CabinetGetRanking_8c0249d0(int table) {
    return var_settings_8c174164.rankings_0x2c[table];
}

AxisRange CabinetGetAxisRange_8c0249e4(int axis) {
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
    var_settings_8c174164.magic_0x00 = 0x01010102;
    var_settings_8c174164.warningShown_0x04 = 0;
    steering = &settings->steering_0x1c;
    accel = &settings->accel_0x20;
    brake = &settings->brake_0x24;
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

    FUN_8c049870();
    result = FUN_8c049830(sizeof(CabinetSettings), &var_settings_8c174164);
    if (result == 3 || var_settings_8c174164.magic_0x00 != 0x01010102) {
        defaultSettings_8c024a68(&var_settings_8c174164);
        FUN_8c04984e();
        return 0;
    }
    FUN_8c04801c();
    if (FUN_8c04801c() == 0) {
        var_settings_8c174164.warningShown_0x04 = 0;
        FUN_8c04984e();
    }
    return 1;
}

STATIC int coinInserted_8c024b44(void) {
    int coin = FUN_8c049988();

    if (coin == 1 || coin == 2) {
        return 1;
    }
    return 0;
}

void CabinetUpdateCredits_8c024ba0(void) {
    FUN_8c04988c(var_8c1d8d20);
    if (var_8c1d8d60.freePlay_0x00 == 1) {
        return;
    }
    if (coinInserted_8c024b44()) {
        sdMidiSetVol(var_midiHandles_8c0fcd28[0], 0, 0);
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 24, 0);
    }
    if ((var_systemSwitches_8c173d5e[0] & 0x40) && (Uint32)var_8c1d8d20[0] <= 9) {
        sdMidiSetVol(var_midiHandles_8c0fcd28[0], 0, 0);
        sdMidiPlay(var_midiHandles_8c0fcd28[0], 1, 24, 0);
    }
}

int CabinetGetSteering_8c024c14(void) {
    return CabinetGetAxis_8c024c26(0) - var_settings_8c174164.steering_0x1c.center_0x02;
}

int CabinetGetAxis_8c024c26(int axis) {
    int raw = var_analogs_8c173f60[axis] >> 8;
    int min;
    int max;
    int range;

    switch (axis) {
    case 1:
        min = var_settings_8c174164.accel_0x20.min_0x01;
        max = var_settings_8c174164.accel_0x20.max_0x00;
        range = max - min;
        if (range <= 0) {
            range = 1;
        }
        return (raw - min) * (0xff / range);
    case 2:
        min = var_settings_8c174164.brake_0x24.min_0x01;
        max = var_settings_8c174164.brake_0x24.max_0x00;
        range = max - min;
        if (range <= 0) {
            range = 1;
        }
        return (raw - min) * (0xff / range);
    }
    return raw;
}

int CabinetGetSwitches_8c024c7e(int edge, int mask) {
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
    int node = var_boardCount_8c253600 ? 1 : 0;
    JvsBoard *board = &var_boards_8c253608[node];
    /* the switch feature: players, switches per player, then bytes per player */
    Uint8 *switches = &board->players_0x94;
    int players = switches[0];
    int bytes = switches[2];
    int analogs = board->analogs_0x98;
    Sint8 *reply = (Sint8 *)&var_replies_8c254adc[node][var_replyOffsets_8c2588dc[node][0x20]];
    int i;
    int j;

    if (*reply == 1) {
        reply++;
        var_systemSwitches_8c173d5e[0] = *reply++;
        for (i = 0; i < players; i++) {
            for (j = 0; j < bytes; j++) {
                var_switchBytes_8c173d2e[i][j] = *reply++;
            }
        }
    }
    if (analogs >= 1) {
        reply = (Sint8 *)&var_replies_8c254adc[node][var_replyOffsets_8c2588dc[node][0x22]];
        if (*reply == 1) {
            reply++;
            for (i = 0; i < analogs; i++) {
                var_analogs_8c173f60[i] = (*reply++ << 8) + *reply++;
            }
        }
    }
}

void CabinetReadSwitches_8c024dd4(void) {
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
    if (!(var_8c252661 & 0x10) || (var_systemSwitches_8c173d5e[0] & 0x80)) {
        SbExitSystem_8c014a24();
        njWaitVSync();
        njWaitVSync();
        FUN_8c048076();
    }
}

void CabinetStart_8c024e4c(void) {
    FUN_8c0496bc();
    JvsInit_8c04a960();
    CoinInit_8c049b60();
    showIoError_8c023d9c(checkBoard_8c023f1a());
    readReplies_8c024ce6();
    memset(var_8c1d8d20, 0, 108);
    var_8c17433c = FUN_8c048f02();
    loadSettings_8c024aee();
    resetOutputs_8c0246b0();
    motorLinkReset_8c023d42();
}

void CabinetInit_8c024e8e(void) {
    FUN_8c0487f8();
    memset(&var_settings_8c174164, 0, sizeof(CabinetSettings));
}

/* asset_queues' and input's */
const char const_dataEmpty_8c04ef04[] = "DATA EMPTY";
const char const_fortyFive_8c04ef10[] = "FortyFive";
