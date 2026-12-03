/* @library */
/* 8c109aec: sg_sd's sd_pstm_get_stat_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "109aec_sd_pstm_get_stat.h"
#include "0fa268_sd_pstm_get_flg.h"
#include "1099f0_sd_pstm_get_cur_adr.h"
#include "10a94c_sd_pstm_get_drct_lev.h"
#include "10a9e0_sd_pstm_get_err.h"
#include "10aaa4_sd_pstm_get_fx_lev.h"
#include "10ab4c_sd_pstm_get_pan.h"
#include "10abf4_sd_pstm_get_pitch.h"
#include "10aca0_sd_pstm_get_total_smp_frame.h"
#include "10ad48_sd_pstm_get_vol.h"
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

SDE_ERR sdPstmGetStat(SDPSTM handle, const Sint8 target_slot, SDS_PSTM_STAT *pstm_stat)
{
    SDE_ERR err = SDE_ERR_NOTHING;

    if (sdgWrkPtr == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (handle == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    pstm_stat->rsv = 0;
    pstm_stat->rsv2 = 0;
    sdPstmGetErr(handle, target_slot, &pstm_stat->m_Err);
    sdPstmGetFlg(handle, target_slot, &pstm_stat->m_Flg);
    sdPstmGetVol(handle, target_slot, &pstm_stat->m_Vol);
    sdPstmGetPan(handle, target_slot, &pstm_stat->m_Pan);
    sdPstmGetPitch(handle, target_slot, &pstm_stat->m_Pitch);
    sdPstmGetFxLev(handle, target_slot, &pstm_stat->m_FxLev);
    sdPstmGetDrctLev(handle, target_slot, &pstm_stat->m_DrctLev);
    sdPstmGetCurAdr(handle, target_slot, &pstm_stat->m_CurAdr);
    sdPstmGetTotalSmpFrame(handle, target_slot, &pstm_stat->m_TotalSmpFrame);
end:
    if (err != SDE_ERR_NOTHING) {
        /* Sega's names the MIDI one */
        sdSysErrTrap(sdMidiGetStat, err);
    }
    return err;
}
