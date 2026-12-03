/* @library */
/* 8c09f7d4: sg_sd's sd_snd_mem_get_bank_stat_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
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

SDE_ERR sdSndMemGetBankStat(const SDE_DATA_TYPE data_type, const Sint8 bank_num, Sint32 *allocate_ptr, Sint32 *allocate_size)
{
    SDE_ERR err = SDE_ERR_NOTHING;
    SDS_WRK *wrk = sdgWrkPtr;
    SDS_BANK_STAT *stat;

    if (wrk == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if ((allocate_ptr == NULL) | (allocate_size == NULL)) {
        err = SDE_ERR_PRM_OVER_RANGE;
        goto end;
    }
    if (bank_num < 0) {
        err = SDE_ERR_BANK_ILLEGAL_NUM;
        goto end;
    }
    switch (data_type) {
    case SDE_DATA_TYPE_MIDI_SEQ_BANK:
        if (bank_num >= 16) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.midiSeq[bank_num];
        break;
    case SDE_DATA_TYPE_MIDI_PRG_BANK:
        if (bank_num >= 16) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.midiPrg[bank_num];
        break;
    case SDE_DATA_TYPE_MIDI_DRM_BANK:
        /* 16 here, though the bank table holds 2 */
        if (bank_num >= 16) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.midiDrm[bank_num];
        break;
    case SDE_DATA_TYPE_SHOT_BANK:
        if (bank_num >= 16) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.shot[bank_num];
        break;
    case SDE_DATA_TYPE_PSTM_RING_BUF:
        if (bank_num >= 16) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.pstmRingBuf[bank_num];
        break;
    case SDE_DATA_TYPE_FX_PRG_BANK:
        if (bank_num != 0) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.fxPrg[0];
        break;
    case SDE_DATA_TYPE_FX_OUT_BANK:
        if (bank_num != 0) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.fxOut;
        break;
    case SDE_DATA_TYPE_FX_PRG_WRK:
        if (bank_num != 0) {
            err = SDE_ERR_BANK_ILLEGAL_NUM;
            goto end;
        }
        stat = &wrk->bankTbl.fxPrgWrk;
        break;
    case SDE_DATA_TYPE_SND_DRV:
    case SDE_DATA_TYPE_MULTI_UNIT:
    default:
        err = SDE_ERR_DATA_ILLEGAL_TYPE;
        stat = NULL;
        break;
    }
    if (stat != NULL) {
        *allocate_ptr = stat->ptr;
        *allocate_size = stat->size;
    } else {
        if (allocate_ptr != NULL) {
            *allocate_ptr = 0;
        }
        if (allocate_size != NULL) {
            *allocate_size = -1;
        }
    }
end:
    return err;
}
