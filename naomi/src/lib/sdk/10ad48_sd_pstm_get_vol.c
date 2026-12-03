/* @library */
/* 8c10ad48: sg_sd's sd_pstm_get_vol_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "10ad48_sd_pstm_get_vol.h"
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

SDE_ERR sdPstmGetVol(SDPSTM handle, const Sint8 target_slot, Sint8 *vol)
{
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_PSTM_WRK *pstm;
    Sint32 portNo;
    Sint8 val;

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
    sdSndMemReadSint8((Sint32)&wrk->sndMem->pstmSlot[pstm->slotNo[target_slot]].vol, &val);
    *vol = val - 0x80;
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmGetVol, err);
    }
    return err;
}
