/* 8c0289ac */
#ifndef _0289AC_PEDESTRIANS_H
#define _0289AC_PEDESTRIANS_H

#include <shinobi.h>

#include "014a9c_tasks.h"

/* A path ends with a node whose flLength_0x00 is 0. A pedestrian flPathPos_0x54
 * along a node sits at flBase + flPathPos * flStep. */
typedef struct {
    float flLength_0x00;
    float flBaseX_0x04;
    float flBaseZ_0x08;
    float flStepX_0x0c;
    float flStepZ_0x10;
    int nFlags_0x14; /* PED_NODE */
} PedPathNode;

/* facing: the mirror-view facing bucket, 0-3. */
#define PED_NODE(facing, signalId, crossingId) \
    (PED_NODE_FACING(facing) | (signalId) << PED_NODE_SIGNAL_SHIFT | (crossingId))
#define PED_NODE_FACING_MASK   0x30000000
#define PED_NODE_FACING(n)     ((n) << 28)
#define PED_NODE_SIGNAL_MASK   0xfff0000
#define PED_NODE_SIGNAL_SHIFT  16
#define PED_NODE_CROSSING_MASK 0xfff

/* One entry of the course's lineHum_0x2c table. */
typedef struct {
    PedPathNode *pFirst_0x00;
    PedPathNode *pLast_0x04;
    float flLength_0x08;
} PedPathInfo;

typedef struct {
    int active_0x00;
    int wanted_0x04;   /* in the active preset; a group no longer wanted tears itself down */
    Task *list_0x08;
} PedGroupEntry;

typedef struct {
    Uint16 nKindId_0x00; /* list terminator: 0xffff */
    Uint8 nKind_0x02;
    Uint8 nReverse_0x03;
    float flX_0x04; /* kinds 0/1: distance along the path, 0 for random; kind 2: world X */
    float flZ_0x08; /* kind 2 only */
} PedGroupSpawnSpec;

/* Terminated by id_0x00 == -1. */
typedef struct {
    int id_0x00;
    float radius_0x04;
    PedGroupSpawnSpec *specs_0x08;
} PedGroupDef;

extern int var_activePedPreset_8c22822c;
extern PedGroupEntry *var_pedGroups_8c228230;
extern int var_pedGroupCount_8c228234; /* -1 when not loaded */

void PedestriansInstallGroups_8c0296d6(void);
void PedestriansUninstallGroups_8c0297da(void);
void PedestriansRelocateGroupLists_8c028dd0(void *handle);
void PedestriansRelocateGroupDefs_8c028de8(void *handle);

extern NJS_TEXANIM init_pedestrianTexAnims_8c04623c[];

#endif // _0289AC_PEDESTRIANS_H
