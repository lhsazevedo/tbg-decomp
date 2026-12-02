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

#include "023be8_cabinet.h"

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
