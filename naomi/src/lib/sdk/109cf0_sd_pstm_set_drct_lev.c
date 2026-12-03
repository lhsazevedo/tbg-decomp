/* @library */
/* 8c109cf0: sg_sd's sd_pstm_set_drct_lev_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "109cf0_sd_pstm_set_drct_lev.h"
#include "sg_sd_private.h"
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

SDE_ERR sdPstmSetDrctLev(SDPSTM handle, const Sint8 target_slot, const Sint8 drct_lev)
{
    static SDS_HOST_CMD hostCmd;
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_PSTM_WRK *pstm;
    Sint32 portNo;
    Sint32 prm;
    Sint32 i;

    if (wrk == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (handle == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    portNo = ((SDS_PORT *)handle)->portNo;
    pstm = &wrk->pstm[portNo];
    prm = drct_lev + 0x80;
    for (i = 0; i < pstm->slotCount; i++) {
        if (target_slot == i || target_slot == -1) {
            hostCmd.cmd = 43;
            hostCmd.prm[0] = pstm->slotNo[i];
            hostCmd.prm[1] = prm;
            err = sdHostCmdSet(&hostCmd);
        }
    }
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmSetDrctLev, err);
    }
    return err;
}
