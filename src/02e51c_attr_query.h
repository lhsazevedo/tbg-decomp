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

/* No plane normal: only used for flat (x, z) containment tests. attr0-3 are
 * the attribute record the lookups return; what they hold depends on the
 * grid (ATTR_BUS_*, ATTR_MARK_*, ATTR_CPU_*). */
typedef struct {
    int vertexCount_0x00;
    int *vertexIds_0x04;
    int attr0_0x08;
    int attr1_0x0c;
    int attr2_0x10;         /* concave-aware lookups: nonzero = concave (angle-sum test) */
    int attr3_0x14;
} AttrPoly;

/* The bus grid's record (attrBus_0x10). */

/* attr0 */
#define ATTR_BUS_SIGNAL_MASK       0xfff
#define ATTR_BUS_SIGNAL(id)        (id)
#define ATTR_BUS_OFF_COURSE_MASK   0x30000
#define ATTR_BUS_OFF_COURSE_MINOR  0x10000
#define ATTR_BUS_OFF_COURSE_MEDIUM 0x20000
#define ATTR_BUS_OFF_COURSE_SEVERE 0x30000
#define ATTR_BUS_NO_LANE_CHANGE    0x40000
#define ATTR_BUS_SPEED_LIMIT_MASK  0xf00000 /* tens of km/h */
#define ATTR_BUS_SPEED_LIMIT_SHIFT 20
#define ATTR_BUS_SPEED_LIMIT(kmh)  ((kmh) / 10 << ATTR_BUS_SPEED_LIMIT_SHIFT)
/* Level-crossing zones. Only the Ome route's map carries them, at its one
 * railway crossing. */
#define ATTR_BUS_CROSSING_MASK     0x30000000
#define ATTR_BUS_CROSSING_APPROACH 0x10000000 /* full stop required */
#define ATTR_BUS_CROSSING_TRACKS   0x20000000 /* no stopping */
/* A turn lane, wanting that turn signal. */
#define ATTR_BUS_TURN_MASK         0xc0000000
#define ATTR_BUS_TURN_LEFT         0x40000000
#define ATTR_BUS_TURN_RIGHT        0x80000000

/* attr1: the road's direction, in 16ths of a turn. */
#define ATTR_BUS_HEADING_MASK 0xf
#define ATTR_BUS_HEADING(n)   (n)
#define ATTR_BUS_NO_HEADING   0x80

/* attr2 */
#define ATTR_BUS_CONVEX  0
#define ATTR_BUS_CONCAVE 0x80000000

/* attr3. Bit 0 is unknown; it counts in telling lanes apart, not in their
 * order. */
#define ATTR_BUS_LANE_COUNT_MASK  0x0f000000 /* 0 = in a junction */
#define ATTR_BUS_LANE_COUNT_SHIFT 24
#define ATTR_BUS_LANE_COUNT(n)    ((n) << ATTR_BUS_LANE_COUNT_SHIFT)
#define ATTR_BUS_LANE_MASK        0xf0000000
#define ATTR_BUS_LANE_SHIFT       28
#define ATTR_BUS_LANE(n)          ((n) << ATTR_BUS_LANE_SHIFT)

/* The mark grid's record (attrMark_0x14). */

/* attr0 */
#define ATTR_MARK_DRIVE_ICON_MASK 0x7 /* drive-instruction icon, sprite 0x1f + n */
#define ATTR_MARK_DRIVE_ICON(n)   (n)
#define ATTR_MARK_HEADLIGHTS      0x100
#define ATTR_MARK_WIPER_MASK      0x30000
#define ATTR_MARK_WIPER(n)        ((n) << 16)
#define ATTR_MARK_GEAR_MASK       0xc0000
#define ATTR_MARK_GEAR(n)         ((n) << 18)
/* Picks the demo's shot; in a practice run without stops, ends the run. */
#define ATTR_MARK_DEMO_CUE_MASK   0xff000000
#define ATTR_MARK_DEMO_CUE_SHIFT  24
#define ATTR_MARK_DEMO_CUE(n)     ((n) << ATTR_MARK_DEMO_CUE_SHIFT)

/* attr1. The stop fields take a stop segment: the approach to that stop,
 * and the line past it. */
#define ATTR_MARK_STOP_PASSED_MASK    0xff
#define ATTR_MARK_STOP_PASSED(n)      (n)
#define ATTR_MARK_STOP_APPROACH_MASK  0xff00
#define ATTR_MARK_STOP_APPROACH_SHIFT 8
#define ATTR_MARK_STOP_APPROACH(n)    ((n) << ATTR_MARK_STOP_APPROACH_SHIFT)
#define ATTR_MARK_SIGNAL_MASK         0xff000000
#define ATTR_MARK_SIGNAL_SHIFT        24
#define ATTR_MARK_SIGNAL(id)          ((id) << ATTR_MARK_SIGNAL_SHIFT)
#define ATTR_MARK_SIGNAL_COPY(id)     ((id) << 16) /* unread; usually equals the signal id */

/* attr2 */
#define ATTR_MARK_LANE_ICON_MASK      0xff0000 /* sprite 0x1e + n */
#define ATTR_MARK_LANE_ICON_SHIFT     16
#define ATTR_MARK_LANE_ICON(n)        ((n) << ATTR_MARK_LANE_ICON_SHIFT)
#define ATTR_MARK_CAMERA_HEIGHT_MASK  0x0f000000
#define ATTR_MARK_CAMERA_HEIGHT_SHIFT 24
#define ATTR_MARK_CAMERA_HEIGHT(n)    ((n) << ATTR_MARK_CAMERA_HEIGHT_SHIFT)
#define ATTR_MARK_CAMERA_DEFAULT      ATTR_MARK_CAMERA_HEIGHT(9) /* back to the mode's height */

/* attr3 */
#define ATTR_MARK_BLINK_ICON(n)         (n) /* sprite 0x51 + n */
#define ATTR_MARK_TRAFFIC_PRESET_MASK   0xff00
#define ATTR_MARK_TRAFFIC_PRESET_SHIFT  8
#define ATTR_MARK_TRAFFIC_PRESET(n)     ((n) << ATTR_MARK_TRAFFIC_PRESET_SHIFT)
#define ATTR_MARK_PED_PRESET_MASK       0xff0000
#define ATTR_MARK_PED_PRESET_SHIFT      16
#define ATTR_MARK_PED_PRESET(n)         ((n) << ATTR_MARK_PED_PRESET_SHIFT)
#define ATTR_MARK_SCENE_GATE_MASK       0xff000000 /* what a scene object waits for */
#define ATTR_MARK_SCENE_GATE(n)         ((n) << 24)

/* The CPU grid's record (attrCpu_0x20). attr2 and attr3 are always 0. */

/* attr0: the id TrafficEntry.signalId_0x410 and the traffic scripts'
 * signal ids compare against. */
#define ATTR_CPU_SIGNAL(id) (id)
/* attr1: at night, vehicles here fade up to the scene's lit levels. */
#define ATTR_CPU_LIT        1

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
 * (x, z) and return &polys[*slot].attr0_0x08, or NULL on a miss. */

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
    /* An attr0_0x08, as returned by the lookups above */
    int id
);

#endif // _02E51C_ATTR_QUERY_H
