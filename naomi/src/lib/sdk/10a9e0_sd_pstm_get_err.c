/* @library */
/* 8c10a9e0: sg_sd's sd_pstm_get_err_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "10a9e0_sd_pstm_get_err.h"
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

SDE_ERR sdPstmGetErr(SDPSTM handle, const Sint8 target_slot, Uint32 *pstm_err)
{
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_PSTM_WRK *pstm;
    SDS_SND_PSTM_SLOT *slot;
    Sint32 portNo;
    Uint16 val;

    if (wrk == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (handle == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    if (handle == (SDPSTM)-1) {
        err = SDE_ERR_HANDLE_ILLEGAL_VALUE;
        goto end;
    }
    if (pstm_err == NULL) {
        err = SDE_ERR_PTR_NULL;
        goto end;
    }
    if (pstm_err == (Uint32 *)-1) {
        err = SDE_ERR_PTR_ILLEGAL_VALUE;
        goto end;
    }
    portNo = ((SDS_PORT *)handle)->portNo;
    pstm = &wrk->pstm[portNo];
    slot = &wrk->sndMem->pstmSlot[pstm->slotNo[target_slot]];
    sdSndMemReadUint16((Sint32)&slot->err, &val);
    *pstm_err = val;
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmGetErr, err);
    }
    return err;
}
