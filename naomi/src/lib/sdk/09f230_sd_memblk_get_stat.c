/* @library */
/* 8c09f230: sg_sd's sd_memblk_get_stat_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "09f230_sd_memblk_get_stat.h"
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

SDE_ERR sdMemBlkGetStat(SDMEMBLK handle, SDE_MEMBLK_STAT *stat)
{
    SDE_ERR err;
    Sint32 imask;

    imask = get_imask();
    set_imask(15);
    /* entered with interrupts masked: run the server here */
    if (imask == 15) {
        sdMemBlkServer();
    }
    err = sdMemBlkCheck(handle);
    if (err != SDE_ERR_NOTHING) {
        goto end;
    }
    if (stat == NULL) {
        err = SDE_ERR_PTR_NULL;
        goto end;
    }
    *stat = handle->m_Member[1];
end:
    set_imask(imask);
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdMemBlkGetStat, err);
    }
    return err;
}
