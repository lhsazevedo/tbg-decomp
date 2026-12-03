/* @library */
/* 8c0a0f48: Shinobi's sySq_.c (SG_SQ), the store queue library. */
#include <shinobi.h>
#include "0a0f48_sySq.h"
#include "0c3510_syMmu.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define MMU_MMUCR 0xFF000010

#define NUM_MMU_ENTRY_WORKRAM 16
#define NUM_MMU_ENTRY_TAFIFO_POLY 8
#define NUM_MMU_ENTRY_TAFIFO_YUV 1

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    Sint8 m_MajorVer;
    Sint8 m_MinorVer;
    Sint8 m_DebugVer;
    Sint8 rsv;
} SYS_VERSION;

/* ====================
 * Non-initialized Globals
 * ====================
 */

SYMMU sygSqMmuWorkRAMEntry[NUM_MMU_ENTRY_WORKRAM];
SYMMU sygSqMmuTAFIFO_POLYEntry[NUM_MMU_ENTRY_TAFIFO_POLY];
SYMMU sygSqMmuTAFIFO_YUVEntry[NUM_MMU_ENTRY_TAFIFO_YUV];

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const sygSqBuild = "\nsySq Ver 1.50 Build:May 31 1999 16:26:00\n";

const SYS_VERSION sygSqVer = {1, 5, 0, 0};

/* ====================
 * Functions
 * ====================
 */

/* With the MMU on, maps the store queue area (0xe0000000) in 1M pages: work RAM
   (0x0c000000, 16M) at 0xe0000000, the TA FIFO (0x10000000, 8M) at 0xe1000000,
   its YUV converter (0x10800000, 1M) at 0xe1800000 */
Void sySqInit(Void) {
    Uint8 *padres, *vadres;
    Uint32 i, ofset;

    /* MMUCR.AT */
    if ((*(Uint32 *)MMU_MMUCR & 1) == 1) {
        for (padres = (Uint8 *)0x0C000000, vadres = (Uint8 *)0xE0000000, ofset = 0, i = 0;
             padres + ofset < (Uint8 *)0x0D000000;
             ofset += (Uint32)0x00100000, i++) {
            sygSqMmuWorkRAMEntry[i] = syMmuAddEntry(padres + ofset, vadres + ofset, SYD_MMU_PAGESIZE_1M);
        }
        for (padres = (Uint8 *)0x10000000, vadres = (Uint8 *)0xE1000000, ofset = 0, i = 0;
             padres + ofset < (Uint8 *)0x10800000;
             ofset += (Uint32)0x00100000, i++) {
            sygSqMmuTAFIFO_POLYEntry[i] = syMmuAddEntry(padres + ofset, vadres + ofset, SYD_MMU_PAGESIZE_1M);
        }
        sygSqMmuTAFIFO_YUVEntry[0] = syMmuAddEntry((Uint8 *)0x10800000, (Uint8 *)0xE1800000, SYD_MMU_PAGESIZE_1M);
    }
}

Void sySqFinish(Void) {
    Uint32 i;

    for (i = 0; i < NUM_MMU_ENTRY_WORKRAM; i++) {
        syMmuDeleteEntry(sygSqMmuWorkRAMEntry[i]);
    }
    for (i = 0; i < NUM_MMU_ENTRY_TAFIFO_POLY; i++) {
        syMmuDeleteEntry(sygSqMmuTAFIFO_POLYEntry[i]);
    }
    for (i = 0; i < NUM_MMU_ENTRY_TAFIFO_YUV; i++) {
        syMmuDeleteEntry(sygSqMmuTAFIFO_YUVEntry[i]);
    }
}

/* Only with sySqInit's mapping (the MMU on) */
Void *sySqStart(Void *dstArray) {
    if ((((Uint32)dstArray >> 24) & 0x1F) < 0x0D) {
        /* RAM */
        dstArray = (Void *)((((Uint32)dstArray << 8) >> 8) | 0xE0000000);
    } else {
        /* TA FIFO, polygon or YUV */
        dstArray = (Void *)((((Uint32)dstArray << 8) >> 8) | 0xE1000000);
    }
    return dstArray;
}

/* The real address behind a store queue one (work RAM's in P1) */
Void *sySqEnd(Void *sqArray) {
    if (sqArray < (void *)0xE1000000) {
        /* RAM */
        sqArray = (Void *)((((Uint32)sqArray << 8) >> 8) | 0x8C000000);
    } else {
        /* TA FIFO, polygon or YUV */
        sqArray = (Void *)((((Uint32)sqArray << 8) >> 8) | 0x10000000);
    }
    return sqArray;
}
