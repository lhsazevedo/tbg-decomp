/* @unit AttrQuery */

#include <shinobi.h>
#include "includes.h" /* TWO_PI */

#include "02e51c_attr_query.h"
#include "026710_traffic.h"  /* TrafficEntry */
#include "1ba1c8_globals.h"

/* ====================
 * Type Declarations
 * ====================
 */

#define CELL_SIZE 150.0f

/* Max gap between a candidate's first-vertex y and the query y. */
#define HEIGHT_TOLERANCE 20.0f

/* =======================
 * Non-initialized Globals
 * =======================
 */

AttrGrid *var_activeAttrGrid_8c228b3c;


/* ====================
 * Functions
 * ====================
 */

void *AttrQueryFindConvexPolygon_8c02e51c(AttrQueryResult *out, float x, float y, float z)
{
    AttrPoly *polys = var_activeAttrGrid_8c228b3c->polys_0x14;
    AttrVertex *verts = var_activeAttrGrid_8c228b3c->verts_0x18;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    int last;

    n = out->count;
    if (n != 0) {
        float pdx, pdz, dx, dz;

        slot = out->slot;
        ids = out->vertexIds;

        i = ids[n - 1];
        dx = verts[i].x - x;
        dz = verts[i].z - z;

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
    }

    cx = (int)(x / CELL_SIZE);
    if (cx >= var_activeAttrGrid_8c228b3c->cellsX_0x00) {
        cx = var_activeAttrGrid_8c228b3c->cellsX_0x00 - 1;
    }

    cz = (int)(z / CELL_SIZE);
    if (cz >= var_activeAttrGrid_8c228b3c->cellsZ_0x04) {
        cz = var_activeAttrGrid_8c228b3c->cellsZ_0x04 - 1;
    }

    cx += cz * var_activeAttrGrid_8c228b3c->cellsX_0x00;
    slot = var_activeAttrGrid_8c228b3c->cells_0x10[cx].polyIds_0x04;
    count = var_activeAttrGrid_8c228b3c->cells_0x10[cx].count_0x00;
    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            float pdx, pdz, dx, dz;

            ids = polys[*slot].vertexIds_0x04;
            if (ids == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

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
        }
    }

    out->vertexIds = 0;
    out->count = 0;
    return 0;

found:
    out->slot = slot;
    out->vertexIds = polys[*slot].vertexIds_0x04;
    out->count = n;
    return &polys[*slot].attr_0x08;
}

void *AttrQueryFindPolygon_8c02e69c(AttrQueryResult *out, float x, float y, float z)
{
    AttrPoly *polys = var_activeAttrGrid_8c228b3c->polys_0x14;
    AttrVertex *verts = var_activeAttrGrid_8c228b3c->verts_0x18;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    int last;
    int acc;
    float pdx, pdz, dx, dz;
    float dot, cross, cosT;
    float len1, len2;

    /* A re-test hit leaves *out as is, unlike the convex-only variants. */
    n = out->count;
    if (n != 0) {
        slot = out->slot;
        ids = out->vertexIds;

        i = ids[n - 1];
        dx = verts[i].x - x;
        dz = verts[i].z - z;

        if (polys[*slot].shapeFlag_0x10 != 0) {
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
                return &polys[*slot].attr_0x08;
            }
        } else {
            for (j = 0; j < n; j++, ids++) {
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
                return &polys[*slot].attr_0x08;
            }
        }
    }

    cx = (int)(x / CELL_SIZE);
    if (cx >= var_activeAttrGrid_8c228b3c->cellsX_0x00) {
        cx = var_activeAttrGrid_8c228b3c->cellsX_0x00 - 1;
    }

    cz = (int)(z / CELL_SIZE);
    if (cz >= var_activeAttrGrid_8c228b3c->cellsZ_0x04) {
        cz = var_activeAttrGrid_8c228b3c->cellsZ_0x04 - 1;
    }

    cx = cx + cz * var_activeAttrGrid_8c228b3c->cellsX_0x00;
    slot = var_activeAttrGrid_8c228b3c->cells_0x10[cx].polyIds_0x04;
    count = var_activeAttrGrid_8c228b3c->cells_0x10[cx].count_0x00;
    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            ids = polys[*slot].vertexIds_0x04;
            if (ids == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

            last = ids[n - 1];
            dx = verts[last].x - x;
            dz = verts[last].z - z;

            if (polys[*slot].shapeFlag_0x10 != 0) {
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
            } else {
                for (j = 0; j < n; j++, ids++) {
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
            }
        }
    }

    out->vertexIds = 0;
    out->count = 0;
    return 0;

found:
    out->slot = slot;
    out->vertexIds = polys[*slot].vertexIds_0x04;
    out->count = n;
    return &polys[*slot].attr_0x08;
}

/* The re-test of the previous hit skips the height check. */
void *AttrQueryFindConvexPolygonAtHeight_8c02eab4(AttrQueryResult *out, float x, float y, float z)
{
    AttrPoly *polys = var_activeAttrGrid_8c228b3c->polys_0x14;
    AttrVertex *verts = var_activeAttrGrid_8c228b3c->verts_0x18;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    int last;

    n = out->count;
    if (n != 0) {
        float pdx, pdz, dx, dz;

        slot = out->slot;
        ids = out->vertexIds;

        i = ids[n - 1];
        dx = verts[i].x - x;
        dz = verts[i].z - z;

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
    }

    cx = (int)(x / CELL_SIZE);
    if (cx >= var_activeAttrGrid_8c228b3c->cellsX_0x00) {
        cx = var_activeAttrGrid_8c228b3c->cellsX_0x00 - 1;
    }

    cz = (int)(z / CELL_SIZE);
    if (cz >= var_activeAttrGrid_8c228b3c->cellsZ_0x04) {
        cz = var_activeAttrGrid_8c228b3c->cellsZ_0x04 - 1;
    }

    cx += cz * var_activeAttrGrid_8c228b3c->cellsX_0x00;
    slot = var_activeAttrGrid_8c228b3c->cells_0x10[cx].polyIds_0x04;
    count = var_activeAttrGrid_8c228b3c->cells_0x10[cx].count_0x00;
    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            float pdx, pdz, dx, dz;

            ids = polys[*slot].vertexIds_0x04;
            if (fabsf(verts[ids[0]].y - y) > HEIGHT_TOLERANCE) {
                continue;
            }
            if (ids == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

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
        }
    }

    out->vertexIds = 0;
    out->count = 0;
    return 0;

found:
    out->slot = slot;
    out->vertexIds = polys[*slot].vertexIds_0x04;
    out->count = n;
    return &polys[*slot].attr_0x08;
}

/* The re-test of the previous hit skips the height check. */
void *AttrQueryFindPolygonAtHeight_8c02ec50(AttrQueryResult *out, float x, float y, float z)
{
    AttrPoly *polys = var_activeAttrGrid_8c228b3c->polys_0x14;
    AttrVertex *verts = var_activeAttrGrid_8c228b3c->verts_0x18;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    int last;
    int acc;
    float pdx, pdz, dx, dz;
    float dot, cross, cosT;
    float len1, len2;

    /* A re-test hit leaves *out as is, unlike the convex-only variants. */
    n = out->count;
    if (n != 0) {
        slot = out->slot;
        ids = out->vertexIds;

        i = ids[n - 1];
        dx = verts[i].x - x;
        dz = verts[i].z - z;

        if (polys[*slot].shapeFlag_0x10 != 0) {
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
                return &polys[*slot].attr_0x08;
            }
        } else {
            for (j = 0; j < n; j++, ids++) {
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
                return &polys[*slot].attr_0x08;
            }
        }
    }

    cx = (int)(x / CELL_SIZE);
    if (cx >= var_activeAttrGrid_8c228b3c->cellsX_0x00) {
        cx = var_activeAttrGrid_8c228b3c->cellsX_0x00 - 1;
    }

    cz = (int)(z / CELL_SIZE);
    if (cz >= var_activeAttrGrid_8c228b3c->cellsZ_0x04) {
        cz = var_activeAttrGrid_8c228b3c->cellsZ_0x04 - 1;
    }

    cx += cz * var_activeAttrGrid_8c228b3c->cellsX_0x00;
    slot = var_activeAttrGrid_8c228b3c->cells_0x10[cx].polyIds_0x04;
    count = var_activeAttrGrid_8c228b3c->cells_0x10[cx].count_0x00;
    if (count != 0) {
        for (i = 0; i < count; i++, slot++) {
            ids = polys[*slot].vertexIds_0x04;
            if (fabsf(verts[ids[0]].y - y) > HEIGHT_TOLERANCE) {
                continue;
            }
            if (ids == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

            last = ids[n - 1];
            dx = verts[last].x - x;
            dz = verts[last].z - z;

            if (polys[*slot].shapeFlag_0x10 != 0) {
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
            } else {
                for (j = 0; j < n; j++, ids++) {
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
            }
        }
    }

    out->vertexIds = 0;
    out->count = 0;
    return 0;

found:
    out->slot = slot;
    out->vertexIds = polys[*slot].vertexIds_0x04;
    out->count = n;
    return &polys[*slot].attr_0x08;
}

int AttrQueryRegionOccupied_8c02f08a(Task *self, int id)
{
    Task *t;
    TrafficEntry *e;

    for (t = var_tasks_8c1bac28; t->action != NULL; t++) {
        if ((void *)t->action != (void *)-1 && t != self) {
            e = (TrafficEntry *)t->state;
            if (e->signalId_0x410 == id) {
                return 1;
            }
        }
    }

    if (var_busState_8c1bb9d0.fallbackTaskMatchId_0x3a0 == id) {
        return 1;
    }

    return 0;
}
