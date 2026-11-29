/* 8c0275ac: NAOMI-only, draws the entries of quad-texture sprite sheets. */
#ifndef _0275AC_QUAD_SPRITE_H
#define _0275AC_QUAD_SPRITE_H

#include <shinobi.h>
#include "version.h"

#if NAOMI_CHANGE_QUAD_SPRITE_SHEETS
/* An entry of a sheet's .bin (whose words are byte offsets to the entries). */
typedef struct {
    Uint32 field_0x00;
    Uint16 width_0x04;
    Uint16 height_0x06;
    /* u1, v1, u2, v2 of each UV set */
    Float uvs_0x08[1][4];
} QuadSpriteEntry;

typedef struct {
    Uint32 *sheet_0x00;
    int sprite_0x04;
    int uv_0x08;
    Float x_0x0c;
    Float y_0x10;
    Float z_0x14;
    /* added on every side */
    Float padX_0x18;
    Float padY_0x1c;
} QuadSpritePadded;

void QuadSpriteDrawPadded_8c0275ac(QuadSpritePadded *sprite);
/* Draws entry `sprite` of `sheet` with its UV set `uv`. */
void QuadSpriteDraw_8c027660(Uint32 *sheet, int sprite, int uv, float x, float y, float z);
#endif

#endif /* _0275AC_QUAD_SPRITE_H */
