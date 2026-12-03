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

/* A PCM stream slot's state, in sound memory */
typedef struct {
    Uint8 field_0x00[2];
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
    Uint8 field_0x14[0xc];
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
    Uint8 field_0x008[0x54];
    Sint32 memBlkEndCount;      /* 0x05c */
    Uint8 field_0x060[4];
    Sint32 memBlkTransferring;  /* 0x064 */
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
/* sg_sd.lib(sd_snd_mem_read_sint8_) */
SDE_ERR sdSndMemReadSint8(Sint32 adr, Sint8 *data);
/* sg_sd.lib(sd_snd_mem_read_uint16_) */
SDE_ERR sdSndMemReadUint16(Sint32 adr, Uint16 *data);
/* sg_sd.lib(sd_snd_mem_read_sint32_) */
SDE_ERR sdSndMemReadSint32(Sint32 adr, Sint32 *data);
/* sg_sd.lib(sd_snd_mem_read_uint32_) */
SDE_ERR sdSndMemReadUint32(Sint32 adr, Uint32 *data);
/* sg_sd.lib(sd_sys_err_trap_) */
Void sdSysErrTrap(Void *func, SDE_ERR err);

#endif /* _SG_SD_PRIVATE_H */
