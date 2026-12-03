/* @library */
/* 8c10aaa4: sg_sd's sd_pstm_get_fx_lev_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "10aaa4_sd_pstm_get_fx_lev.h"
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

SDE_ERR sdPstmGetFxLev(SDPSTM handle, const Sint8 target_slot, Sint8 *fx_lev)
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
    if (fx_lev == NULL) {
        err = SDE_ERR_PTR_NULL;
        goto end;
    }
    portNo = ((SDS_PORT *)handle)->portNo;
    pstm = &wrk->pstm[portNo];
    sdSndMemReadSint8((Sint32)&wrk->sndMem->pstmSlot[pstm->slotNo[target_slot]].fxLev, &val);
    *fx_lev = val - 0x80;
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmGetFxLev, err);
    }
    return err;
}
