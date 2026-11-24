/* @unit GroundProbe */

#include <shinobi.h>
#include "includes.h" /* TWO_PI */
#include "020b6c_ground_probe.h"
#include "020914_ground_query.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

#define CELL_SIZE 150.0f

/* Max gap between the probe's y and a candidate polygon's first vertex. */
#define HEIGHT_TOLERANCE 20.0f

/* ====================
 * Functions
 * ====================
 */

/* y is unused. */
void GroundProbeTrackPolygon_8c020b6c(GroundQueryResult *out, float x, float y, float z)
{
    GroundPoly *polys = var_activeGroundGrid_8c2264d4->polys_0x14;
    GroundVertex *verts = var_activeGroundGrid_8c2264d4->verts_0x18;
    int *slot;
    int *ids;
    int cx, cz;
    int count;
    int n;
    int last;
    int i, j;

    ids = out->vertexIds_0x08;
    n = out->count_0x0c;
    if (n != 0) {
        float pdx, pdz, dx, dz;

        slot = out->polyIdSlot_0x04;
        i = ids[n - 1];
        dx = verts[i].x - x;
        dz = verts[i].z - z;

        if (polys[*slot].attr_0x14 >= 0) {
            for (j = 0; j < n; j++, ids++) {
                float cross;

                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                cross = pdx * dz - pdz * dx;
                if (0.0f > cross) {
                    break;
                }
            }

            if (j == n) {
                goto found;
            }
        } else {
            int acc = 0;

            for (j = 0; j < n; j++, ids++) {
                float dot, cross, lenA, lenB, cosT;

                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                dot = pdx * dx + pdz * dz;
                cross = pdx * dz - pdz * dx;
                lenA = njSqrt(pdx * pdx + pdz * pdz);
                lenB = njSqrt(dx * dx + dz * dz);
                cosT = dot / (lenA * lenB);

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

    cx = (int)(x / CELL_SIZE);
    if (cx >= var_activeGroundGrid_8c2264d4->cellsX_0x00) {
        cx = var_activeGroundGrid_8c2264d4->cellsX_0x00 - 1;
    }

    cz = (int)(z / CELL_SIZE);
    if (cz >= var_activeGroundGrid_8c2264d4->cellsZ_0x04) {
        cz = var_activeGroundGrid_8c2264d4->cellsZ_0x04 - 1;
    }

    cx += cz * var_activeGroundGrid_8c2264d4->cellsX_0x00;
    slot = var_activeGroundGrid_8c2264d4->cells_0x10[cx].polyIds_0x04;
    count = var_activeGroundGrid_8c2264d4->cells_0x10[cx].count_0x00;

    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            float pdx, pdz, dx, dz;

            ids = polys[*slot].vertexIds_0x04;

            /* Skips the polygon just re-tested. */
            if (ids == out->vertexIds_0x08) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;
            last = ids[n - 1];
            dx = verts[last].x - x;
            dz = verts[last].z - z;

            if (polys[*slot].attr_0x14 >= 0) {
                for (j = 0; j < n; j++, ids++) {
                    float cross;

                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    cross = pdx * dz - pdz * dx;
                    if (0.0f > cross) {
                        break;
                    }
                }

                if (j == n) {
                    goto found;
                }
            } else {
                int acc = 0;

                for (j = 0; j < n; j++, ids++) {
                    float dot, cross, lenA, lenB, cosT;

                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    dot = pdx * dx + pdz * dz;
                    cross = pdx * dz - pdz * dx;
                    lenA = njSqrt(pdx * pdx + pdz * pdz);
                    lenB = njSqrt(dx * dx + dz * dz);
                    cosT = dot / (lenA * lenB);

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

void GroundProbeInterpolateHeight_8c020f7e(GroundQueryResult *result, NJS_POINT3 *point)
{
    float *n, *v;
    float nx, ny, nz, vx, vy, vz;

    if (result->count_0x0c == 0) {
        return;
    }

    n = &var_activeGroundGrid_8c2264d4->polys_0x14[*result->polyIdSlot_0x04].normalX_0x08;
    nx = *n++;
    ny = *n++;
    nz = *n;
    v = &var_activeGroundGrid_8c2264d4->verts_0x18[*result->vertexIds_0x08].x;
    vx = *v++;
    vy = *v++;
    vz = *v;

    if (ny != 0.0f) {
        point->y = (-(nx * (point->x - vx)) - nz * (point->z - vz)) / ny + vy;
    } else {
        point->y = vy;
    }
}

/* Unlike GroundQueryFindPolygon_8c020914, takes the cell size from the grid. */
void GroundProbeFindPolygonAtHeight_8c020fe4(GroundQueryResult *out, float x, float y, float z)
{
    GroundGrid *grid = var_activeGroundGrid_8c2264d4;
    GroundPoly *polys = grid->polys_0x14;
    GroundVertex *verts = grid->verts_0x18;
    int *slot;
    int *ids;
    int cx, cz;
    int count;
    int n;
    int last;
    int i, j;

    cx = (int)(x / grid->cellSizeX_0x08);
    if (cx >= grid->cellsX_0x00) {
        cx = grid->cellsX_0x00 - 1;
    }

    cz = (int)(z / grid->cellSizeZ_0x0c);
    if (cz >= grid->cellsZ_0x04) {
        cz = grid->cellsZ_0x04 - 1;
    }

    /* Original: only the upper bound is clamped. */
    cx += cz * grid->cellsX_0x00;
    slot = grid->cells_0x10[cx].polyIds_0x04;
    count = grid->cells_0x10[cx].count_0x00;

    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            float pdx, pdz, dx, dz;

            ids = polys[*slot].vertexIds_0x04;
            if (fabsf(verts[ids[0]].y - y) > HEIGHT_TOLERANCE) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;
            last = ids[n - 1];
            dx = verts[last].x - x;
            dz = verts[last].z - z;

            if (polys[*slot].attr_0x14 >= 0) {
                dx = verts[last].x - x;
                dz = verts[last].z - z;

                for (j = 0; j < n; j++, ids++) {
                    pdz = dz;
                    pdx = dx;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    if (0.0f > pdx * dz - pdz * dx) {
                        break;
                    }
                }

                if (j == n) {
                    goto found;
                }
            } else {
                int acc = 0;

                for (j = 0; j < n; j++, ids++) {
                    float dot, cross, lenA, lenB, cosT;

                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    dot = pdx * dx + pdz * dz;
                    cross = pdx * dz - pdz * dx;
                    lenA = njSqrt(pdx * pdx + pdz * pdz);
                    lenB = njSqrt(dx * dx + dz * dz);
                    cosT = dot / (lenA * lenB);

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

void GroundProbeTrackPolygonAtHeight_8c021290(GroundQueryResult *out, float x, float y, float z)
{
    GroundPoly *polys = var_activeGroundGrid_8c2264d4->polys_0x14;
    GroundVertex *verts = var_activeGroundGrid_8c2264d4->verts_0x18;
    int n = out->count_0x0c;
    int *ids = out->vertexIds_0x08;
    int *slot;
    int cx, cz;
    int count;
    int last;
    int i, j;

    if (n != 0) {
        float pdx, pdz, dx, dz;

        slot = out->polyIdSlot_0x04;
        i = ids[n - 1];
        dx = verts[i].x - x;
        dz = verts[i].z - z;

        if (polys[*slot].attr_0x14 >= 0) {
            for (j = 0; j < n; j++, ids++) {
                float cross;

                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                cross = pdx * dz - pdz * dx;
                if (0.0f > cross) {
                    break;
                }
            }

            if (j == n) {
                goto found;
            }
        } else {
            int acc = 0;

            for (j = 0; j < n; j++, ids++) {
                float dot, cross, lenA, lenB, cosT;

                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                dot = pdx * dx + pdz * dz;
                cross = pdx * dz - pdz * dx;
                lenA = njSqrt(pdx * pdx + pdz * pdz);
                lenB = njSqrt(dx * dx + dz * dz);
                cosT = dot / (lenA * lenB);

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

    /* Skips the polygon just re-tested. */
    cx = (int)(x / var_activeGroundGrid_8c2264d4->cellSizeX_0x08);
    if (cx >= var_activeGroundGrid_8c2264d4->cellsX_0x00) {
        cx = var_activeGroundGrid_8c2264d4->cellsX_0x00 - 1;
    }

    cz = (int)(z / var_activeGroundGrid_8c2264d4->cellSizeZ_0x0c);
    if (cz >= var_activeGroundGrid_8c2264d4->cellsZ_0x04) {
        cz = var_activeGroundGrid_8c2264d4->cellsZ_0x04 - 1;
    }

    cx = cx + cz * var_activeGroundGrid_8c2264d4->cellsX_0x00;
    slot = var_activeGroundGrid_8c2264d4->cells_0x10[cx].polyIds_0x04;
    count = var_activeGroundGrid_8c2264d4->cells_0x10[cx].count_0x00;

    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            float pdx, pdz, dx, dz;

            ids = polys[*slot].vertexIds_0x04;
            if (fabsf(verts[ids[0]].y - y) > HEIGHT_TOLERANCE) {
                continue;
            }

            if (ids == out->vertexIds_0x08) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

            if (polys[*slot].attr_0x14 >= 0) {
                last = ids[n - 1];
                dx = verts[last].x - x;
                dz = verts[last].z - z;

                for (j = 0; j < n; j++, ids++) {
                    float cross;

                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    cross = pdx * dz - pdz * dx;
                    if (0.0f > cross) {
                        break;
                    }
                }

                if (j == n) {
                    goto found;
                }
            } else {
                int acc = 0;

                last = ids[n - 1];
                dx = verts[last].x - x;
                dz = verts[last].z - z;

                for (j = 0; j < n; j++, ids++) {
                    float dot, cross, lenA, lenB, cosT;

                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    dot = pdx * dx + pdz * dz;
                    cross = pdx * dz - pdz * dx;
                    lenA = njSqrt(pdx * pdx + pdz * pdz);
                    lenB = njSqrt(dx * dx + dz * dz);
                    cosT = dot / (lenA * lenB);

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
