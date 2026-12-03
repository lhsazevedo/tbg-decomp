/* @library */
/* 8c1099f0: sg_sd's sd_pstm_get_cur_adr_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "1099f0_sd_pstm_get_cur_adr.h"
#include "09f7d4_sd_snd_mem_get_bank_stat.h"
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

SDE_ERR sdPstmGetCurAdr(SDPSTM handle, const Sint8 target_slot, Sint32 *cur_smp_adr)
{
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_PSTM_WRK *pstm;
    Sint32 adr;
    Sint32 ring_ptr;
    Sint32 ring_size;
    Sint8 ring_no;

    if (wrk == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (handle == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    if (cur_smp_adr == NULL) {
        err = SDE_ERR_PTR_NULL;
        goto end;
    }
    pstm = &wrk->pstm[((SDS_PORT *)handle)->portNo];
    ring_no = pstm->ringBufNo[target_slot];
    sdSndMemReadSint32((Sint32)&wrk->sndMem->pstmSlot[pstm->slotNo[target_slot]].curAdr, &adr);
    /* the ring buffer's place goes unused */
    sdSndMemGetBankStat(SDE_DATA_TYPE_PSTM_RING_BUF, ring_no, &ring_ptr, &ring_size);
    /* bytes to samples */
    switch (pstm->pcmType) {
    case SDE_PCM_TYPE_16BIT_LINEAR:
        adr *= 2;
        break;
    case SDE_PCM_TYPE_8BIT_LINEAR:
        break;
    case SDE_PCM_TYPE_4BIT_ADPCM:
        adr /= 2;
        break;
    }
    *cur_smp_adr = adr;
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdPstmGetCurAdr, err);
    }
    return err;
}
