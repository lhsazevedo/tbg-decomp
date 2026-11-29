/* 8c0475c4: a NAOMI-only unit, still asm (naomi/asm/0475c4.src). */
#ifndef _0475C4_H
#define _0475C4_H

#include "version.h"

#if NAOMI_CHANGE_BOOT_RANDOM_SEED
/* A word of the system's; GameInit seeds the random numbers with it. */
int FUN_8c048f4c(void);
#endif

#endif /* _0475C4_H */
