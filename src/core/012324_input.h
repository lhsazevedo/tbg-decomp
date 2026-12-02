/* 8c012324 - Input */
#ifndef _INPUT_H
#define _INPUT_H

#include "0129cc_game.h"
#include "version.h"

/* The two PDS_PERIPHERAL.support values the game accepts, masked with
 * BT_CONTROLLER: the standard pad and the racing controller. */
#define BT_CONTROLLER   (PDD_DEV_SUPPORT_TA | PDD_DEV_SUPPORT_TB | PDD_DEV_SUPPORT_TX | \
                         PDD_DEV_SUPPORT_TY | PDD_DEV_SUPPORT_ST | PDD_DEV_SUPPORT_KU | \
                         PDD_DEV_SUPPORT_KD | PDD_DEV_SUPPORT_KL | PDD_DEV_SUPPORT_KR | \
                         PDD_DEV_SUPPORT_AX1 | PDD_DEV_SUPPORT_AY1 | PDD_DEV_SUPPORT_AL | \
                         PDD_DEV_SUPPORT_AR)

#define BT_RACING       (PDD_DEV_SUPPORT_TA | PDD_DEV_SUPPORT_TB | PDD_DEV_SUPPORT_ST | \
                         PDD_DEV_SUPPORT_KU | PDD_DEV_SUPPORT_KD | PDD_DEV_SUPPORT_KL | \
                         PDD_DEV_SUPPORT_KR | PDD_DEV_SUPPORT_AX1 | PDD_DEV_SUPPORT_AL | \
                         PDD_DEV_SUPPORT_AR)

typedef struct {
    unsigned int physical_0x00;
    unsigned int logical_0x04;
} ButtonRemap;

/* Menu dpad auto-repeat. */
typedef struct {
    int active_0x00;
    int counter_0x04;
    int period_0x08;
    int totalFrames_0x0c;
} KeyRepeat;

/* Only input uses these. Declared ahead of cabinet's B, which shares the
 * object on NAOMI: SHC lays B out by first declaration. */
extern KeyRepeat var_keyRepeat_8c157ad4;
extern Uint32 var_stickLatchX_8c157ae4;
extern Uint32 var_stickLatchY_8c157ae8;
#if NAOMI_CHANGE_BOOT_SENTINEL_8_BYTES
extern char var_bootSentinel_8c157aec[8];
#else
extern char var_bootSentinel_8c157aec[12];
#endif

#if NAOMI_CHANGE_CABINET_IO
/* The cabinet's I/O, NAOMI's from 8c023be8: switches, axes, lamps, the motor
   board and its vibration patterns, operator settings and rankings. */

/* A player's switches, as CabinetGetSwitches_8c024c7e's mask has them. */
typedef struct {
    Uint16 held_0x00;
    Uint16 prev_0x02;
    Uint16 pressed_0x04;
    Uint16 released_0x06;
} CabinetSwitches;

/* What CabinetSendOutputs_8c0245a0 sends. */
typedef struct {
    Uint8 lamps_0x00;
    Uint8 motorCmd_0x01;
    /* the motor command is not sent yet */
    Uint8 pending_0x02;
    Uint8 field_0x03;
} CabinetOutputs;

/* The motor board link. */
typedef struct {
    /* the handshake is done: init_motorModes_8c0585d8's index */
    int ready_0x00;
    int phase_0x04;
    Uint8 status_0x08;
    /* the command the board failed to echo */
    Uint8 sent_0x09;
    Sint8 retries_0x0a;
} MotorLink;

/* A cabinet axis's raw readings. */
typedef struct {
    Uint8 max_0x00;
    Uint8 min_0x01;
    Uint8 center_0x02;
    Uint8 field_0x03;
} AxisRange;

/* NAOMI's own operator settings, returned by copy. */
typedef struct {
    /* index into CourseConfig.schedules_0x68 */
    int schedule_0x00;
    /* the driver points a segment boundary refunds */
    Sint8 segmentRefund_0x04;
    /* 3: no motor */
    Sint8 motorType_0x05;
    /* the points a late drain takes */
    Sint16 lateDrain_0x06;
} OperatorSettings;

/* SndSetMidiVol_8c0109f4's and SndSetAdxVol_8c010972's for its two handles */
typedef struct {
    Sint8 midi_0x00;
    Sint8 adx_0x01;
    Sint8 adx2_0x02;
} CabinetVolumes;

typedef struct {
    Uint8 rank_0x00;
    Uint8 name_0x01[3];
    Uint8 stage_0x04;
    int score_0x08;
    int time_0x0c;
} CabinetRankEntry;

typedef struct {
    Uint32 plays_0x00;
    /* CabinetRecordPlay_8c0248d8's mode 1 */
    Uint32 field_0x04;
} CabinetPlayCounts;

/* Of the runs, from CabinetStartPlay_8c024976 to CabinetRecordPlay_8c0248d8. */
typedef struct {
    Uint32 total_0x00;
    Uint32 min_0x04;
    Uint32 max_0x08;
} CabinetPlayTimes;

/* The backed-up settings and records. */
typedef struct {
    Uint32 magic_0x00;
    int warningShown_0x04;
    CabinetPlayCounts counts_0x08;
    CabinetPlayTimes times_0x10;
    AxisRange steering_0x1c;
    AxisRange accel_0x20;
    AxisRange brake_0x24;
    CabinetVolumes volumes_0x28;
    CabinetRankEntry rankings_0x2c[2][10];
    OperatorSettings operator_0x16c;
} CabinetSettings;

typedef struct {
    NJS_TEXINFO info_0x00;
    NJS_TEXNAME name_0x2c;
    NJS_TEXLIST list_0x38;
} CabinetTexture;

/* In address order: SHC lays B out by first declaration. */
extern Uint8 var_8c173d2c[2];
extern Uint8 var_switchBytes_8c173d2e[2][16];
extern CabinetSwitches var_switches_8c173d4e[2];
extern Uint8 var_systemSwitches_8c173d5e[0x202];
extern Uint16 var_analogs_8c173f60[0x100];
extern CabinetOutputs var_outputs_8c174160;
extern CabinetSettings var_settings_8c174164;
extern MotorLink var_motorLink_8c1742d8;

/* title reads the last two; nothing reads init_8c058a04 */
extern Uint32 init_8c058a04[6];
extern Uint32 init_8c058a1c[10];
extern Uint32 init_8c058a44[14];

/* Runs the motor link's handshake, then input's status check. */
void CabinetMotorUpdate_8c023d34(void);
/* Every 1800 frames, the error screen if the board's status errors pile up. */
void CabinetCheckLink_8c023d52(void);
void CabinetReleaseTexture_8c023f7e(CabinetTexture *tex);
/* Frees `data` once loaded. */
void CabinetLoadTexture_8c023fd4(void *data, CabinetTexture *tex, Uint32 globalIndex);
/* Loads the cart files queued, into fresh syMalloc blocks. */
void CabinetLoadMacFiles_8c024012(void);
void CabinetQueueMacFile_8c0240a0(int file, void **dst);
void CabinetClearMacFiles_8c0240c8(void);
/* Shows the board IDs after a switch code. */
void CabinetInstallIdCheck_8c02426a(void);
/* scene 1 keeps the volumes unless the system's sound mode is 1; 0 and 2
   mute unless it is not 0 */
void CabinetApplyVolume_8c024294(Uint32 scene);
/* Vibration pattern player: start a pattern (3-5), step it each frame, reset
   it. */
void CabinetVibStart_8c0242f4(int pattern);
void CabinetVibStep_8c024332(void);
void CabinetVibReset_8c0243a2(void);
/* Sends the motor board its model and the steering centre, then calls title. */
void CabinetInstallMotorSetup_8c024514(void);
void CabinetMotorSend_8c024554(Sint8 cmd);
/* mode 0 turns `bits` on, 1 keeps only `bits`. */
void CabinetSetLamps_8c024560(int bits, int mode);
void CabinetSendOutputs_8c0245a0(void);
void CabinetSetRankName_8c0246c2(int table, int index, Uint8 *name);
void CabinetSubtractTally_8c0246ea(int delta);
/* The place a run takes in `table`, or -1. */
int CabinetRankInsert_8c02476e(int table, int stage);
/* Adds the run's time to the play statistics and saves them. */
void CabinetRecordPlay_8c0248d8(int mode);
void CabinetStartPlay_8c024976(void);
void CabinetMarkWarningShown_8c024996(void);
int CabinetShouldShowWarning_8c0249a0(void);
Sint16 CabinetGetLateDrain_8c0249ac(void);
Sint8 CabinetGetMotorType_8c0249b2(void);
int CabinetGetSegmentRefund_8c0249b8(void);
OperatorSettings CabinetGetOperatorSettings_8c0249be(void);
CabinetRankEntry *CabinetGetRanking_8c0249d0(int table);
/* 0 steering, 1 accelerator, 2 brake. */
AxisRange CabinetGetAxisRange_8c0249e4(int axis);
/* Copies the credit state into var_creditInfo_8c1d8d20 and, unless free play, chimes on
   a coin or a service credit. */
void CabinetUpdateCredits_8c024ba0(void);
/* The steering axis, centred. */
int CabinetGetSteering_8c024c14(void);
/* Past the axis's rest reading, rescaled. */
int CabinetGetAxis_8c024c26(int axis);
/* `mask` of the held (0) or pressed (1) switches; above 0xff, player 2's. */
int CabinetGetSwitches_8c024c7e(int edge, int mask);
/* TEST leaves for the test mode. */
void CabinetReadSwitches_8c024dd4(void);
/* Board check, settings load, outputs and motor link reset. */
void CabinetStart_8c024e4c(void);
void CabinetInit_8c024e8e(void);
#endif

extern char *init_dataEmpty_8c03be7c;
extern ButtonRemap init_btnRemapManual_8c03be80[7];
extern ButtonRemap init_btnRemapAuto_8c03beb8[7];
extern ButtonRemap init_btnRemapWheelManual_8c03bef0[5];
extern ButtonRemap init_btnRemapWheelAuto_8c03bf18[5];

void InputInstall_8c0128cc(int mode);
void InputPollDrive_8c012970(void);
int InputCheckColdBoot_8c012984(void);

#if NAOMI_CHANGE_MOTOR_STATUS
/* NAOMI's own: game's motor state machine runs them. */
void FUN_8c023b74(void);
void FUN_8c023b84(MotorLink *link, Uint8 status);
#endif

#endif // _INPUT_H
