/* 8c049b60: a NAOMI-only unit, still asm (naomi/asm/049b60.src). */
#ifndef _049B60_H
#define _049B60_H

#include "version.h"

#if NAOMI_CHANGE_ATTRACT_GUIDE
int FUN_8c0499c4(int arg0, int arg1);
#endif

#if NAOMI_CHANGE_ARCADE_IO
/* GameMain's first and last I/O calls each frame. */
void FUN_8c049bf0(void);
void FUN_8c049cec(void);
#endif

#endif /* _049B60_H */
