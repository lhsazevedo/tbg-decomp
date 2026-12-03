/* @library */
/* 8c10abf4: sg_sd's sd_pstm_get_pitch_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "10abf4_sd_pstm_get_pitch.h"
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

SDE_ERR sdPstmGetPitch(SDPSTM handle, const Sint8 target_slot, Sint16 *pitch)
{
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_PSTM_WRK *pstm;
    Sint32 portNo;
    Sint32 val;

    if (wrk == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (handle == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    if (pitch == NULL) {
        err = SDE_ERR_PTR_NULL;
        goto end;
    }
    portNo = ((SDS_PORT *)handle)->portNo;
    pstm = &wrk->pstm[portNo];
    sdSndMemReadSint32((Sint32)&wrk->sndMem->pstmSlot[pstm->slotNo[target_slot]].pitch, &val);
    *pitch = val - 0x8000;
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmGetPitch, err);
    }
    return err;
}
