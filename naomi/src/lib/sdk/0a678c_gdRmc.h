/* 8c0a678c: NAOMI's "gdRmc" (in no leak): the GD controller's interface (gdc.h's) over the ROM board. */
#ifndef _0A678C_GDRMC_H
#define _0A678C_GDRMC_H

#include <shinobi.h>

/* From Sega's private gdc.h */
typedef long GDCH;
typedef void (*GDC_FUNC)(void *);

typedef struct {
    unsigned long err;
    unsigned long err1;
    unsigned long size;
    unsigned long foo;
} GDC_CMD_STAT;

typedef struct {
    unsigned long stat;
    unsigned long media;
} GDC_DRV_STAT;

typedef struct {
    unsigned long *buf;
    unsigned long size;
} GDC_REQTRANSprm;

/* The driver's state (our names) */
typedef struct {
    Sint32 cmd;
    Sint32 stat;
    Sint32 x08;
    /* GDC_STAT_* */
    Sint32 drvstat;
    Sint32 err1;
    Sint32 err2;
    Uint32 prm[16];
    /* 0xa05f7000 */
    volatile Uint8 *reg;
    Uint32 size;
    Uint32 foo;
    Uint32 stat2;
    Uint32 media;
    Sint32 x6c;
    Sint32 abort;
    Uint32 transferred;
    GDCH gdch;
    Sint32 dma;
    Sint32 x80;
    Sint32 x84;
    Sint32 x88;
    /* set after a GDC_ERR_UNITATTENTION */
    Sint32 attention;
    /* prm words per command */
    Uint32 nprm[48];
} GDRMC_WORK;

extern Uint32 var_8c113550;

Sint32 FUN_8c0a678c(Uint32 size);
Sint32 FUN_8c0a6794(Uint32 *dst, Uint32 *src);
GDCH FUN_8c0a67d0(Sint32 cmd, Uint32 *prm);
Sint32 FUN_8c0a684c(GDCH gdch, GDC_CMD_STAT *stat);
Sint32 FUN_8c0a694a(GDC_DRV_STAT *stat);
void FUN_8c0a69e2(GDC_FUNC func, void *obj);
Sint32 FUN_8c0a6a12(GDCH gdch, Uint32 *size);
Sint32 FUN_8c0a6a48(GDCH gdch, GDC_REQTRANSprm *prm);
Sint32 FUN_8c0a6a7e(GDCH gdch);
void FUN_8c0a6aec(void);
void FUN_8c0a6b44(void);

#endif /* _0A678C_GDRMC_H */
