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

typedef struct {
    float x, y, z;
} AttrVertex;

/* The polygons whose footprint touches this cell. */
typedef struct {
    int count_0x00;
    int *polyIds_0x04;
} AttrCell;

/* No plane normal: only used for flat (x, z) containment tests. */
typedef struct {
    int vertexCount_0x00;
    int *vertexIds_0x04;
    int attr_0x08;
    int field_0x0c;
    int shapeFlag_0x10;     /* 0 = convex (cross-product test), else concave (angle-sum test) */
    int field_0x14;
} AttrPoly;

typedef struct {
    int cellsX_0x00;
    int cellsZ_0x04;
    int field_0x08;
    int field_0x0c;
    AttrCell *cells_0x10;
    AttrPoly *polys_0x14;
    AttrVertex *verts_0x18;
} AttrGrid;

/* count == 0 is a miss. */
typedef struct {
    int *slot;
    int *vertexIds;
    int count;
} AttrQueryResult;

#define CELL_SIZE 150.0f

/* Max gap between a candidate's first-vertex y and the query y. */
#define HEIGHT_TOLERANCE 20.0f

/* =======================
 * Non-initialized Globals
 * =======================
 */

void *var_activeAttrGrid_8c228b3c;


/* ====================
 * Functions
 * ====================
 */

void *AttrQueryFindConvexPolygon_8c02e51c(void *outParam, float x, float y, float z)
{
    AttrQueryResult *out = (AttrQueryResult *)outParam;
    AttrGrid *grid = (AttrGrid *)var_activeAttrGrid_8c228b3c;
    AttrPoly *polys = grid->polys_0x14;
    AttrVertex *verts = grid->verts_0x18;
    AttrCell *cell;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    float dx, dz, pdx, pdz;

    n = out->count;
    if (n != 0) {
        slot = out->slot;
        ids = out->vertexIds;

        dx = verts[ids[n - 1]].x - x;
        dz = verts[ids[n - 1]].z - z;

        for (j = 0; j < n; j++, ids++) {
            pdx = dx;
            pdz = dz;
            dx = verts[*ids].x - x;
            dz = verts[*ids].z - z;

            if (0.0f > pdx * dz - pdz * dx) {
                break;
            }
        }

        if (j == n) {
            goto found;
        }
    }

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
            if (polys[*slot].vertexIds_0x04 == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;
            ids = polys[*slot].vertexIds_0x04;

            dx = verts[ids[n - 1]].x - x;
            dz = verts[ids[n - 1]].z - z;

            for (j = 0; j < n; j++, ids++) {
                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                if (0.0f > pdx * dz - pdz * dx) {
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
    return NULL;

found:
    out->slot = slot;
    out->vertexIds = polys[*slot].vertexIds_0x04;
    out->count = n;
    return &polys[*slot].attr_0x08;
}

void *AttrQueryFindPolygon_8c02e69c(void *outParam, float x, float y, float z)
{
    AttrQueryResult *out = (AttrQueryResult *)outParam;
    AttrGrid *grid = (AttrGrid *)var_activeAttrGrid_8c228b3c;
    AttrPoly *polys = grid->polys_0x14;
    AttrVertex *verts = grid->verts_0x18;
    AttrCell *cell;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    int acc;
    float dx, dz, pdx, pdz;
    float dot, cross, cosT;

    /* A re-test hit leaves *out as is, unlike the convex-only variants. */
    n = out->count;
    if (n != 0) {
        slot = out->slot;
        ids = out->vertexIds;

        dx = verts[ids[n - 1]].x - x;
        dz = verts[ids[n - 1]].z - z;

        if (polys[*slot].shapeFlag_0x10 != 0) {
            acc = 0;
            for (j = 0; j < n; j++, ids++) {
                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                dot = pdx * dx + pdz * dz;
                cross = pdx * dz - pdz * dx;
                cosT = dot / (njSqrt(pdx * pdx + pdz * pdz) * njSqrt(dx * dx + dz * dz));

                if (cosT > 1.0f) {
                    cosT = 1.0f;
                } else if (-1.0f > cosT) {
                    cosT = -1.0f;
                }

                if (0.0f > cross) {
                    acc -= (int)(acosf(cosT) * 65536.0f / TWO_PI);
                } else {
                    acc += (int)(acosf(cosT) * 65536.0f / TWO_PI);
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

                if (0.0f > pdx * dz - pdz * dx) {
                    break;
                }
            }

            if (j == n) {
                return &polys[*slot].attr_0x08;
            }
        }
    }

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
            ids = polys[*slot].vertexIds_0x04;
            if (ids == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

            dx = verts[ids[n - 1]].x - x;
            dz = verts[ids[n - 1]].z - z;

            if (polys[*slot].shapeFlag_0x10 != 0) {
                acc = 0;
                for (j = 0; j < n; j++, ids++) {
                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    dot = pdx * dx + pdz * dz;
                    cross = pdx * dz - pdz * dx;
                    cosT = dot / (njSqrt(pdx * pdx + pdz * pdz) * njSqrt(dx * dx + dz * dz));

                    if (cosT > 1.0f) {
                        cosT = 1.0f;
                    } else if (-1.0f > cosT) {
                        cosT = -1.0f;
                    }

                    if (0.0f > cross) {
                        acc -= (int)(acosf(cosT) * 65536.0f / TWO_PI);
                    } else {
                        acc += (int)(acosf(cosT) * 65536.0f / TWO_PI);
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

                    if (0.0f > pdx * dz - pdz * dx) {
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
    return NULL;

found:
    out->slot = slot;
    out->vertexIds = polys[*slot].vertexIds_0x04;
    out->count = n;
    return &polys[*slot].attr_0x08;
}

/* The re-test of the previous hit skips the height check. */
void *AttrQueryFindConvexPolygonAtHeight_8c02eab4(void *outParam, float x, float y, float z)
{
    AttrQueryResult *out = (AttrQueryResult *)outParam;
    AttrGrid *grid = (AttrGrid *)var_activeAttrGrid_8c228b3c;
    AttrPoly *polys = grid->polys_0x14;
    AttrVertex *verts = grid->verts_0x18;
    AttrCell *cell;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    float dx, dz, pdx, pdz;

    n = out->count;
    if (n != 0) {
        slot = out->slot;
        ids = out->vertexIds;

        dx = verts[ids[n - 1]].x - x;
        dz = verts[ids[n - 1]].z - z;

        for (j = 0; j < n; j++, ids++) {
            pdx = dx;
            pdz = dz;
            dx = verts[*ids].x - x;
            dz = verts[*ids].z - z;

            if (0.0f > pdx * dz - pdz * dx) {
                break;
            }
        }

        if (j == n) {
            goto found;
        }
    }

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
            ids = polys[*slot].vertexIds_0x04;
            if (fabsf(verts[ids[0]].y - y) > HEIGHT_TOLERANCE || ids == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

            dx = verts[ids[n - 1]].x - x;
            dz = verts[ids[n - 1]].z - z;

            for (j = 0; j < n; j++, ids++) {
                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                if (0.0f > pdx * dz - pdz * dx) {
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
    return NULL;

found:
    out->slot = slot;
    out->vertexIds = polys[*slot].vertexIds_0x04;
    out->count = n;
    return &polys[*slot].attr_0x08;
}

/* The re-test of the previous hit skips the height check. */
void *AttrQueryFindPolygonAtHeight_8c02ec50(void *outParam, float x, float y, float z)
{
    AttrQueryResult *out = (AttrQueryResult *)outParam;
    AttrGrid *grid = (AttrGrid *)var_activeAttrGrid_8c228b3c;
    AttrPoly *polys = grid->polys_0x14;
    AttrVertex *verts = grid->verts_0x18;
    AttrCell *cell;
    int *slot;
    int *ids;
    int cx, cz;
    int i, j, n, count;
    int acc;
    float dx, dz, pdx, pdz;
    float dot, cross, cosT;

    /* A re-test hit leaves *out as is, unlike the convex-only variants. */
    n = out->count;
    if (n != 0) {
        slot = out->slot;
        ids = out->vertexIds;

        dx = verts[ids[n - 1]].x - x;
        dz = verts[ids[n - 1]].z - z;

        if (polys[*slot].shapeFlag_0x10 != 0) {
            acc = 0;
            for (j = 0; j < n; j++, ids++) {
                pdx = dx;
                pdz = dz;
                dx = verts[*ids].x - x;
                dz = verts[*ids].z - z;

                dot = pdx * dx + pdz * dz;
                cross = pdx * dz - pdz * dx;
                cosT = dot / (njSqrt(pdx * pdx + pdz * pdz) * njSqrt(dx * dx + dz * dz));

                if (cosT > 1.0f) {
                    cosT = 1.0f;
                } else if (-1.0f > cosT) {
                    cosT = -1.0f;
                }

                if (0.0f > cross) {
                    acc -= (int)(acosf(cosT) * 65536.0f / TWO_PI);
                } else {
                    acc += (int)(acosf(cosT) * 65536.0f / TWO_PI);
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

                if (0.0f > pdx * dz - pdz * dx) {
                    break;
                }
            }

            if (j == n) {
                return &polys[*slot].attr_0x08;
            }
        }
    }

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
            ids = polys[*slot].vertexIds_0x04;
            if (fabsf(verts[ids[0]].y - y) > HEIGHT_TOLERANCE || ids == out->vertexIds) {
                continue;
            }

            n = polys[*slot].vertexCount_0x00;

            dx = verts[ids[n - 1]].x - x;
            dz = verts[ids[n - 1]].z - z;

            if (polys[*slot].shapeFlag_0x10 != 0) {
                acc = 0;
                for (j = 0; j < n; j++, ids++) {
                    pdx = dx;
                    pdz = dz;
                    dx = verts[*ids].x - x;
                    dz = verts[*ids].z - z;

                    dot = pdx * dx + pdz * dz;
                    cross = pdx * dz - pdz * dx;
                    cosT = dot / (njSqrt(pdx * pdx + pdz * pdz) * njSqrt(dx * dx + dz * dz));

                    if (cosT > 1.0f) {
                        cosT = 1.0f;
                    } else if (-1.0f > cosT) {
                        cosT = -1.0f;
                    }

                    if (0.0f > cross) {
                        acc -= (int)(acosf(cosT) * 65536.0f / TWO_PI);
                    } else {
                        acc += (int)(acosf(cosT) * 65536.0f / TWO_PI);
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

                    if (0.0f > pdx * dz - pdz * dx) {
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
    return NULL;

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
