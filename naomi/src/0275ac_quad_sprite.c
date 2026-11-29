/* @unit QuadSprite */
/* 8c0275ac: NAOMI-only. */
#include <shinobi.h>
#include "0275ac_quad_sprite.h"

/* ====================
 * Functions
 * ====================
 */

void QuadSpriteDrawPadded_8c0275ac(QuadSpritePadded *sprite) {
    Uint32 *sheet = sprite->sheet_0x00;
    QuadSpriteEntry *entry = (QuadSpriteEntry *) ((char *) sheet + sheet[sprite->sprite_0x04] / 4 * 4);
    Float (*uvs)[4] = entry->uvs_0x08;
    NJS_QUAD_TEXTURE q;

    q.x1 = sprite->x_0x0c - sprite->padX_0x18;
    q.x2 = sprite->x_0x0c + entry->width_0x04 + sprite->padX_0x18;
    q.y1 = sprite->y_0x10 - sprite->padY_0x1c;
    q.y2 = sprite->y_0x10 + entry->height_0x06 + sprite->padY_0x1c;
    q.u1 = uvs[sprite->uv_0x08][0];
    q.u2 = uvs[sprite->uv_0x08][2];
    q.v1 = uvs[sprite->uv_0x08][1];
    q.v2 = uvs[sprite->uv_0x08][3];
    njDrawQuadTexture(&q, sprite->z_0x14);
}

void QuadSpriteDraw_8c027660(Uint32 *sheet, int sprite, int uv, float x, float y, float z) {
    QuadSpriteEntry *entry = (QuadSpriteEntry *) ((char *) sheet + sheet[sprite] / 4 * 4);
    Float (*uvs)[4] = entry->uvs_0x08;
    NJS_QUAD_TEXTURE q;

    q.x1 = x;
    q.x2 = x + entry->width_0x04;
    q.y1 = y;
    q.y2 = y + entry->height_0x06;
    q.u1 = uvs[uv][0];
    q.u2 = uvs[uv][2];
    q.v1 = uvs[uv][1];
    q.v2 = uvs[uv][3];
    njDrawQuadTexture(&q, z);
}
