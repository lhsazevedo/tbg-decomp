/* @library */
/* 8c0f9d20: sg_sd's sd_memblk_end_transfer_handller_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "0f9d20_sd_memblk_end_transfer_handller.h"
#include "0c1fbc_sd_memblk_dma_transfer.h"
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

/* A transfer ended: finish its block, start the next one queued */
Void sdMemBlkEndTransferHandller(SDMEMBLK handle)
{
    SDMEMBLK next;
    Sint32 dst_adr;
    Sint32 num;
    Sint32 imask;

    imask = get_imask();
    set_imask(15);
    if (handle->m_Member[1] == SDE_MEMBLK_STAT_TRANSFER_FINISHED) {
        goto end;
    }
    handle->m_Member[1] = SDE_MEMBLK_STAT_TRANSFER_FINISHED;
    sdMemBlkExecuteCallback(handle);
    sdgWrkPtr->memBlkTransferring = 0;
    sdgWrkPtr->memBlkEndCount++;
    sdMemBlkQueueGetPushNum(&num);
    if (num <= 0) {
        goto end;
    }
    sdMemBlkQueuePop(&next, &dst_adr);
    switch (sdgWrkPtr->memBlkTransferMode) {
    case SDE_MEMBLK_TRANSFER_MODE_CPU:
        sdMemBlkCpuTransfer(next, dst_adr);
        break;
    case SDE_MEMBLK_TRANSFER_MODE_DMA:
        FUN_8c0c1fbc(next, dst_adr);
        break;
    }
end:
    set_imask(imask);
}
