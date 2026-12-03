/* @library */
/* 8c10aca0: sg_sd's sd_pstm_get_total_smp_frame_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "10aca0_sd_pstm_get_total_smp_frame.h"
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

SDE_ERR sdPstmGetTotalSmpFrame(SDPSTM handle, const Sint8 target_slot, Uint32 *cur_smp_frame)
{
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_PSTM_WRK *pstm;
    Sint32 portNo;
    Uint32 val;

    if (wrk == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (handle == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    if (cur_smp_frame == NULL) {
        err = SDE_ERR_PTR_NULL;
        goto end;
    }
    portNo = ((SDS_PORT *)handle)->portNo;
    pstm = &wrk->pstm[portNo];
    sdSndMemReadUint32((Sint32)&wrk->sndMem->pstmSlot[pstm->slotNo[target_slot]].totalSmpFrame, &val);
    *cur_smp_frame = val;
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmGetTotalSmpFrame, err);
    }
    return err;
}
