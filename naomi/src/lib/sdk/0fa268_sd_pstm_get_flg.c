/* @library */
/* 8c0fa268: sg_sd's sd_pstm_get_flg_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "0fa268_sd_pstm_get_flg.h"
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

SDE_ERR sdPstmGetFlg(SDPSTM handle, const Sint8 target_slot, Uint32 *flg)
{
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_PSTM_WRK *pstm;
    Sint32 portNo;
    Uint8 val;
    Sint32 adr;

    if (sdgWrkPtr == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (handle == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    if (flg == NULL) {
        err = SDE_ERR_PTR_NULL;
        goto end;
    }
    portNo = ((SDS_PORT *)handle)->portNo;
    pstm = &sdgWrkPtr->pstm[portNo];
    adr = (Sint32)&sdgWrkPtr->sndMem->pstmSlot[pstm->slotNo[target_slot]].flg;
    sdSndMemReadUint8(adr, &val);
    *flg = val;
    if (pstm->fadeStep[target_slot].vol != 0) {
        *flg |= SDD_PORT_FLG_CHG_VOL;
    } else {
        *flg &= ~SDD_PORT_FLG_CHG_VOL;
    }
    if (pstm->fadeStep[target_slot].pan != 0) {
        *flg |= SDD_PORT_FLG_CHG_PAN;
    } else {
        *flg &= ~SDD_PORT_FLG_CHG_PAN;
    }
    if (pstm->fadeStep[target_slot].speed != 0) {
        *flg |= SDD_PORT_FLG_CHG_SPEED;
    } else {
        *flg &= ~SDD_PORT_FLG_CHG_SPEED;
    }
    if (pstm->fadeStep[target_slot].pitch != 0) {
        *flg |= SDD_PORT_FLG_CHG_PITCH;
    } else {
        *flg &= ~SDD_PORT_FLG_CHG_PITCH;
    }
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmGetFlg, err);
    }
    return err;
}
