/* 8c0c1fbc: sg_sd code in no leak, still asm (naomi/asm/0c1fbc.src). */
#ifndef _0C1FBC_H
#define _0C1FBC_H

#include "sg_sd_private.h"

/* sdMemBlkEndTransferHandller calls it where R10.1's calls sdMemBlkDmaTransfer */
SDE_ERR FUN_8c0c1fbc(SDMEMBLK handle, Sint32 dst_adr);

#endif /* _0C1FBC_H */
