/* @library */
/* 8c0c3510: Shinobi's syMmu_.c (SG_MMU), the raw MMU library. */
#include <shinobi.h>
#include "0c3510_syMmu.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define MMU_MMUCR 0xFF000010
#define MMU_ADDARY 0xF6000000
#define MMU_DATARY 0xF7000000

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
 * Initialized Globals
 * ====================
 */

const char * const sygMmuBuild = "\nsyMmu Ver 1.50 Build:May 31 1999 16:25:13\n";

const SYS_VERSION sygMmuVer = {1, 5, 0, 0};

/* ====================
 * Functions
 * ====================
 */

Void syMmuInit(Uint8 urb) {
    /* URB 1, URC 0, SV 0 (multiple virtual), SQMD 0, TI (invalidate all), AT (on);
       urb is unused */
    *(Uint32 *)MMU_MMUCR = 0x00040005;
}

SYMMU syMmuAddEntry(Void *paddress, Void *vaddress, SY_MMU_PAGESIZE size) {
    Uint32 AddressArray, DataArray;
    Uint32 szBits, adrmask;
    SYMMU mmuPageNum, ret;

    /* the first invalid entry from MMUCR.URB */
    for (mmuPageNum = (*(Uint32 *)MMU_MMUCR >> 18) & 0x3f; mmuPageNum < 0x40; mmuPageNum++) {
        if ((*(Uint32 *)(MMU_ADDARY + (mmuPageNum << 8)) & 0x00000100) != 0x00000100) {
            break;
        }
    }
    if (mmuPageNum == 0x40) {
        /* "No pages to allocate!" */
        ret = 0xFF;
    } else {
        /* V */
        AddressArray = (Uint32)vaddress & 0xFFFFFC00 | 0x00000100;
        switch (size) {
        case SYD_MMU_PAGESIZE_1K:
            szBits = 0x00000000;
            adrmask = 0x1ffffC00;
            break;
        case SYD_MMU_PAGESIZE_4K:
            szBits = 0x00000010;
            adrmask = 0x1ffff000;
            break;
        case SYD_MMU_PAGESIZE_64K:
            szBits = 0x00000080;
            adrmask = 0x1fff0000;
            break;
        case SYD_MMU_PAGESIZE_1M:
            szBits = 0x00000090;
            adrmask = 0x1ff00000;
            break;
        }
        /* V, C, D, SH and 0x30, Sega's "PR: R/W from user and priv mode": that
           is SZ0 and PR 1 (privileged R/W), so a 1K page maps 4K and a 64K one 1M */
        DataArray = (Uint32)paddress & adrmask
            | szBits
            | 0x00000100
            | 0x00000008
            | 0x00000004
            | 0x00000030
            | 0x00000002;
        *(Uint32 *)(MMU_ADDARY + (mmuPageNum << 8)) = AddressArray;
        *(Uint32 *)(MMU_DATARY + (mmuPageNum << 8)) = DataArray;
        ret = mmuPageNum;
    }
    return ret;
}

Void syMmuDeleteEntry(SYMMU mmuPageNum) {
    Uint32 AddressArray;

    if (mmuPageNum >= 0x40) {
        /* "Invalid PageID." */
    } else {
        AddressArray = *(Uint32 *)(MMU_ADDARY + (mmuPageNum << 8));
        /* V = 0 */
        AddressArray &= ~0x00000100;
        *(Uint32 *)(MMU_ADDARY + (mmuPageNum << 8)) = AddressArray;
        *(Uint32 *)(MMU_DATARY + (mmuPageNum << 8)) = 0;
    }
}

void syMmuCacheCtrl(SYMMU mmuPageNum, SY_MMU_CACHE cacheCtrl) {
    Uint32 DataArray;

    if (mmuPageNum >= 0x40) {
        /* "Invalid PageID" */
    } else {
        DataArray = *(Uint32 *)(MMU_DATARY + (mmuPageNum << 8));

        /* C and WT */
        *(Uint32 *)(MMU_DATARY + (mmuPageNum << 8)) = DataArray & 0xFFFFFFF6 | cacheCtrl;
    }
}
