/* What NAOMI's sg_sd (2.02.01) objects share that sg_sd.h doesn't declare: Sega's
 * private types (no leak; laid out from the ROM, names ours) and the R10.1
 * sg_sd.lib members' functions they call. */
#ifndef _SG_SD_PRIVATE_H
#define _SG_SD_PRIVATE_H

#include <shinobi.h>
#include <sg_sd.h>

/* A host command for the sound driver */
typedef struct {
    Sint32 cmd;
    Uint8 prm[16];
} SDS_HOST_CMD;

/* What a port handle points at */
typedef struct {
    Sint8 portNo;
} SDS_PORT;

/* A PCM stream port's work */
typedef struct {
    Uint8 field_0x000[9];
    Sint8 slotCount;            /* 0x009 */
    Uint8 field_0x00a[0x212];
    Sint8 slotNo[4];            /* 0x21c */
    Uint8 field_0x220[0x80];
} SDS_PSTM_WRK;

/* The library's work (sdgWrkPtr) */
typedef struct {
    Uint8 field_0x000[4];
    SDS_PSTM_WRK *pstm;         /* 0x004 */
    Uint8 field_0x008[0x430];
    SD_ERR_CALLBACK_FUNC errCallback; /* 0x438 */
} SDS_WRK;

/* sg_sd.lib(sd_memblk_check_) */
SDE_ERR sdMemBlkCheck(SDMEMBLK handle);
/* sg_sd.lib(sd_memblk_server_) */
Void sdMemBlkServer(Void);
/* sg_sd.lib(sd_host_cmd_set_) */
SDE_ERR sdHostCmdSet(SDS_HOST_CMD *cmd);
/* sg_sd.lib(sd_sys_err_trap_) */
Void sdSysErrTrap(Void *func, SDE_ERR err);

#endif /* _SG_SD_PRIVATE_H */
