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
    GroundGrid *grid = var_activeGroundGrid_8c2264d4;
    GroundPoly *polys = grid->polys_0x14;
    GroundVertex *verts = grid->verts_0x18;
    int n = out->count_0x0c;
    int *ids = out->vertexIds_0x08;
    int *slot;
    GroundCell *cell;
    int cx, cz;
    int count;
    int i, j;

    if (n != 0) {
        float dx, dz, pdx, pdz;

        slot = out->polyIdSlot_0x04;
        dx = verts[ids[n - 1]].x - x;
        dz = verts[ids[n - 1]].z - z;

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

                dot = pdz * dz + pdx * dx;
                cross = pdx * dz - pdz * dx;
                lenA = njSqrt(pdx * pdx + pdz * pdz);
                lenB = njSqrt(dz * dz + dx * dx);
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
    grid = var_activeGroundGrid_8c2264d4;

    cx = (int)(x / CELL_SIZE);
    if (cx >= grid->cellsX_0x00) {
        cx = grid->cellsX_0x00 - 1;
    }

    cz = (int)(z / CELL_SIZE);
    if (cz >= grid->cellsZ_0x04) {
        cz = grid->cellsZ_0x04 - 1;
    }

    cell = &grid->cells_0x10[cz * grid->cellsX_0x00 + cx];
    count = cell->count_0x00;
    slot = cell->polyIds_0x04;

    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            float dx, dz, pdx, pdz;

            ids = polys[*slot].vertexIds_0x04;
            if (ids == out->vertexIds_0x08) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;
            dx = verts[ids[n - 1]].x - x;
            dz = verts[ids[n - 1]].z - z;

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

                    dot = pdz * dz + pdx * dx;
                    cross = pdx * dz - pdz * dx;
                    lenA = njSqrt(pdx * pdx + pdz * pdz);
                    lenB = njSqrt(dz * dz + dx * dx);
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

void GroundProbeInterpolateHeight_8c020f7e(GroundQueryResult *result, float *point)
{
    GroundGrid *grid;
    GroundPoly *poly;
    GroundVertex *v0;
    float nx, ny, nz, vx, vy, vz;

    if (result->count_0x0c == 0) {
        return;
    }

    grid = var_activeGroundGrid_8c2264d4;
    poly = &grid->polys_0x14[*result->polyIdSlot_0x04];
    v0 = &grid->verts_0x18[*result->vertexIds_0x08];
    vx = v0->x;
    vy = v0->y;
    vz = v0->z;
    nx = poly->normalX_0x08;
    ny = poly->normalY_0x0c;
    nz = poly->normalZ_0x10;

    if (ny != 0.0f) {
        point[1] = (-(nx * (point[0] - vx)) - nz * (point[2] - vz)) / ny + vy;
    } else {
        point[1] = vy;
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
            float dx, dz, pdx, pdz;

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
                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    pdz *= dx;
                    pdx *= dz;
                    if (0.0f > pdx - pdz) {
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
    GroundGrid *grid = var_activeGroundGrid_8c2264d4;
    GroundPoly *polys = grid->polys_0x14;
    GroundVertex *verts = grid->verts_0x18;
    int n = out->count_0x0c;
    int *ids = out->vertexIds_0x08;
    int *slot;
    GroundCell *cell;
    int cx, cz;
    int count;
    int *last;
    int i, j;

    if (n != 0) {
        float dx, dz, pdx, pdz;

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

                dot = pdz * dz + pdx * dx;
                cross = pdx * dz - pdz * dx;
                lenA = njSqrt(pdx * pdx + pdz * pdz);
                lenB = njSqrt(dz * dz + dx * dx);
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
    grid = var_activeGroundGrid_8c2264d4;

    cx = (int)(x / grid->cellSizeX_0x08);
    if (cx >= grid->cellsX_0x00) {
        cx = grid->cellsX_0x00 - 1;
    }

    cz = (int)(z / grid->cellSizeZ_0x0c);
    if (cz >= grid->cellsZ_0x04) {
        cz = grid->cellsZ_0x04 - 1;
    }

    cx += cz * grid->cellsX_0x00;
    cell = &grid->cells_0x10[cx];
    slot = cell->polyIds_0x04;
    count = cell->count_0x00;

    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            float dx, dz, pdx, pdz;

            ids = polys[*slot].vertexIds_0x04;
            if (fabsf(verts[ids[0]].y - y) > HEIGHT_TOLERANCE) {
                continue;
            }

            if (ids == out->vertexIds_0x08) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;
            last = &ids[n - 1];

            if (polys[*slot].attr_0x14 >= 0) {
                dx = verts[*last].x - x;
                dz = verts[*last].z - z;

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

                dx = verts[*last].x - x;
                dz = verts[*last].z - z;

                for (j = 0; j < n; j++, ids++) {
                    float dot, cross, lenA, lenB, cosT;

                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    dot = pdz * dz + pdx * dx;
                    cross = pdx * dz - pdz * dx;
                    lenA = njSqrt(pdx * pdx + pdz * pdz);
                    lenB = njSqrt(dz * dz + dx * dx);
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
