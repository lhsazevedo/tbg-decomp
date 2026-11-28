/* @unit Sprite */
/* 8c014f54 */
#include <shinobi.h>
#include "014f54_sprite.h"
#include "includes.h" /* NM_STATIC */

/* ====================
 * Functions
 * ====================
 */

void SpriteDraw_8c014f54(
    float x,
    float y,
    float priority,
    ResourceGroup *resource_group,
    Sint32 texture_id
) {
    ResourceGroupSpriteEntry *sprite_entry;
    int *dat_section_base;
    int i;
    NJS_SPRITE sprite;

    /* 2000 means the font group, whose contents_0x08 is the sprite entry
     * itself rather than a table of offsets to one. */
    if (texture_id == 2000) {
        sprite_entry =
            (ResourceGroupSpriteEntry *) resource_group->contents_0x08;
    } else {
#ifdef MATCHING
        /* Integer arithmetic: a subscript would load through @(r0,Rn). */
        int table = (int) resource_group->contents_0x08;
        sprite_entry = (ResourceGroupSpriteEntry *) (table + *(int *) (table + texture_id * 4) * 4);
#else
        int *offset_table = resource_group->contents_0x08;
        int offset = offset_table[texture_id];
        sprite_entry = (ResourceGroupSpriteEntry *) &offset_table[offset];
#endif
    }

    sprite.tlist = resource_group->tlist_0x00;
    sprite.tanim = resource_group->tanim_0x04;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;

    for (i = 0; sprite_entry[i].sprite_no_0x00 != -1; i++) {
        sprite.p.x = x + sprite_entry[i].x_0x04;
        sprite.p.y = y + sprite_entry[i].y_0x08;

        njDrawSprite2D(
            &sprite, sprite_entry[i].sprite_no_0x00, priority, NJD_SPRITE_ALPHA
        );

        priority += .0001f;
    }
}

/* Unreferenced. Draws at step/total of the way from start to end. */
NM_STATIC void drawSpriteLerp_8c014ff6(
    float start_x,
    float start_y,
    float priority,
    float end_x,
    float end_y,
    int total,
    int step,
    ResourceGroup *res_group,
    int texture_id
){
    float x;
    float y;

    x = (end_x - start_x) / total;
    y = end_y - start_y;
    x = start_x + step * x;
    y = start_y + step * (y / total);

    SpriteDraw_8c014f54(x, y, priority, res_group, texture_id);
}

#if NAOMI_CHANGE_QUAD_SPRITE_SHEETS
/* sheet: byte offsets to the entries; an entry is 4 bytes, the size, then its
   UVs. */
QuadSpriteSize SpriteGetQuadSize_8c027570(Uint32 *sheet, int sprite_no) {
    Uint16 *entry = (Uint16 *) ((char *) sheet + sheet[sprite_no] / 4 * 4);
    QuadSpriteSize size;

    size.width_0x00 = entry[2];
    size.height_0x02 = entry[3];
    return size;
}
#endif
