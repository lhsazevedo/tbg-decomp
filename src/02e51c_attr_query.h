#ifndef _02E51C_ATTR_QUERY_H
#define _02E51C_ATTR_QUERY_H

#include "014a9c_tasks.h"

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
    float cellSizeX_0x08;
    float cellSizeZ_0x0c;
    AttrCell *cells_0x10;
    AttrPoly *polys_0x14;
    AttrVertex *verts_0x18;
} AttrGrid;

/* The previous hit, re-tested first; zero it to reset. count == 0 is a miss. */
typedef struct {
    int *slot;
    int *vertexIds;
    int count;
} AttrQueryResult;

/* =======================
 * Non-initialized Globals
 * =======================
 */

/* Set alongside var_activeGroundGrid_8c2264d4 from the course's pair:
 * atari* -> ground, attr* -> here. */
extern AttrGrid *var_activeAttrGrid_8c228b3c;

/* The four lookups share one callback shape: find the polygon containing
 * (x, z) and return &polys[*slot].attr_0x08, or NULL on a miss. */

/* Convex polygons only; y unused. */
void *AttrQueryFindConvexPolygon_8c02e51c(AttrQueryResult *out, float x, float y, float z);

/* Convex polygons only, and the polygon's height must be near y, to tell an
 * elevated road from the street beneath it. */
void *AttrQueryFindConvexPolygonAtHeight_8c02eab4(AttrQueryResult *out, float x, float y, float z);

/* Convex and concave polygons; y unused. */
void *AttrQueryFindPolygon_8c02e69c(AttrQueryResult *out, float x, float y, float z);

/* Convex and concave polygons, height-filtered as in 8c02eab4. */
void *AttrQueryFindPolygonAtHeight_8c02ec50(AttrQueryResult *out, float x, float y, float z);

/* Reports whether anyone other than self stands on attr id `id`: another
 * traffic entry (signalId_0x410), or the player bus
 * (BusState.fallbackTaskMatchId_0x3a0). */
int AttrQueryRegionOccupied_8c02f08a(
    /* Excluded from the scan */
    Task *self,
    /* An attr_0x08, as returned by the lookups above */
    int id
);

#endif // _02E51C_ATTR_QUERY_H
