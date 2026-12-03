/* What NAOMI's sg_sd (2.02.01) objects share that sg_sd.h doesn't declare: Sega's
 * private types (no leak; laid out from the ROM, names ours) and the R10.1
 * sg_sd.lib members' functions they call. */
#ifndef _SG_SD_PRIVATE_H
#define _SG_SD_PRIVATE_H

#include <shinobi.h>
#include <sg_sd.h>
#include <sg_syg2.h>

/* A host command for the sound driver */
typedef struct {
    Sint32 cmd;
    Uint8 prm[16];
} SDS_HOST_CMD;

/* What a port handle points at */
typedef struct {
    Sint8 portNo;
} SDS_PORT;

/* What a memory block handle points at */
typedef struct {
    Uint8 field_0x00[4];
    SDE_MEMBLK_STAT stat;       /* 0x04 */
    Sint32 field_0x08;
    Uint8 field_0x0c[0x10];
    Void *realUseAdr;           /* 0x1c */
    Sint32 realUseSz;           /* 0x20 */
} SDS_MEMBLK_WRK;

/* A PCM stream slot's parameters (levels, pan, pitch: x256 in the fades) */
typedef struct {
    Sint32 vol;                 /* 0x00 */
    Sint32 pan;                 /* 0x04 */
    Sint32 fxInCh;              /* 0x08 */
    Uint8 field_0x0c[4];
    Sint32 fxLev;               /* 0x10 */
    Sint32 drctLev;             /* 0x14 */
    Sint32 pitch;               /* 0x18 */
    Sint32 speed;               /* 0x1c */
} SDS_PSTM_PRM;

/* A PCM stream port's work */
typedef struct {
    Uint8 field_0x000[9];
    Sint8 slotCount;            /* 0x009 */
    Uint8 field_0x00a[2];
    SDS_PSTM_PRM basePrm[4];    /* 0x00c */
    SDS_PSTM_PRM fadeTarget[4]; /* 0x08c */
    SDS_PSTM_PRM cur[4];        /* 0x10c */
    SDS_PSTM_PRM fadeStep[4];   /* 0x18c, 0 when not fading */
    Sint16 filterLev[4];        /* 0x20c */
    Sint8 filterQ[4];           /* 0x214 */
    Sint8 ringBufNo[4];         /* 0x218 */
    Sint8 slotNo[4];            /* 0x21c */
    SDE_PCM_TYPE pcmType;       /* 0x220 */
    Uint8 field_0x224[0x7c];
} SDS_PSTM_WRK;

/* A PCM stream slot's state, in sound memory */
typedef struct {
    Uint8 flg;                  /* 0x00 */
    Uint8 field_0x01;
    Uint16 err;                 /* 0x02 */
    Uint8 field_0x04;
    Sint8 vol;                  /* 0x05, biased by 0x80 */
    Uint8 field_0x06;
    Sint8 pan;                  /* 0x07, biased by 0x80 */
    Uint8 field_0x08[2];
    Sint8 fxLev;                /* 0x0a, biased by 0x80 */
    Uint8 field_0x0b;
    Sint8 drctLev;              /* 0x0c, biased by 0x80 */
    Uint8 field_0x0d[3];
    Sint32 pitch;               /* 0x10, biased by 0x8000 */
    Uint8 field_0x14[8];
    Sint32 curAdr;              /* 0x1c */
    Uint32 totalSmpFrame;       /* 0x20 */
    Uint8 field_0x24[0x1c];
} SDS_SND_PSTM_SLOT;

/* Sound memory, as the library reads it */
typedef struct {
    Uint8 field_0x0000[0x1200];
    SDS_SND_PSTM_SLOT pstmSlot[64]; /* 0x1200 */
} SDS_SND_MEM;

/* Where a bank sits in sound memory */
typedef struct {
    Sint32 ptr;
    Sint32 size;
} SDS_BANK_STAT;

/* The banks' places, kept in sound memory and mirrored in the work */
typedef struct {
    SDS_BANK_STAT midiSeq[16];  /* 0x000 SMSB */
    SDS_BANK_STAT midiPrg[16];  /* 0x080 SMPB */
    SDS_BANK_STAT shot[16];     /* 0x100 SOSB */
    SDS_BANK_STAT pstmRingBuf[16]; /* 0x180 SPSR */
    SDS_BANK_STAT fxPrg[16];    /* 0x200 SFPB */
    SDS_BANK_STAT fxOut;        /* 0x280 SFOB */
    SDS_BANK_STAT fxPrgWrk;     /* 0x288 SFPW */
    SDS_BANK_STAT midiDrm[2];   /* 0x290 SMDB */
} SDS_BANK_TBL;

/* The library's work (sdgWrkPtr) */
typedef struct {
    Uint8 field_0x000[4];
    SDS_PSTM_WRK *pstm;         /* 0x004 */
    Uint8 field_0x008[0x50];
    Sint32 memBlkStartCount;    /* 0x058 */
    Sint32 memBlkEndCount;      /* 0x05c */
    SYG2DMA g2Dma;              /* 0x060 */
    SDMEMBLK memBlkTransferring; /* 0x064, the block in transfer */
    Uint8 field_0x068[0x14];
    SDE_MEMBLK_TRANSFER_MODE memBlkTransferMode; /* 0x07c */
    Uint8 field_0x080[8];
    SDS_SND_MEM *sndMem;        /* 0x088, a sound-memory address */
    Uint8 field_0x08c[0x18];
    SDS_BANK_TBL bankTbl;       /* 0x0a4 */
    Uint8 field_0x344[0xf4];
    SD_ERR_CALLBACK_FUNC errCallback; /* 0x438 */
} SDS_WRK;

/* sg_sd.lib(sd_global_variable_) */
extern SDS_WRK *sdgWrkPtr;
/* sg_sd.lib(sd_global_variable_) */
extern SYE_G2_ERR sdgG2LibResult;

/* sg_sd.lib(sd_memblk_execute_callback_) */
SDE_ERR sdMemBlkExecuteCallback(SDMEMBLK handle);
/* sg_sd.lib(sd_memblk_queue_get_push_num_) */
SDE_ERR sdMemBlkQueueGetPushNum(Sint32 *num);
/* sg_sd.lib(sd_memblk_queue_pop_) */
SDE_ERR sdMemBlkQueuePop(SDMEMBLK *handle, Sint32 *dst_adr);
/* sg_sd.lib(sd_memblk_cpu_transfer_) */
SDE_ERR sdMemBlkCpuTransfer(SDMEMBLK handle, Sint32 dst_adr);
/* sg_sd.lib(sd_memblk_check_) */
SDE_ERR sdMemBlkCheck(SDMEMBLK handle);
/* sg_sd.lib(sd_memblk_server_) */
Void sdMemBlkServer(Void);
/* sg_sd.lib(sd_host_cmd_set_) */
SDE_ERR sdHostCmdSet(SDS_HOST_CMD *cmd);
/* sg_sd.lib(sd_snd_mem_read_uint8_) */
SDE_ERR sdSndMemReadUint8(Sint32 adr, Uint8 *data);
/* sg_sd.lib(sd_snd_mem_read_sint8_) */
SDE_ERR sdSndMemReadSint8(Sint32 adr, Sint8 *data);
/* sg_sd.lib(sd_snd_mem_read_uint16_) */
SDE_ERR sdSndMemReadUint16(Sint32 adr, Uint16 *data);
/* sg_sd.lib(sd_snd_mem_read_sint32_) */
SDE_ERR sdSndMemReadSint32(Sint32 adr, Sint32 *data);
/* sg_sd.lib(sd_snd_mem_read_uint32_) */
SDE_ERR sdSndMemReadUint32(Sint32 adr, Uint32 *data);
/* sg_sd.lib(sd_drv_pstm_set_pan_) */
SDE_ERR sdDrvPstmSetPan(SDS_PORT *port, Sint8 slot, Sint8 pan);
/* sg_sd.lib(sd_drv_pstm_set_vol_) */
SDE_ERR sdDrvPstmSetVol(SDS_PORT *port, Sint8 slot, Sint8 vol);
/* sg_sd.lib(sd_util_calculation_fade_) */
SDE_ERR sdUtilCalculationFade(Sint32 cur, Sint32 target, Sint32 time, Sint32 *speed);
/* sg_sd.lib(sd_sys_err_trap_) */
Void sdSysErrTrap(Void *func, SDE_ERR err);

#endif /* _SG_SD_PRIVATE_H */
