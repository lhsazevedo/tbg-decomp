/* @library */
/* 8c076d4c: Shinobi's Syhw_.c (SG_SYHW), the hardware's init and finish, as NAOMI's "syHwKn" build has it. */
#include <shinobi.h>
#include "076d4c_syhw.h"
#include "0a088c_syChain.h"
#include "0a0d50_syIntCtrl.h"
#include "0a0f48_sySq.h"
#include "0a75f4_knG1Smph.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define REG_CCR (0xff00001c)

#define mw(adr, dat) (*(volatile short *)(adr) = dat)

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    Uint32 adr;
    Uint32 dat;
} HWREGS;

/* ====================
 * Initialized Globals
 * ====================
 */

const char sygHwBuild[] = "\nsyHwKn Ver 1.02 Build:Dec 01 1999 14:46:54\n";

const SY_CACHE_FORM sygCacheForm = SYD_CACHE_FORM_IC_ENABLE |
                                   SYD_CACHE_FORM_OC_ENABLE |
                                   SYD_CACHE_FORM_P1_CB;

const SY_INT_MODE sygIntMode = SYD_INT_MODE_LOCALSTACK;
const void *sygIntStack = NULL;

/* Holly's registers hwInit writes, up to the first zero address */
const HWREGS sygHwRegs[] = {
    {0xa05f6800, 0x11ff0000}, /* ch2-DMA DESTINATION ADDRESS */
    {0xa05f6804, 0x00000020}, /* ch2-DMA LENGTH */

    {0xa05f6810, 0x0cff0000}, /* Sort-DMA START LINK TABLE */
    {0xa05f6814, 0x0cff0000}, /* Sort-DMA LINK BASE ADDRESS */
    {0xa05f6818, 0x00000000}, /* Sort-DMA LINK ADDRSS BIT */
    {0xa05f681c, 0x00000000}, /* Sort-DMA LINK ADDRESS SHIFT */

    {0xa05f6840, 0x00000000}, /* DBREQ# MASK CONTROL */
    {0xa05f6844, 0x00000000}, /* BAVL wait count (100MHz) */
    {0xa05f6848, 0x00000000}, /* DMA(TA/RootBus) priority count */
    {0xa05f684c, 0x00000000}, /* ch2-DMA maximum burst length */

    {0xa05f6884, 0x00000000}, /* TEXTURE MEMORY BUS SELECT 0 */
    {0xa05f6888, 0x00000000}, /* TEXTURE MEMORY BUS SELECT 1 */

    {0xa05f68a0, 0x80000000}, /* ROOTBUS SPLIT ENABLE */
    {0xa05f68a4, 0x00000000}, /* RootBus unexpected error count */
    {0xa05f68ac, 0x00000000}, /* CPU refresh error count */

    {0xa05f6910, 0x00000000}, /* LEVEL2 NORMAL INTERRUPT MASK */
    {0xa05f6914, 0x00000000}, /* LEVEL2 EXTERNAL INTERRUPT MASK */
    {0xa05f6918, 0x00000000}, /* LEVEL2 ERROR INTERRUPT MASK */
    {0xa05f6920, 0x00000000}, /* LEVEL4 NORMAL INTERRUPT MASK */
    {0xa05f6924, 0x00000000}, /* LEVEL4 EXTERNAL INTERRUPT MASK */
    {0xa05f6928, 0x00000000}, /* LEVEL4 ERROR INTERRUPT MASK */
    {0xa05f6930, 0x00000000}, /* LEVEL6 NORMAL INTERRUPT MASK */
    {0xa05f6934, 0x00000000}, /* LEVEL6 EXTERNAL INTERRUPT MASK */
    {0xa05f6938, 0x00000000}, /* LEVEL6 ERROR INTERRUPT MASK */
    {0xa05f6940, 0x00000000}, /* NORMAL INTERRUPT PVR-DMA MASK */
    {0xa05f6944, 0x00000000}, /* EXTERNAL INTERRUPT PVR-DMA MASK */
    {0xa05f6950, 0x00000000}, /* NORMAL INTERRUPT G2-DMA MASK */
    {0xa05f6954, 0x00000000}, /* EXTERNAL INTERRUPT G2-DMA MASK */

    {0xa05f6c04, 0x0cff0000}, /* MAPLE-DMA COMMAND TABLE ADDRESS */
    {0xa05f6c10, 0x00000000}, /* MAPLE-DMA TRIGGER SELECT */
    {0xa05f6c14, 0x00000000}, /* MAPLE-DMA ENABLE */

    {0xa05f6c80, 0xc3500000}, /* MAPLE-SYSTEM CONTROL */
    {0xa05f6c8c, 0x61557f00}, /* MAPLE-DMA AREA PROTECTION */
    {0xa05f6ce8, 0x00000001}, /* Maple MSB selection */

    {0xa05f7800, 0x009f0000}, /* AICA:G2-DMA G2 START ADDRESS */
    {0xa05f7804, 0x0cff0000}, /* AICA:G2-DMA SYSTEM MEMORY START */
    {0xa05f7808, 0x00000020}, /* AICA:G2-DMA LENGTH */
    {0xa05f780c, 0x00000000}, /* AICA:G2-DMA DIRECTION */
    {0xa05f7810, 0x00000005}, /* AICA:G2-DMA TRIGGER SELECT */
    {0xa05f7814, 0x00000000}, /* AICA:G2-DMA ENABLE */
    {0xa05f781c, 0x00000000}, /* AICA:suspend request/status */

    {0xa05f7820, 0x009f0000}, /* Ext1:G2-DMA G2 START ADDRESS */
    {0xa05f7824, 0x0cff0000}, /* Ext1:G2-DMA SYSTEM MEMORY START */
    {0xa05f7828, 0x00000020}, /* Ext1:G2-DMA LENGTH */
    {0xa05f782c, 0x00000000}, /* Ext1:G2-DMA DIRECTION */
    {0xa05f7830, 0x00000005}, /* Ext1:G2-DMA TRIGGER SELECT */
    {0xa05f7834, 0x00000000}, /* Ext1:G2-DMA ENABLE */
    {0xa05f783c, 0x00000000}, /* Ext1:suspend request/status */

    {0xa05f7840, 0x009f0000}, /* Ext2:G2-DMA G2 START ADDRESS */
    {0xa05f7844, 0x0cff0000}, /* Ext2:G2-DMA SYSTEM MEMORY START */
    {0xa05f7848, 0x00000020}, /* Ext2:G2-DMA LENGTH */
    {0xa05f784c, 0x00000000}, /* Ext2:G2-DMA DIRECTION */
    {0xa05f7850, 0x00000005}, /* Ext2:G2-DMA TRIGGER SELECT */
    {0xa05f7854, 0x00000000}, /* Ext2:G2-DMA ENABLE */
    {0xa05f785c, 0x00000000}, /* Ext2:suspend request/status */

    {0xa05f7890, 0x0000001b}, /* G2 /DS timeout */
    {0xa05f7894, 0x00000271}, /* G2 /TR timeout */
    {0xa05f7898, 0x00000000}, /* MODEM UNIT TIMEOUT */
    {0xa05f789c, 0x00000001}, /* MODEM UNIT WAIT */

    {0xa05f78a0, 0x00000000}, /* G2 ID index */
    {0xa05f78a4, 0x00000000}, /* G2 RSV0 index */
    {0xa05f78a8, 0x00000000}, /* G2 RSV1 index */
    {0xa05f78ac, 0x00000000}, /* G2 index */
    {0xa05f78b0, 0x00000000}, /* G2 area0 index */
    {0xa05f78b4, 0x00000000}, /* G2 area1 index */
    {0xa05f78b8, 0x00000000}, /* G2 area2 index */

    {0xa05f78bc, 0x46597f00}, /* G2-DMA AREA PROTECTION */

    {0xa05f7c00, 0x04ff0000}, /* PVR-DMA PVR START ADDRESS */
    {0xa05f7c04, 0x0cff0000}, /* PVR-DMA SYSTEM MEMORY START */
    {0xa05f7c08, 0x00000020}, /* PVR-DMA LENGTH */
    {0xa05f7c0c, 0x00000000}, /* PVR-DMA DIRECTION */
    {0xa05f7c10, 0x00000000}, /* PVR-DMA TRIGGER SELECT */
    {0xa05f7c14, 0x00000000}, /* PVR-DMA ENABLE */

    {0xa05f7c80, 0x67027f00}, /* PVR-DMA AREA PROTECTION */

    /* DMA starts: stopped */
    {0xa05f6808, 0x00000000}, /* ch2-DMA start/status */
    {0xa05f6820, 0x00000000}, /* Sort-DMA start/status */
    {0xa05f6c18, 0x00000000}, /* MAPLE-DMA start/status */
    {0xa05f7418, 0x00000000}, /* CD-DMA start/status */
    {0xa05f7818, 0x00000000}, /* AICA:G2-DMA start/status */
    {0xa05f7838, 0x00000000}, /* Ext1:G2-DMA start/status */
    {0xa05f7858, 0x00000000}, /* Ext2:G2-DMA start/status */
    {0xa05f7c18, 0x00000000}, /* PVR-DMA start/status */

    /* Interrupt statuses: cleared */
    {0xa05f6900, 0xffffffff}, /* NORMAL INTERRUPT STATUS */
    {0xa05f6908, 0xffffffff}, /* ERROR INTERRUPT STATUS */

    {0x00000000, 0x00000000}, /* spare */
    {0x00000000, 0x00000000},
    {0x00000000, 0x00000000},
    {0x00000000, 0x00000000},
    {0x00000000, 0x00000000},
    {0x00000000, 0x00000000},
    {0x00000000, 0x00000000},
};

/* ====================
 * Forward Declarations
 * ====================
 */

/* shinobi.lib(sy_g2_dma_set_protect_); in no SDK header */
extern SYE_G2_ERR syG2DmaSetProtect(Uint32 start, Uint32 end);

STATIC void hwInit(void);
STATIC void syHwCacheFinish(void);
STATIC void p2_cache_set(void);

/* ====================
 * Functions
 * ====================
 */

void syHwInit(void) {
    hwInit();
    syIntInit(sygIntMode, sygIntStack);
    sySqInit();
    syCacheInit(sygCacheForm);
    FUN_8c0a75f4();
    syTmrInit();
}

void syHwInit2(void) {
    syChainInit();
    syG2SysInit(NULL);
    syG2DmaSetProtect(0x0c000000, 0x0dffffff);
}

void syHwFinish(void) {
    Uint32 imask;

    imask = get_imask();
    set_imask(15);

    FUN_8c0a76a4();
    sySqFinish();
    syHwCacheFinish();

    set_imask(imask);
}

/* Runs p2_cache_set from P2, uncached */
STATIC void syHwCacheFinish(void) {
    Uint32 adrs_dummy;
    void *set_adrs;

    adrs_dummy = (Uint32)&p2_cache_set;
    set_adrs = (void *)(adrs_dummy | 0xA0000000);

    ((void (*)())set_adrs)();
}

/* Turns both caches off, the operand cache written back first */
STATIC void p2_cache_set(void) {
    register Sint32 i;

    *(volatile Uint32 *)REG_CCR = 0x00000000;

    for (i = 0; i < 512; i++) {
        *(volatile Uint32 *)(0xf4000000 + i * 0x20) = 0x00000000; /* OC address array */
    }

    *(volatile Uint32 *)REG_CCR = 0x00000800; /* ICI */
    *(volatile Uint32 *)REG_CCR = 0x00000000;
}

STATIC void hwInit(void) {
    Sint32 i;
    HWREGS *regs;

    /* SH4 INTC */
    mw(0xffd00000, 0x0000); /* ICR */
    mw(0xffd00004, 0x0000); /* IPRA */
    mw(0xffd00008, 0x0000); /* IPRB */
    mw(0xffd0000c, 0x0000); /* IPRC */

    regs = sygHwRegs;

    while (1) {
        if (regs->adr == 0) break;
        *(volatile Uint32 *)(regs->adr) = regs->dat;
        regs++;
    }
}
