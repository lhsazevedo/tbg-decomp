/* @library */
/* 8c0fa0b8: sg_sd's sd_drv_pstm_set_pitch_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "0fa0b8_sd_drv_pstm_set_pitch.h"
#include "1133e0.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Functions
 * ====================
 */

/* slot -1: every slot of the port */
SDE_ERR sdDrvPstmSetPitch(SDS_PORT *port, Sint8 slot, Sint16 pitch)
{
    static SDS_HOST_CMD hostCmd;
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_PSTM_WRK *pstm;
    Sint32 prm;
    Sint32 no;
    Sint32 i;

    if (sdgWrkPtr == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (port == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    if (pitch < -6399 || pitch > 6399) {
        err = SDE_ERR_PRM_OVER_RANGE;
        goto end;
    }
    no = port->portNo;
    pstm = &sdgWrkPtr->pstm[no];
    prm = pitch + 0x8000;
    for (i = 0; i < pstm->slotCount; i++) {
        if (slot == i || slot == -1) {
            hostCmd.cmd = 40;
            hostCmd.prm[0] = pstm->slotNo[i];
            hostCmd.prm[2] = prm;
            hostCmd.prm[3] = prm >> 8;
            err = sdHostCmdSet(&hostCmd);
            if (err != SDE_ERR_NOTHING) {
                goto end;
            }
        }
    }
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmSetPitch, err);
    }
    return err;
}
