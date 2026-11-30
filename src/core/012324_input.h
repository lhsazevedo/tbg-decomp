/* 8c012324 - Input */
#ifndef _INPUT_H
#define _INPUT_H

#include "0129cc_game.h"
#include "version.h"
#include "023be8_cabinet.h"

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

void InputInstall_8c0128cc(int mode);
void InputPollDrive_8c012970(void);
int InputCheckColdBoot_8c012984(void);

#if NAOMI_CHANGE_MOTOR_STATUS
/* NAOMI's own: game's motor state machine runs them. */
void FUN_8c023b74(void);
void FUN_8c023b84(MotorLink *link, Uint8 status);
#endif

#endif // _INPUT_H
