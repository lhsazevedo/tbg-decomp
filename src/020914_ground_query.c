/* @unit GroundQuery */

#include <shinobi.h>
#include "includes.h" /* TWO_PI */
#include "020914_ground_query.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

#define CELL_SIZE 150.0f

/* ====================
 * Non-initialized Globals
 * ====================
 */

GroundGrid* var_activeGroundGrid_8c2264d4;

/* ====================
 * Functions
 * ====================
 */

void GroundQueryFindPolygon_8c020914(GroundQueryResult *out, float x, float y, float z)
{
    GroundPoly *polys = var_activeGroundGrid_8c2264d4->polys_0x14;
    GroundVertex *verts = var_activeGroundGrid_8c2264d4->verts_0x18;
    int *slot;
    int *ids;
    int cx, cz;
    int count;
    int i, j, n;
    int last;
    int acc;
    float pdx, pdz, dx, dz;
    float dot, cross, cosT;
    float len1, len2;

    cx = (int)(x / CELL_SIZE);
    if (cx >= var_activeGroundGrid_8c2264d4->cellsX_0x00) {
        cx = var_activeGroundGrid_8c2264d4->cellsX_0x00 - 1;
    }

    cz = (int)(z / CELL_SIZE);
    if (cz >= var_activeGroundGrid_8c2264d4->cellsZ_0x04) {
        cz = var_activeGroundGrid_8c2264d4->cellsZ_0x04 - 1;
    }

    /* Original: only the upper bound is clamped. */
    cx += cz * var_activeGroundGrid_8c2264d4->cellsX_0x00;
    slot = var_activeGroundGrid_8c2264d4->cells_0x10[cx].polyIds_0x04;
    count = var_activeGroundGrid_8c2264d4->cells_0x10[cx].count_0x00;

    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            n = polys[*slot].vertexCount_0x00;
            ids = polys[*slot].vertexIds_0x04;

            last = ids[n - 1];
            dx = verts[last].x - x;
            dz = verts[last].z - z;

            if (polys[*slot].attr_0x14 >= 0) {
                for (j = 0; j < n; j++, ids++) {
                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    pdz *= dx;
                    pdx *= dz;
                    pdz = pdx - pdz;
                    if (0.0f > pdz) {
                        break;
                    }
                }

                if (j == n) {
                    goto found;
                }
            } else {
                acc = 0;
                for (j = 0; j < n; j++, ids++) {
                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    dot = pdx * dx + pdz * dz;
                    cross = pdx * dz - pdz * dx;
                    len1 = njSqrt(pdx * pdx + pdz * pdz);
                    len2 = njSqrt(dx * dx + dz * dz);
                    cosT = dot / (len1 * len2);

                    if (cosT > 1.0f) {
                        cosT = 1.0f;
                    } else if (-1.0f > cosT) {
                        cosT = -1.0f;
                    }

                    if (cross >= 0.0f) {
                        acc += (int)(acosf(cosT) * 65536.0f / TWO_PI);
                    } else {
                        acc -= (int)(acosf(cosT) * 65536.0f / TWO_PI);
                    }
                }

                if (acc > 0x8000) {
                    goto found;
                }
            }
        }
    }

    out->vertexIds_0x08 = 0;
    out->count_0x0c = 0;
    return;

found:
    out->attr_0x00 = polys[*slot].attr_0x14 & 0x7fffffff;
    out->polyIdSlot_0x04 = slot;
    out->vertexIds_0x08 = polys[*slot].vertexIds_0x04;
    out->count_0x0c = n;
}
