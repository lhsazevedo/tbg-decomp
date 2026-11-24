/* @unit Pedestrians */
/* 8c0289ac */
#include <shinobi.h>
#include <stdlib.h> /* rand */

#include "0289ac_pedestrians.h"
#include "011120_asset_queues.h"
#include "014a9c_tasks.h"
#include "0206f0_intersect.h"
#include "020914_ground_query.h"
#include "020b6c_ground_probe.h"
#include "022464_render.h"
#include "028258_signal.h"
#include "02d06c_stop_draw.h"
#include "02e400_collision.h"
#include "02b464_grading.h"
#include "1ba1c8_globals.h"
#include "includes.h"

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    NJS_SPRITE sprite_0x00;
    float flBaseX_0x20;
    float flBaseZ_0x24;
    GroundQueryResult aGround_0x28;
    int nKindId_0x38;
    int nKind_0x3c;
    int nReverse_0x40; /* kind 2: sprite facing, 0-3 */
    PedPathNode *pPathFirst_0x44;
    PedPathNode *pPathLast_0x48;
    PedPathNode *pPathNode_0x4c;
    float flPathLength_0x50;
    float flPathPos_0x54;
    float flSpeed_0x58;
    int nAnimPhase_0x5c;
    int nNodeFlags_0x60;
    int nState_0x64;       /* 0 walking, 1 waiting out a green, 2 waiting for green, 4 crossing */
    int nSignalIdA_0x68;
    int nSignalIdB_0x6c;
} PedestrianState;

#define DIR_CACHE_CAPACITY 0x80

#define PED_GROUP_SLOTS 0x10

typedef struct {
    PedPathNode *key;
    int bucket; /* 0, 0x10000000, 0x20000000 or 0x30000000 */
} DirCacheEntry;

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

typedef struct {
    TaskAction action;
    void *state;
    int pageListIndex_0x08;
    void *field_0x0c;
    float radius_0x10; /* spawn scatter around the path */
    int field_0x14;
    Task *subTasks_0x18;
    PedGroupSpawnSpec *spec_0x1c;
} PedGroupTask;

typedef struct {
    TaskAction action;
    void *state;
    int lastPreset_0x08;
    int armed_0x0c;      /* a preset applies only after the field has read 0 */
    int field_0x10;
    int field_0x14;
    void *queuedItem_0x18;
    int field_0x1c;
} PedestriansTask;

/* ====================
 * Non-initialized Globals
 * ====================
 */

int var_activePedPreset_8c22822c;
PedGroupEntry *var_pedGroups_8c228230;
int var_pedGroupCount_8c228234;
STATIC PedPathInfo *var_pedPaths_8c228238; /* one per group */
STATIC PedGroupDef *var_pedGroupDefs_8c22823c;
/* Indexed by var_activePedPreset_8c22822c: -1 terminated lists of group ids. */
STATIC int **var_pedGroupLists_8c228240;
/* Node pairs bounding the crosswalk segments the bus straddles this frame. */
STATIC int* var_blockedCrosswalksEnd_8c228244;
STATIC int var_blockedCrosswalks_8c228248[8];
STATIC NJS_POINT2 var_busAxisA_8c228268; /* world X/Z */
STATIC NJS_POINT2 var_busAxisB_8c228270; /* world X/Z */

/* ====================
 * Initialized Globals
 * ====================
 */

/* Pedestrian billboard frames: 8 walk frames per facing bucket, then 4 for
 * kind-2 statics. */
NJS_TEXANIM init_pedestrianTexAnims_8c04623c[] = {
    {   /* [0] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 128, 0,
        /* u2, v2   */ 191, 63,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [1] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 192, 0,
        /* u2, v2   */ 255, 63,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [2] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 64,
        /* u2, v2   */ 63, 127,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [3] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 192, 0,
        /* u2, v2   */ 255, 63,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [4] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 128, 0,
        /* u2, v2   */ 191, 63,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [5] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 64, 0,
        /* u2, v2   */ 127, 63,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [6] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 0,
        /* u2, v2   */ 63, 63,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [7] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 64, 0,
        /* u2, v2   */ 127, 63,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [8] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 192, 64,
        /* u2, v2   */ 255, 127,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [9] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 128,
        /* u2, v2   */ 63, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [10] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 64, 128,
        /* u2, v2   */ 127, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [11] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 128,
        /* u2, v2   */ 63, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [12] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 192, 64,
        /* u2, v2   */ 255, 127,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [13] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 128, 64,
        /* u2, v2   */ 191, 127,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [14] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 64, 64,
        /* u2, v2   */ 127, 127,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [15] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 128, 64,
        /* u2, v2   */ 191, 127,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [16] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 192,
        /* u2, v2   */ 63, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [17] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 64, 192,
        /* u2, v2   */ 127, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [18] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 128, 192,
        /* u2, v2   */ 191, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [19] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 64, 192,
        /* u2, v2   */ 127, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [20] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 192,
        /* u2, v2   */ 63, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [21] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 192, 128,
        /* u2, v2   */ 255, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [22] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 128, 128,
        /* u2, v2   */ 191, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [23] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 192, 128,
        /* u2, v2   */ 255, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [24] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 63, 192,
        /* u2, v2   */ 0, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [25] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 127, 192,
        /* u2, v2   */ 64, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [26] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 191, 192,
        /* u2, v2   */ 128, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [27] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 127, 192,
        /* u2, v2   */ 64, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [28] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 63, 192,
        /* u2, v2   */ 0, 255,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [29] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 255, 128,
        /* u2, v2   */ 192, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [30] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 191, 128,
        /* u2, v2   */ 128, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [31] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 255, 128,
        /* u2, v2   */ 192, 191,
        /* texid    */ 0,
        /* attr     */ 0,
    },
    {   /* [32] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 0,
        /* u2, v2   */ 127, 127,
        /* texid    */ 1,
        /* attr     */ 0,
    },
    {   /* [33] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 128, 0,
        /* u2, v2   */ 255, 127,
        /* texid    */ 1,
        /* attr     */ 0,
    },
    {   /* [34] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 0, 128,
        /* u2, v2   */ 127, 255,
        /* texid    */ 1,
        /* attr     */ 0,
    },
    {   /* [35] */
        /* sx, sy   */ 64, 128,
        /* cx, cy   */ 32, 128,
        /* u1, v1   */ 127, 128,
        /* u2, v2   */ 0, 255,
        /* texid    */ 1,
        /* attr     */ 0,
    },
};

/* Bus-local ends of the bus's long axis. */
STATIC NJS_POINT3 init_busAxisLocalA_8c04650c = { 0.0f, 0.0f, -4.1f };

STATIC NJS_POINT3 init_busAxisLocalB_8c046518 = { 0.0f, 0.0f, 9.5f };

/* ====================
 * Functions
 * ====================
 */

/* Wraps at the path's ends. Returns whether the node changed. */
STATIC Bool advancePedPathPos_8c0289ac(PedestrianState *ped)
{
    PedPathNode *node;
    float pathPos;
    Bool changed;

    node = ped->pPathNode_0x4c;
    pathPos = ped->flPathPos_0x54;

    if (ped->nReverse_0x40 == 0) {
        while (1) {
            if (node->flLength_0x00 > pathPos) {
                break;
            }
            pathPos -= node->flLength_0x00;
            node++;
            if (node->flLength_0x00 == 0.0f) {
                node = ped->pPathFirst_0x44;
            }
        }
    } else {
        while (1) {
            if (pathPos > 0.0f) {
                break;
            }
            if (node != ped->pPathFirst_0x44) {
                node--;
            } else {
                node = ped->pPathLast_0x48;
            }
            pathPos += node->flLength_0x00;
        }
    }

    if (ped->pPathNode_0x4c != node) {
        ped->pPathNode_0x4c = node;
        ped->nNodeFlags_0x60 = node->nFlags_0x14;
        changed = TRUE;
    } else {
        changed = FALSE;
    }
    ped->flPathPos_0x54 = pathPos;
    ped->sprite_0x00.p.x = pathPos * node->flStepX_0x0c + node->flBaseX_0x04 + ped->flBaseX_0x20;
    ped->sprite_0x00.p.z = pathPos * node->flStepZ_0x10 + node->flBaseZ_0x08 + ped->flBaseZ_0x24;
    return changed;
}

/* Takes the facing bucket from the path node's flags instead of the bus's
 * direction of travel. */
STATIC void drawPedestriansMirror_8c028a38(int arg0)
{
    int pageListIndex;
    Task *slot;
    PedestrianState *ped;
    int spriteIndex;

    for (pageListIndex = 0; pageListIndex < var_pedGroupCount_8c228234; pageListIndex++) {
        if (var_pedGroups_8c228230[pageListIndex].active_0x00 == 0) {
            continue;
        }

        for (slot = var_pedGroups_8c228230[pageListIndex].list_0x08; slot->action != NULL; slot++) {
            if (slot->action == (TaskAction)-1) {
                continue;
            }

            ped = (PedestrianState *)slot->state;

            if (ped->nKind_0x3c != 2) {
                if (ped->nReverse_0x40 == 1) {
                    switch (ped->nNodeFlags_0x60 & 0x30000000) {
                        case 0: spriteIndex = 0; break;
                        case 0x10000000: spriteIndex = 8; break;
                        case 0x20000000: spriteIndex = 0x10; break;
                        case 0x30000000: spriteIndex = 0x18; break;
                    }
                } else {
                    switch (ped->nNodeFlags_0x60 & 0x30000000) {
                        case 0: spriteIndex = 8; break;
                        case 0x10000000: spriteIndex = 0; break;
                        case 0x20000000: spriteIndex = 0x18; break;
                        case 0x30000000: spriteIndex = 0x10; break;
                    }
                }
                spriteIndex += (ped->nAnimPhase_0x5c >> 2) & 7;
            } else {
                switch (ped->nReverse_0x40) {
                    case 0: spriteIndex = 0x20; break;
                    case 1: spriteIndex = 0x21; break;
                    case 2: spriteIndex = 0x22; break;
                    case 3: spriteIndex = 0x23; break;
                }
            }

            njDrawSprite3D(&ped->sprite_0x00, spriteIndex, 0x30);
        }
    }
}

/* A walker's facing bucket is the angle between the bus's direction of travel
 * and its path node's, cached per node for the frame. */
STATIC void drawPedestrians_8c028b74(int arg0)
{
    DirCacheEntry *cache = (DirCacheEntry *)syMalloc(DIR_CACHE_CAPACITY * sizeof(DirCacheEntry));
    DirCacheEntry *cacheEnd;
    DirCacheEntry *found;
    Angle selfAngle;
    Angle targetAngle;
    int diff;
    int pageListIndex;
    Task *slot;
    PedestrianState *ped;
    PedPathNode *key;
    int bucket;
    int spriteIndex;

    selfAngle = njArcTan2(-var_busState_8c1bb9d0.moveDeltaX_0x308, -var_busState_8c1bb9d0.moveDeltaZ_0x310);
    cacheEnd = cache;

    for (pageListIndex = 0; pageListIndex < var_pedGroupCount_8c228234; pageListIndex++) {
        if (var_pedGroups_8c228230[pageListIndex].active_0x00 == 0) {
            continue;
        }

        for (slot = var_pedGroups_8c228230[pageListIndex].list_0x08; slot->action != NULL; slot++) {
            if (slot->action == (TaskAction)-1) {
                continue;
            }

            ped = (PedestrianState *)slot->state;

            if (ped->nKind_0x3c != 2) {
                key = ped->pPathNode_0x4c;

                for (found = cache; found < cacheEnd; found = found + 1) {
                    if (key == found->key) {
                        break;
                    }
                }

                if (found >= cacheEnd) {
                    if (cacheEnd >= cache + DIR_CACHE_CAPACITY) {
                        continue; /* cache full: not drawn */
                    }
                    cacheEnd->key = key;
                    targetAngle = njArcTan2(-key->flStepX_0x0c, -key->flStepZ_0x10);
                    diff = selfAngle - targetAngle;
                    if ((diff >= -0x2000 && diff < 0x2000) || diff >= 0xe000 || diff < -0xe000) {
                        cacheEnd->bucket = 0;
                    } else if ((diff >= 0x2000 && diff < 0x6000) || (diff >= -0xe000 && diff < -0xa000)) {
                        cacheEnd->bucket = 0x20000000;
                    } else if ((diff >= -0x6000 && diff < -0x2000) || (diff >= 0xa000 && diff < 0xe000)) {
                        cacheEnd->bucket = 0x30000000;
                    } else {
                        cacheEnd->bucket = 0x10000000;
                    }
                    cacheEnd = cacheEnd + 1;
                }

                bucket = found->bucket;
                if (ped->nReverse_0x40 == 0) {
                    switch (bucket) {
                        case 0: spriteIndex = 0; break;
                        case 0x10000000: spriteIndex = 8; break;
                        case 0x20000000: spriteIndex = 0x10; break;
                        case 0x30000000: spriteIndex = 0x18; break;
                    }
                } else {
                    switch (bucket) {
                        case 0: spriteIndex = 8; break;
                        case 0x10000000: spriteIndex = 0; break;
                        case 0x20000000: spriteIndex = 0x18; break;
                        case 0x30000000: spriteIndex = 0x10; break;
                    }
                }
                spriteIndex = spriteIndex + ((ped->nAnimPhase_0x5c >> 2) & 7);
            } else {
                switch (ped->nReverse_0x40) {
                    case 0: spriteIndex = 0x20; break;
                    case 1: spriteIndex = 0x21; break;
                    case 2: spriteIndex = 0x22; break;
                    case 3: spriteIndex = 0x23; break;
                }
            }

            njDrawSprite3D(&ped->sprite_0x00, spriteIndex, 0x30);
        }
    }

    syFree(cache);
}

/* macHumM0: 0-terminated offsets, made absolute in place. */
void PedestriansRelocateGroupLists_8c028dd0(void *handle)
{
    int base = (int)handle;
    int *entry = handle;

    while (*entry != 0) {
        *entry += base;
        entry++;
    }
}
/* macHumG0: makes each PedGroupDef's specs_0x08 offset absolute. */
void PedestriansRelocateGroupDefs_8c028de8(void *handle)
{
    int base = (int)handle;
    PedGroupDef *def = handle;

    while (def->id_0x00 != -1) {
        def->specs_0x08 = (PedGroupSpawnSpec *)((int)def->specs_0x08 + base);
        def++;
    }
}
STATIC void pedestrianTask_8c028e00(Task *task, PedestrianState *ped)
{
    Bool shouldMove;
    Bool crossingStarted;
    int *entry;
    NJS_POINT2 pos;

    shouldMove = TRUE;
    crossingStarted = FALSE;

    switch (ped->nState_0x64) {
    case 0:
        if ((ped->nNodeFlags_0x60 & 0xfff) == 0) {
            /* Nothing ahead on this node: keep walking. */
            break;
        }
        ped->nState_0x64 = 1;
        ped->nSignalIdA_0x68 = (ped->nNodeFlags_0x60 & 0xfff0000) >> 16;
        ped->nSignalIdB_0x6c = ped->nNodeFlags_0x60 & 0xfff;
        ped->nAnimPhase_0x5c = 0;
        /* fall through */
    case 1:
        /* Frame 1 is green: a pedestrian arriving mid-green waits for the next one. */
        if (SignalGetFrame_8c028900(ped->nSignalIdA_0x68) != 1) {
            ped->nState_0x64 = 2;
        }
        shouldMove = FALSE;
        break;
    case 2:
        if (SignalGetFrame_8c028900(ped->nSignalIdA_0x68) == 1 &&
                SignalIsCrossingOccupied_8c02898e(ped->nSignalIdB_0x6c) == 0) {
            ped->nState_0x64 = 4;
        } else {
            shouldMove = FALSE;
            break;
        }
        /* fall through */
    case 4:
        if ((ped->nNodeFlags_0x60 & 0xfff) == 0) {
            ped->nState_0x64 = 0;
            break;
        }
        for (entry = var_blockedCrosswalks_8c228248; entry < var_blockedCrosswalksEnd_8c228244; entry += 2) {
            if (ped->pPathNode_0x4c == (PedPathNode *)*entry) {
                pos.x = ped->sprite_0x00.p.x;
                pos.y = ped->sprite_0x00.p.z;
                if (ped->nReverse_0x40 == 0) {
                    if (IntersectSegments_8c0206f0(&var_busAxisA_8c228268, &var_busAxisB_8c228270, &pos,
                            (NJS_POINT2 *)(entry[1] + 4), (NJS_POINT2 *)&var_crossingIntersectPoint_8c1bc458)) {
                        shouldMove = FALSE;
                    }
                    break;
                } else {
                    if (IntersectSegments_8c0206f0(&var_busAxisA_8c228268, &var_busAxisB_8c228270, &pos,
                            (NJS_POINT2 *)(*entry + 4), (NJS_POINT2 *)&var_crossingIntersectPoint_8c1bc458)) {
                        shouldMove = FALSE;
                    }
                    break;
                }
            }
        }
        SignalMarkPedCrossing_8c02897a(ped->nSignalIdB_0x6c);
        CollisionQueueAdd_8c02e48e(ped);
        crossingStarted = TRUE;
        break;
    }

    if (shouldMove) {
        switch (ped->nState_0x64) {
        case 0:
            if (ped->nReverse_0x40 == 0) {
                ped->flPathPos_0x54 += ped->flSpeed_0x58;
            } else {
                ped->flPathPos_0x54 -= ped->flSpeed_0x58;
            }
            break;
        case 1:
        case 2:
            break;
        case 4:
            if (SignalGetFrame_8c028900(ped->nSignalIdA_0x68) == 1) {
                if (ped->nReverse_0x40 == 0) {
                    ped->flPathPos_0x54 += ped->flSpeed_0x58 * 2.0f;
                } else {
                    ped->flPathPos_0x54 -= ped->flSpeed_0x58 * 2.0f;
                }
            } else {
                if (ped->nReverse_0x40 == 0) {
                    ped->flPathPos_0x54 += ped->flSpeed_0x58 * 3.0f;
                } else {
                    ped->flPathPos_0x54 -= ped->flSpeed_0x58 * 3.0f;
                }
                ped->nAnimPhase_0x5c = ped->nAnimPhase_0x5c + 1;
            }
            break;
        }
        ped->nAnimPhase_0x5c++;

        if (advancePedPathPos_8c0289ac(ped) || (ped->nKind_0x3c == 1 && !crossingStarted)) {
            GroundProbeTrackPolygon_8c020b6c(&ped->aGround_0x28, ped->sprite_0x00.p.x - ped->flBaseX_0x20,
                    ped->sprite_0x00.p.y, ped->sprite_0x00.p.z - ped->flBaseZ_0x24);
            if (ped->aGround_0x28.count_0x0c == 0) {
                /* Empty in the retail build; the original likely had code here. */
            } else {
                GroundProbeInterpolateHeight_8c020f7e(&ped->aGround_0x28, &ped->sprite_0x00.p);
            }
        }
    }
}
STATIC void pedStaticObjectTask_8c02903e() {}

/* Spawns one pedestrian per frame from the group's spec list. */
STATIC void pedGroupTask_8c029078(PedGroupTask *task)
{
    PedGroupSpawnSpec *spec;
    Task *subTask;
    PedestrianState *state;
    float targetDist;
    PedPathNode *node;
    int pageListIndex;

    if (var_pedGroups_8c228230[task->pageListIndex_0x08].wanted_0x04 != 0) {
        spec = task->spec_0x1c;
        if (spec->nKindId_0x00 != 0xffff) {
            pageListIndex = task->pageListIndex_0x08;

            if (spec->flX_0x04 == 0.0f || spec->flX_0x04 <= var_pedPaths_8c228238[pageListIndex].flLength_0x08) {
                /* The original has dead code here reading pageListIndex (it
                 * still shapes the code); this statement is a guess. */
                if (0) {
                    njPrintD(NJM_LOCATION(0, 0), pageListIndex, 2);
                }

                /* Faithful to the original: an unrecognised nKind falls into the
                 * sprite setup below with subTask/state still uninitialised. */
                switch (spec->nKind_0x02) {
                case 0:
                case 1:
                    if (TaskInstall_8c014ae8(task->subTasks_0x18, pedestrianTask_8c028e00,
                            &subTask, (void **)&state, sizeof(PedestrianState))) {
                        state->flBaseX_0x20 = ((float)rand() / 32768.0f) * task->radius_0x10 * 2.0f - task->radius_0x10;
                        state->flBaseZ_0x24 = ((float)rand() / 32768.0f) * task->radius_0x10 * 2.0f - task->radius_0x10;
                        /* 0.04 to 0.06 units per frame */
                        state->flSpeed_0x58 =
                                ((Uint32)(Uint16)AsqGetRandomA_8c012166() / 65536.0f) / 50.0f + 0.04f;
                        state->nAnimPhase_0x5c = AsqGetRandomA_8c012166();
                        state->nState_0x64 = 0;
                        state->pPathFirst_0x44 = node = var_pedPaths_8c228238[pageListIndex].pFirst_0x00;
                        state->pPathLast_0x48 = var_pedPaths_8c228238[pageListIndex].pLast_0x04;
                        state->flPathLength_0x50 = var_pedPaths_8c228238[pageListIndex].flLength_0x08;

                        if (spec->flX_0x04 == 0.0f) {
                            targetDist = ((float)rand() / 32768.0f) * state->flPathLength_0x50;
                        } else if (spec->nReverse_0x03 == 0) {
                            targetDist = spec->flX_0x04;
                        } else {
                            targetDist = state->flPathLength_0x50 - spec->flX_0x04;
                        }

                        while (1) {
                            if (node->flLength_0x00 > targetDist) {
                                break;
                            }
                            targetDist -= node->flLength_0x00;
                            node++;
                            if (node->flLength_0x00 == 0.0f) {
                                node = state->pPathFirst_0x44;
                            }
                        }

                        state->nNodeFlags_0x60 = node->nFlags_0x14;
                        while ((state->nNodeFlags_0x60 & 0xfff) != 0) {
                            if (spec->nReverse_0x03 == 0) {
                                if (node != state->pPathFirst_0x44) {
                                    node--;
                                } else {
                                    node = state->pPathLast_0x48;
                                }
                                targetDist = node->flLength_0x00;
                            } else {
                                targetDist = 0.0f;
                                if (node != state->pPathLast_0x48) {
                                    node++;
                                } else {
                                    node = state->pPathFirst_0x44;
                                }
                            }
                            state->nNodeFlags_0x60 = node->nFlags_0x14;
                        }

                        state->flPathPos_0x54 = targetDist;
                        state->pPathNode_0x4c = node;
                        state->nKindId_0x38 = spec->nKindId_0x00;
                        state->nKind_0x3c = spec->nKind_0x02;
                        state->nReverse_0x40 = spec->nReverse_0x03;

                        advancePedPathPos_8c0289ac(state);
                        GroundQueryFindPolygon_8c020914(&state->aGround_0x28,
                                state->sprite_0x00.p.x, state->sprite_0x00.p.y, state->sprite_0x00.p.z);
                        GroundProbeInterpolateHeight_8c020f7e(&state->aGround_0x28, &state->sprite_0x00.p);
                    } else {
                        goto next;
                    }
                    break;

                case 2:
                    if (TaskInstall_8c014ae8(task->subTasks_0x18, pedStaticObjectTask_8c02903e,
                            &subTask, (void **)&state, sizeof(PedestrianState))) {
                        state->flBaseX_0x20 = 0.0f;
                        state->flBaseZ_0x24 = 0.0f;
                        state->sprite_0x00.p.x = spec->flX_0x04;
                        state->sprite_0x00.p.z = spec->flZ_0x08;

                        GroundQueryFindPolygon_8c020914(&state->aGround_0x28, spec->flX_0x04, 0.0f, spec->flZ_0x08);
                        GroundProbeInterpolateHeight_8c020f7e(&state->aGround_0x28, &state->sprite_0x00.p);

                        state->nKindId_0x38 = spec->nKindId_0x00;
                        state->nKind_0x3c = spec->nKind_0x02;
                        state->nReverse_0x40 = spec->nReverse_0x03;
                    } else {
                        goto next;
                    }
                    break;
                }

                state->sprite_0x00.sx = 0.015f;
                state->sprite_0x00.sy = 0.015f;
                state->sprite_0x00.ang = 0;

                if (var_pedestrianAssets_8c1bbfdc[state->nKindId_0x38].texlist_0x08 == (NJS_TEXLIST *)-1) {
                    TaskUninstall_8c014b66(subTask);
                } else {
                    state->sprite_0x00.tlist = var_pedestrianAssets_8c1bbfdc[state->nKindId_0x38].texlist_0x08;
                    state->sprite_0x00.tanim = init_pedestrianTexAnims_8c04623c;
                }
            }

        next:
            task->spec_0x1c = spec + 1;
        }

        TaskRunGroup_8c014b42(task->subTasks_0x18);
    } else {
        var_pedGroups_8c228230[task->pageListIndex_0x08].active_0x00 = 0;
        TaskUninstallGroup_8c014ab4(task->subTasks_0x18);
        syFree(task->subTasks_0x18);
        TaskUninstall_8c014b66((Task *)task);
    }
}

STATIC void pedestriansTask_8c0293f6(PedestriansTask *task)
{
    PedGroupTask *subTask;
    void *state;
    Task *subtasks;
    int *list;
    PedPathNode *node;
    PedPathNode *next;
    int presetField;
    int pageListIndex;
    int i;

    if (var_runState_8c2285c4.runPhase_0x00 == 0) {
        return;
    }

    var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariHum_0x28;

    presetField = var_busState_8c1bb9d0.scenePresetIds_0x3bc & 0xff0000;
    if (task->armed_0x0c != 0) {
        if (presetField != 0) {
            presetField >>= 16;
            var_activePedPreset_8c22822c = (short)presetField;
            task->armed_0x0c = 0;
        }
    } else if (presetField == 0) {
        task->armed_0x0c = 1;
    }

    if (task->lastPreset_0x08 != var_activePedPreset_8c22822c) {
        task->lastPreset_0x08 = var_activePedPreset_8c22822c;

        for (i = 0; i < var_pedGroupCount_8c228234; i++) {
            var_pedGroups_8c228230[i].wanted_0x04 = 0;
        }

        for (list = var_pedGroupLists_8c228240[var_activePedPreset_8c22822c]; *list != -1; list++) {
            pageListIndex = *list;

            if (var_pedGroups_8c228230[pageListIndex].active_0x00 == 0) {
                /* +1 for TaskInitGroup_8c014a9c's terminator */
                if ((subtasks = syMalloc((PED_GROUP_SLOTS + 1) * sizeof(Task))) != NULL) {
                    var_pedGroups_8c228230[pageListIndex].list_0x08 = subtasks;
                    TaskInitGroup_8c014a9c(subtasks, PED_GROUP_SLOTS);

                    if (TaskInstall_8c014ae8(var_tasks_8c1ba808, pedGroupTask_8c029078,
                            (Task **)&subTask, &state, 0)) {
                        for (i = 0; var_pedGroupDefs_8c22823c[i].id_0x00 != pageListIndex; i++) {
                        }

                        subTask->subTasks_0x18 = subtasks;
                        subTask->spec_0x1c = var_pedGroupDefs_8c22823c[i].specs_0x08;
                        subTask->pageListIndex_0x08 = pageListIndex;
                        subTask->radius_0x10 = var_pedGroupDefs_8c22823c[i].radius_0x04;
                        var_pedGroups_8c228230[pageListIndex].active_0x00 = 1;
                    } else {
                        syFree(subtasks);
                        break;
                    }
                } else {
                    break;
                }
            }

            var_pedGroups_8c228230[pageListIndex].wanted_0x04 = 1;
        }
    }

    CollisionQueueReset_8c02e486();
    SignalClearPedCrossing_8c02890c();

    njCalcPoint(&var_busState_8c1bb9d0.base.worldMatrix_0x084, &init_busAxisLocalA_8c04650c, &var_groundQueryPoint_8c1bc460);
    var_busAxisA_8c228268.x = var_groundQueryPoint_8c1bc460.x;
    var_busAxisA_8c228268.y = var_groundQueryPoint_8c1bc460.z;

    njCalcPoint(&var_busState_8c1bb9d0.base.worldMatrix_0x084, &init_busAxisLocalB_8c046518, &var_groundQueryPoint_8c1bc460);
    var_busAxisB_8c228270.x = var_groundQueryPoint_8c1bc460.x;
    var_busAxisB_8c228270.y = var_groundQueryPoint_8c1bc460.z;

    var_blockedCrosswalksEnd_8c228244 = var_blockedCrosswalks_8c228248;

    for (pageListIndex = 0; pageListIndex < var_pedGroupCount_8c228234; pageListIndex++) {
        if (var_pedGroups_8c228230[pageListIndex].active_0x00 != 0) {
            for (node = var_pedPaths_8c228238[pageListIndex].pFirst_0x00; node->flLength_0x00 != 0.0f; node++) {
                if ((node->nFlags_0x14 & 0xfff) != 0) {
                    next = node + 1;
                    if (IntersectSegments_8c0206f0(&var_busAxisA_8c228268, &var_busAxisB_8c228270,
                            (NJS_POINT2 *)&node->flBaseX_0x04, (NJS_POINT2 *)&next->flBaseX_0x04,
                            (NJS_POINT2 *)&var_crossingIntersectPoint_8c1bc458)) {
                        *var_blockedCrosswalksEnd_8c228244++ = (int)node;
                        *var_blockedCrosswalksEnd_8c228244++ = (int)next;
                    }
                }
            }
        }
    }

    TaskRunGroup_8c014b42(var_tasks_8c1ba808);

    if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawPedestrians_8c028b74, 0);
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, drawPedestriansMirror_8c028a38, 1);
    } else {
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawPedestrians_8c028b74, 0);
    }

    if (var_runState_8c2285c4.stopPhase_0x20 == 2) {
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, StopDrawWaitingPassengers_8c02d06c, 0);
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, StopDrawWaitingPassengers_8c02d06c, 1);
    }
}

void PedestriansInstallGroups_8c0296d6(void)
{
    int *ids;
    int i;
    PedestriansTask *task;
    void *state;

    var_pedPaths_8c228238 = var_currentCourse_8c1bb868.lineHum_0x2c;
    var_pedGroupLists_8c228240 = var_currentCourse_8c1bb868.macHumM0_0x34;
    var_pedGroupDefs_8c22823c = var_currentCourse_8c1bb868.macHumG0_0x30;

    var_pedGroupCount_8c228234 = -1;
    for (i = 0; var_pedGroupLists_8c228240[i] != NULL; i++) {
        for (ids = var_pedGroupLists_8c228240[i]; *ids != -1; ids++) {
            if (var_pedGroupCount_8c228234 < *ids) {
                var_pedGroupCount_8c228234 = *ids;
            }
        }
    }

    if (var_pedGroupCount_8c228234 < 0) {
        CollisionQueueReset_8c02e486();
        return;
    }

    var_pedGroupCount_8c228234++;
    var_pedGroups_8c228230 = syMalloc(var_pedGroupCount_8c228234 * sizeof(PedGroupEntry));
    for (i = 0; i < var_pedGroupCount_8c228234; i++) {
        var_pedGroups_8c228230[i].active_0x00 = 0;
    }

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, pedestriansTask_8c0293f6, (Task **)&task, &state, 0);
    task->lastPreset_0x08 = -1;
    task->armed_0x0c = 1;
}

void PedestriansUninstallGroups_8c0297da(void)
{
    int i;

    if (var_pedGroupCount_8c228234 < 0) {
        return;
    }

    for (i = 0; i < var_pedGroupCount_8c228234; i++) {
        if (var_pedGroups_8c228230[i].active_0x00 != 0) {
            TaskUninstallGroup_8c014ab4(var_pedGroups_8c228230[i].list_0x08);
            syFree(var_pedGroups_8c228230[i].list_0x08);
        }
    }

    syFree(var_pedGroups_8c228230);
    var_pedGroups_8c228230 = (PedGroupEntry *)-1;
    var_pedGroupCount_8c228234 = -1;
}
