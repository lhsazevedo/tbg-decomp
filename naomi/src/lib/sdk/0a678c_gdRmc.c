/* @library */
/* 8c0a678c: NAOMI's "gdRmc Ver 0.90" (in no leak), the GD controller's interface over the ROM board, written from the ROM. */
#include <shinobi.h>
#include "0a678c_gdRmc.h"
#include "04bca4.h"
#include "0a75f4_knG1Smph.h"
#include "0c3f50_rmc.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC GDRMC_WORK var_8c341dd4;

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const const_8c10ce28 = "\ngdRmc Ver 0.90 Build:Jun 28 1999 17:02:20\n";

Uint32 var_8c113550 = 0x00800000;

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC GDRMC_WORK *FUN_8c0a67c4(void);
STATIC volatile Uint8 *FUN_8c0a67ca(void);

/* ====================
 * Functions
 * ====================
 */

Sint32 FUN_8c0a678c(Uint32 size)
{
    var_8c113550 = size;
    return 0;
}

Sint32 FUN_8c0a6794(Uint32 *dst, Uint32 *src)
{
    if (FUN_8c04be5c() != 0)
        return -1;
    *dst = *src;
    FUN_8c04be6a();
    return 0;
}

STATIC GDRMC_WORK *FUN_8c0a67c4(void)
{
    return &var_8c341dd4;
}

STATIC volatile Uint8 *FUN_8c0a67ca(void)
{
    return (volatile Uint8 *)0xa05f7000;
}

GDCH FUN_8c0a67d0(Sint32 cmd, Uint32 *prm)
{
    GDRMC_WORK *wk;
    GDCH gdch;
    Uint32 *p;
    Uint32 i;

    if (FUN_8c04be5c() != 0)
        return 0;
    wk = FUN_8c0a67c4();
    gdch = 0;
    switch (wk->stat) {
    case 0:
        wk->cmd = cmd;
        p = prm;
        for (i = 0; i < wk->nprm[cmd]; i++)
            wk->prm[i] = *p++;
        wk->stat = 2;
        if (++wk->gdch == 0)
            wk->gdch++;
        gdch = wk->gdch;
        break;
    }
    FUN_8c04be6a();
    return gdch;
}

Sint32 FUN_8c0a684c(GDCH gdch, GDC_CMD_STAT *stat)
{
    GDRMC_WORK *wk;
    Sint32 ret;

    if (FUN_8c04be5c() != 0)
        return 4;
    wk = FUN_8c0a67c4();
    ret = 0;
    stat->err = 0;
    stat->err1 = 0;
    stat->size = 0;
    stat->foo = 0;
    if (gdch == 0) {
        if (wk->stat != 0)
            ret = 1;
        else
            ret = 0;
    } else if (gdch == wk->gdch) {
        switch (wk->stat) {
        case 3:
            if (wk->err1 != 0) {
                stat->size = wk->size;
                stat->err = wk->err1;
                stat->err1 = wk->err2;
                stat->foo = wk->foo;
                ret = -1;
            } else {
                stat->size = wk->size;
                stat->foo = wk->foo;
                ret = 2;
            }
            wk->stat = 0;
            break;
        case 4:
            if (wk->err1 != 0) {
                stat->size = wk->size;
                stat->err = wk->err1;
                stat->err1 = wk->err2;
                stat->foo = wk->foo;
                ret = -1;
            } else {
                stat->size = wk->size;
                stat->foo = wk->foo;
                ret = 3;
            }
            break;
        case 1:
        case 2:
            stat->size = wk->size;
            stat->foo = wk->foo;
            ret = 1;
            break;
        case 0:
            ret = 0;
            break;
        }
    } else {
        stat->err = 5;
        ret = -1;
    }
    FUN_8c04be6a();
    return ret;
}

Sint32 FUN_8c0a694a(GDC_DRV_STAT *stat)
{
    GDRMC_WORK *wk;
    Sint32 ret;

    if (FUN_8c04be5c() != 0)
        return 4;
    wk = FUN_8c0a67c4();
    if (wk->dma == 0) {
        if (wk->drvstat == 7)
            stat->stat = wk->stat2 = 7;
        else if (wk->drvstat == 6)
            stat->stat = wk->stat2 = 6;
        switch (wk->stat) {
        case 1:
        case 2:
            wk->stat2 = 3;
            stat->stat = 3;
            break;
        default:
            wk->stat2 = 1;
            stat->stat = 1;
            break;
        }
        stat->media = wk->media = 0x80;
        ret = 0;
    } else if (wk->dma != 0) {
        /* the field read again: a second test, its form a guess */
        wk->stat2 = 3;
        stat->stat = 3;
        stat->media = wk->media;
        ret = 0;
    } else {
        ret = 1;
    }
    FUN_8c04be6a();
    return ret;
}

void FUN_8c0a69e2(GDC_FUNC func, void *obj)
{
    GDRMC_WORK *wk;

    wk = FUN_8c0a67c4();
    *(volatile Uint32 *)(wk->reg - 0x700) = 0x4000;
    if (func != NULL)
        func(obj);
}

Sint32 FUN_8c0a6a12(GDCH gdch, Uint32 *size)
{
    GDRMC_WORK *wk;

    wk = FUN_8c0a67c4();
    if (wk->gdch != gdch || wk->stat != 4)
        return -1;
    return FUN_8c0c4312(size, wk);
}

Sint32 FUN_8c0a6a48(GDCH gdch, GDC_REQTRANSprm *prm)
{
    GDRMC_WORK *wk;

    wk = FUN_8c0a67c4();
    if (wk->gdch != gdch || wk->stat != 4)
        return -1;
    return FUN_8c0c433a(prm, wk);
}

Sint32 FUN_8c0a6a7e(GDCH gdch)
{
    GDRMC_WORK *wk;

    wk = FUN_8c0a67c4();
    if (wk->gdch != gdch)
        return -1;
    if (wk->abort != 0)
        return -1;
    switch (wk->cmd) {
    case 16:
    case 17:
    case 28:
        switch (wk->stat) {
        case 2:
        case 1:
        case 4:
            wk->abort = 1;
            break;
        }
        break;
    default:
        return -1;
    }
    return 0;
}

void FUN_8c0a6aec(void)
{
    GDRMC_WORK *wk;
    Sint32 key;

    if (FUN_8c0a7624(&key) == 0) {
        wk = FUN_8c0a67c4();
        if (*(volatile Uint32 *)(wk->reg + 0x418) == 1) {
            *(volatile Uint32 *)(wk->reg + 0x414) = 0;
            while (*(volatile Uint32 *)(wk->reg + 0x418) & 1)
                ;
            wk->dma = 0;
        }
        FUN_8c0a7668(key);
    }
}

void FUN_8c0a6b44(void)
{
    GDRMC_WORK *wk;
    Sint32 i;

    wk = FUN_8c0a67c4();
    wk->cmd = 0;
    wk->err1 = 0;
    wk->err2 = 0;
    wk->reg = FUN_8c0a67ca();
    wk->size = 0;
    wk->foo = 0;
    wk->stat2 = 0;
    wk->media = 0;
    wk->x6c = 1;
    wk->abort = 0;
    wk->transferred = 0;
    wk->gdch = 1;
    wk->dma = 0;
    wk->x80 = 0x2400;
    wk->x84 = 0x800;
    wk->attention = 0;
    wk->drvstat = 1;
    wk->x08 = 0xb06e;
    for (i = 0; i < 16; i++)
        wk->prm[i] = 0;
    for (i = 0; i < 48; i++)
        wk->nprm[i] = 0;
    wk->nprm[16] = 4;
    wk->nprm[17] = 4;
    wk->nprm[27] = 1;
    wk->nprm[28] = 2;
    wk->nprm[40] = 1;
    wk->stat = 0;
    for (;;) {
        if (wk->stat == 2) {
            wk->stat = 1;
            wk->err1 = 0;
            wk->err2 = 0;
            wk->size = 0;
            if (wk->attention == 1 && wk->cmd != 24)
                wk->err1 = 6;
            else
                FUN_8c04bca4(wk->prm, wk, wk->cmd);
            wk->stat = 3;
            wk->abort = 0;
            if (wk->err1 == 6)
                wk->attention = 1;
        }
        FUN_8c04bdac();
    }
}
