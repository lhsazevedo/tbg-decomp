/* 8c0475c4: a NAOMI-only unit, still asm (naomi/asm/0475c4.src). */
#ifndef _0475C4_H
#define _0475C4_H

#include <shinobi.h>
#include "version.h"

#if NAOMI_CHANGE_ATTRACT_GUIDE
int FUN_8c0499c4(int arg0, int arg1);
#endif

/* A word of the system's; GameInit seeds the random numbers with it. */
int FUN_8c048f4c(void);

/* coin's */
extern Uint8 var_8c25266c;
extern int var_8c252670;
int FUN_8c048222(void);
Uint32 *FUN_8c049ad4(void);
int FUN_8c049ada(Uint32 bits, Uint32 *coins);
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

/* cabinet's */
extern Uint8 var_8c252661;
int FUN_8c04801c(void);
void FUN_8c048076(void);
void FUN_8c0480d6(char *mainId, char *romId);
void FUN_8c04826e(int offset, void *dst, int size);
void FUN_8c0487f8(void);
/* The system's settings; field_0x04 is a sound mode (cabinet's volumes). */
typedef struct {
    int field_0x00;
    int field_0x04;
} SystemSettings;

SystemSettings *FUN_8c048f02(void);
void FUN_8c0493ca(void);
void FUN_8c0496bc(void);
int FUN_8c049830(int size, void *dst);
void FUN_8c04984e(void);
void FUN_8c049870(void);
void FUN_8c04988c(int *credits);
int FUN_8c049988(void);

#endif /* _0475C4_H */
