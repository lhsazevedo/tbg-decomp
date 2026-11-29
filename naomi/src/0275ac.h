/* 8c0275ac: a NAOMI-only unit, still asm (naomi/asm/0275ac.src). */
#ifndef _0275AC_H
#define _0275AC_H

#include "version.h"

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
/* Draws entry `sprite` of a quad-texture sheet's .bin with UV set `uv`. */
void FUN_8c027660(void *sheet, int sprite, int uv, float x, float y, float z);
#endif

#endif /* _0275AC_H */
