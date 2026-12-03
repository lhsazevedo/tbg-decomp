/* @library */
/* 8c0c1fbc: sg_sd's sd_memblk_dma_transfer_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "0c1fbc_sd_memblk_dma_transfer.h"
#include "0f9d20_sd_memblk_end_transfer_handller.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Initialized Globals
 * ====================
 */

/* G2 DMA errors seen */
STATIC Sint32 init_8c1195a8 = 0;

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC Void FUN_8c0c2098(Void);

/* ====================
 * Functions
 * ====================
 */

/* Start a block's transfer to sound memory by G2 DMA */
SDE_ERR FUN_8c0c1fbc(SDMEMBLK handle, Sint32 dst_adr)
{
    SDE_ERR err;
    Sint32 imask;
    SDS_MEMBLK_WRK *blk;

    imask = get_imask();
    set_imask(15);
    err = sdMemBlkCheck(handle);
    if (err != SDE_ERR_NOTHING) {
        goto end;
    }
    blk = (SDS_MEMBLK_WRK *)handle;
    if (blk->realUseSz & 0x1f) {
        err = SDE_ERR_PRM_ILLEGAL_VALUE;
        goto end;
    }
    sdgG2LibResult = SYE_G2_ERR_NOTHING;
    blk->field_0x08 = 0;
    sdgG2LibResult = syG2DmaSetPrm(sdgWrkPtr->g2Dma, (Void *)(dst_adr + 0xa0800000),
                                   blk->realUseAdr, blk->realUseSz,
                                   SYE_G2_DMA_DIR_ROOT_TO_G2, TRUE, TRUE,
                                   (SYE_G2_CALLBACK_FUNC)sdMemBlkEndTransferHandller, blk);
    if (sdgG2LibResult != SYE_G2_ERR_NOTHING) {
        FUN_8c0c2098();
    }
    sdgWrkPtr->memBlkTransferring = handle;
    sdgWrkPtr->memBlkStartCount++;
    sdgG2LibResult = syG2DmaTrigger(sdgWrkPtr->g2Dma, SYE_G2_DMA_TRIGGER_CPU);
    if (sdgG2LibResult != SYE_G2_ERR_NOTHING) {
        FUN_8c0c2098();
    }
    sdgWrkPtr->memBlkTransferring = handle;
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(FUN_8c0c1fbc, err);
    }
    set_imask(imask);
    return err;
}

/* Count a G2 DMA error */
STATIC Void FUN_8c0c2098(Void)
{
    init_8c1195a8++;
}
