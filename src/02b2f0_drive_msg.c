/* @unit DriveMsg */

#include <shinobi.h>
#include "includes.h" /* STATIC */

#include "02b2f0_drive_msg.h"
#include "014f54_sprite.h"
#include "02b464_grading.h"
#include "1ba1c8_globals.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Banner glyphs and 0129cc_game.c's MARK_* sprites share
 * var_markTexlist_8c1bc418: a 16x16 grid of 32x32 cells, an id's low nibble
 * picking the column and the high nibble the row. What 0x78 depicts is
 * unverified. */
#define GLYPH_SIZE        32.0f
#define ATLAS_CELLS       16
#define CELL_UV           0.0625f
#define GLYPH_Z           0.82644623f
#define MARK_RUN_PASSED   0x78
#define MARK_Z_RUN_PASSED -1.16f

#define MSG_SLOTS ((int)(sizeof(var_driveMsgQueue_8c228564) / \
                         sizeof(var_driveMsgQueue_8c228564[0])))

/* Newest slot's top edge; each older one sits a row above. */
#define FIRST_ROW_Y 192.0f

/* ====================
 * Non-initialized Globals
 * ====================
 */

DriveMsgSlot var_driveMsgQueue_8c228564[4];

/* ====================
 * Functions
 * ====================
 */

STATIC void drawMsgGlyphRow_8c02b2f0(float x, float y, int *ids, int count)
{
    NJS_QUAD_TEXTURE q;

    q.y1 = y;
    q.y2 = y + GLYPH_SIZE;

    for (; count > 0; count--, ids++) {
        int id = *ids;

        q.x1 = x;
        x += GLYPH_SIZE;
        q.x2 = x;

        q.u1 = (float)(id & 0xf) / ATLAS_CELLS;
        q.u2 = q.u1 + CELL_UV;

        /* Masked, not shifted, so the row still carries its factor of 16. */
        q.v1 = (float)(id & ~0xf) / (ATLAS_CELLS * ATLAS_CELLS);
        q.v2 = q.v1 + CELL_UV;

        njDrawQuadTexture(&q, GLYPH_Z);
    }
}

void DriveMsgDraw_8c02b388(int unused)
{
    NJS_QUAD_TEXTURE q; /* unused; the original reserves its frame */
    int i;
    float y;

    if (var_runState_8c2285c4.runPassed_0x04 == 0) {
        njSetTexture(var_markTexlist_8c1bc418);
        njQuadTextureStart(1);
        njSetQuadTextureG(0x0a8d, 0xffffffff);

        for (i = 0, y = FIRST_ROW_Y; i < MSG_SLOTS; i++, y -= GLYPH_SIZE) {
            DriveMsgSlot *slot = &var_driveMsgQueue_8c228564[i];
            if (slot->holdFrames != 0) {
                drawMsgGlyphRow_8c02b2f0(slot->x, y, slot->ids, slot->revealed);
            }
        }

        njQuadTextureEnd();
    } else {
        /* &var_markTexlist_8c1bc418 is the mark ResourceGroup's own address,
         * not a cast of its value -- see 1ba1c8_globals.h. */
        SpriteDraw_8c014f54(0.0f, 0.0f, MARK_Z_RUN_PASSED,
                            (ResourceGroup *)&var_markTexlist_8c1bc418,
                            MARK_RUN_PASSED);
    }
}
