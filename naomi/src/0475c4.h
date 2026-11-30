/* 8c0475c4: a NAOMI-only unit, still asm (naomi/asm/0475c4.src). */
#ifndef _0475C4_H
#define _0475C4_H

#include <shinobi.h>
#include "version.h"

#if NAOMI_CHANGE_ATTRACT_GUIDE
int FUN_8c0499c4(int arg0, int arg1);
#endif

#if NAOMI_CHANGE_BOOT_RANDOM_SEED
/* A word of the system's; GameInit seeds the random numbers with it. */
int FUN_8c048f4c(void);
#endif

/* coin's */
extern Uint8 var_8c25266c;
extern int var_8c252670;
int FUN_8c048222(void);
int *FUN_8c049ad4(void);
int FUN_8c049ada(int bits, int *coins);
void FUN_8c049afe(void);
void FUN_8c049b22(void);

/* jvs's: the JVS link (port, node, length, data) */
void FUN_8c048fb8(void);
void FUN_8c049032(int port, int node, int len, void *data);
void FUN_8c0490c0(int port);
void *FUN_8c0490f6(int port);
void *FUN_8c049128(int port, int node, int len, void *data);
void *FUN_8c0491e6(int port, int count, int len, void *data);
void FUN_8c0492be(int node, int len, void *data);
void FUN_8c049326(int port, int node, int len, void *data);

#endif /* _0475C4_H */
