/* @library */
/* 8c10a0ac: sg_sd's sd_pstm_set_pitch_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "10a0ac_sd_pstm_set_pitch.h"
#include "0fa0b8_sd_drv_pstm_set_pitch.h"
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

SDE_ERR sdPstmSetPitch(SDPSTM handle, const Sint8 target_slot, const Sint16 pitch, const Sint32 fade_time)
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
    if (fade_time < 0) {
        err = SDE_ERR_PRM_OVER_RANGE;
        goto end;
    }
    portNo = ((SDS_PORT *)handle)->portNo;
    pstm = &wrk->pstm[portNo];
    for (i = 0; i < 4; i++) {
        if (target_slot == i || target_slot == -1) {
            pstm->fadeTarget[i].pitch = pitch << 8;
            if (fade_time == 0) {
                pstm->cur[i].pitch = pstm->fadeTarget[i].pitch;
                pstm->fadeStep[i].pitch = 0;
            } else {
                sdUtilCalculationFade(pstm->cur[i].pitch, pstm->fadeTarget[i].pitch, fade_time, &pstm->fadeStep[i].pitch);
                if (pstm->fadeStep[i].pitch != 0) {
                    pstm->cur[i].pitch += pstm->fadeStep[i].pitch;
                } else {
                    pstm->cur[i].pitch = pstm->fadeTarget[i].pitch;
                }
            }
            err = sdDrvPstmSetPitch((SDS_PORT *)handle, i, pstm->cur[i].pitch / 256);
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
