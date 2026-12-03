/* @library */
/* 8c109f54: sg_sd's sd_pstm_set_pan_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "109f54_sd_pstm_set_pan.h"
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

SDE_ERR sdPstmSetPan(SDPSTM handle, const Sint8 target_slot, const Sint8 pan, const Sint32 fade_time)
{
    /* never used, but in the ROM's BSG */
    static SDS_HOST_CMD hostCmd;
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_PSTM_WRK *pstm;
    Sint32 portNo;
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
    for (i = 0; i < 4; i++) {
        if (target_slot == i || target_slot == -1) {
            pstm->fadeTarget[i].pan = pan << 8;
            if (fade_time == 0) {
                pstm->cur[i].pan = pstm->fadeTarget[i].pan;
                pstm->fadeStep[i].pan = 0;
            } else {
                if (fade_time < 0) {
                    err = SDE_ERR_PRM_OVER_RANGE;
                    goto end;
                }
                sdUtilCalculationFade(pstm->cur[i].pan, pstm->fadeTarget[i].pan, fade_time, &pstm->fadeStep[i].pan);
                if (pstm->fadeStep[i].pan != 0) {
                    pstm->cur[i].pan += pstm->fadeStep[i].pan;
                } else {
                    pstm->cur[i].pan = pstm->fadeTarget[i].pan;
                }
            }
            err = sdDrvPstmSetPan((SDS_PORT *)handle, i, pstm->cur[i].pan / 256);
            if (err != SDE_ERR_NOTHING) {
                goto end;
            }
        }
    }
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmSetPan, err);
    }
    return err;
}
