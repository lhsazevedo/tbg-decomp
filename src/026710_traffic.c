/* @unit Traffic */

#include <shinobi.h>

#include "011120_asset_queues.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "02239c_render_queue.h"
#include "020914_ground_query.h"
#include "020b6c_ground_probe.h"
#include "025b98_traffic_drive.h"
#include "026710_traffic.h"
#include "028258_signal.h"
#include "02786c_bus_draw.h"
#include "02c884_stop.h"
#include "02df3c_traffic_lookahead.h"
#include "02e51c_attr_query.h"
#include "02f0c8_traffic_path_scan.h"
#include "02b2f0_grading.h"
#include "024b4c_bus_camera.h"
#include "1ba1c8_globals.h"
#include "includes.h"
#include "serial_debug.h"
#include "version.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Random floats in [0, 1) and [lo, hi). */
#define RAND_UNIT() ((Uint32)(Uint16)AsqGetRandomA_8c012166() / 65536.0f)
#define RAND_RANGE(lo, hi) ((lo) + ((hi) - (lo)) * RAND_UNIT())

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    TaskAction action;
    void *state;
    int counter_0x08; /* frames since the last placement */
    /* 1 until the first preset switch: placements with a nonzero progress
     * are skipped unless it is 1. */
    int presetState_0x0c;
    int field_0x10;
    int field_0x14;
    TrafficPlacement *queuedItem_0x18; /* next placement of the active preset */
    int field_0x1c;
} TrafficUpdateTask;

typedef struct {
    float width;
    float height;
    float groundOffset;
    float length;
} VariantDims;

/* ====================
 * Non-initialized Globals
 * ====================
 */

int var_activeTrafficPreset_8c227e14;
/* Placement runs per preset, indexed by
 * var_busState_8c1bb9d0.scenePresetIds_0x3bc's ATTR_MARK_TRAFFIC_PRESET. */
STATIC Sint32 *var_trafficPresetTable_8c227e18;
STATIC PathRecord **var_cpuPathBlocks_8c227e1c;

/* ====================
 * Initialized Globals
 * ====================
 */

/* Script instruction lengths in words, indexed by opcode. */
STATIC Uint8 init_scriptOpWords_8c0460bc[] = {
    0x01, 0x03, 0x03, 0x03, 0x03, 0x02, 0x03, 0x02, 0x04, 0x01, 0x04, 0x00,
};

STATIC VariantDims init_variantDims_8c0460c8[16] = {
    { 2.42f, 1.67f, 0.65f, 3.0500002f }, /* 2do0 */
    { 2.42f, 1.67f, 0.65f, 3.0500002f }, /* 2do1 */
    { 2.2f,  1.73f, 0.76f, 3.04f      }, /* 4wd  */
    { 2.8f,  1.8f,  0.9f,  3.8f       }, /* sed0 */
    { 2.8f,  1.8f,  0.9f,  3.8f       }, /* sed1 */
    { 2.8f,  1.8f,  0.9f,  3.8f       }, /* sed2 */
    { 2.8f,  1.7f,  0.7f,  3.9f       }, /* tax  */
    { 6.1f,  2.03f, 1.5f,  8.9f       }, /* tor0 */
    { 6.1f,  2.03f, 1.5f,  8.9f       }, /* tor1 */
    { 2.7f,  1.8f,  1.0f,  4.0f       }, /* kto  */
    { 4.0f,  2.07f, 2.0f,  5.3f       }, /* dan0 */
    { 4.0f,  2.07f, 2.0f,  5.3f       }, /* dan1 */
    { 2.6f,  1.53f, 0.9f,  3.5f       }, /* wag  */
    { 4.9f,  2.33f, 2.6f,  8.0f       }, /* bus0 */
    { 2.8f,  1.69f, 0.74f, 3.96f      }, /* pat  */
    { 2.6f,  1.68f, 1.0f,  3.8999999f }, /* kyu  */
};

/* Per-variant acceleration, per frame. */
STATIC float init_variantAccel_8c0461c8[] = {
    0.01f, 0.01f, 0.004f, 0.007f,
    0.007f, 0.007f, 0.007f, 0.002f,
    0.002f, 0.004f, 0.002f, 0.002f,
    0.004f, 0.001f, 0.01f, 0.01f,
};

STATIC Uint32 init_dayMasks_8c046208[3][3] = {
    { 0x00000000, 0x00008000, 0x01000000 },
    { 0x00004000, 0x00000000, 0x08000000 },
    { 0x00000000, 0x00000000, 0x00000200 },
};

/* Variant -> index of its shadow model in var_trafficModels_8c1bc3f4. */
STATIC Uint8 init_variantBodyType_8c04622c[] = {
    0x00, 0x00, 0x01, 0x02, 0x02, 0x02, 0x03, 0x04, 0x04, 0x05, 0x06, 0x06, 0x07, 0x08, 0x09, 0x0A,
};

/* ====================
 * Functions
 * ====================
 */

void TrafficResolvePathBlocks_8c026710(TrafficEntry *entry, Uint16 *script)
{
    PathRecord **out;

    out = entry->pathBlocks_0x304;
    for (script++; *script != TRAFFIC_OP_END; script += init_scriptOpWords_8c0460bc[*script]) {
        if (*script == TRAFFIC_OP_DRIVE) {
            *out++ = var_cpuPathBlocks_8c227e1c[script[1]];
        }
    }
    *out = (PathRecord *)-1;
}

/* For TRAFFIC_OP_SPAWN or TRAFFIC_OP_PARK. */
STATIC void initEntryState_8c026748(TrafficEntry *entry, Uint16 **scriptIp)
{
    TrafficEntry *e = entry;
    Vehicle *v;
    /* Left unset for PARK, which still stores them below, as in the
     * original. */
    PathRecord *seg;
    Uint16 *ip;
    float dist;
    float speed;
    Sint32 variantIdx;
    Sint32 *junction;
    const VariantDims *dims;
    GroundQueryResult ground;
    Sint32 i;

    if (*e->scriptBase_0x2f8 != TRAFFIC_OP_PARK) {
        seg = e->pathBlocks_0x304[0];
        ip = *scriptIp;
        ip += init_scriptOpWords_8c0460bc[TRAFFIC_OP_SPAWN];
        e->blockIndex_0x300 = 0;
        dist = e->spawnProgress_0x2e8 + 2.0f;
        while (1) {
            if (seg->length_0x00 > dist) {
                break;
            }
            dist -= seg->length_0x00;
            seg++;
            if (seg->length_0x00 == 0.0f) {
                seg = e->pathBlocks_0x304[++e->blockIndex_0x300];
                ip += init_scriptOpWords_8c0460bc[TRAFFIC_OP_DRIVE];
#ifdef NAOMI_FIX_TRAFFIC_SPAWN_PAST_PATH_END
                /* NAOMI has dead code here (it shapes the registers); the
                 * statement is a guess. */
                if (0) {
                    ip = *scriptIp;
                }
                if (seg == (PathRecord *)-1 || *ip != TRAFFIC_OP_DRIVE) {
                    e->blockIndex_0x300 = 0;
                    dist = 2.0f;
                    ip = init_scriptOpWords_8c0460bc[TRAFFIC_OP_SPAWN] + *scriptIp;
                    seg = e->pathBlocks_0x304[0];
                    break;
                }
#endif
            }
        }
    }

    v = &e->base;
    e->junction_0x404.vertexIds = 0;
    e->junction_0x404.count = 0;
    e->junction2_0x500.vertexIds = 0;
    e->junction2_0x500.count = 0;
    e->atGroundJunction_0x50c = 0;
    variantIdx = e->variantIndex_0x2e0;
    v->field_0x064 = 0;
    v->field_0x068 = 0;
    v->field_0x06c = 0;
    v->distanceTraveled_0x070 = 0;
    v->steerAngle_0x074 = 0;
    v->pitchAngle_0x078 = 0;
    v->rollAngle_0x07c = 0;
    v->blinker_0x080 = 0;

    if (var_timeOfDay_8c18ad20 != TIME_OF_DAY_NIGHT || *e->scriptBase_0x2f8 != TRAFFIC_OP_PARK ||
        !(junction = AttrQueryFindConvexPolygon_8c02e51c(&e->junction_0x404, v->posX_0x0f4,
                                                         v->posY_0x0f8, v->posZ_0x0fc)) ||
        *++junction == 0) {
        v->easyLightIntensity_0x0d8[0] = var_sceneParams_8c18ad24->rec0_0x0c[2][0];
        v->easyLightIntensity_0x0d8[1] = var_sceneParams_8c18ad24->rec0_0x0c[2][1];
        v->easyLightColor_0x0e0[0] = var_sceneParams_8c18ad24->rec0_0x0c[2][2];
        v->easyLightColor_0x0e0[1] = var_sceneParams_8c18ad24->rec0_0x0c[2][3];
        v->easyLightColor_0x0e0[2] = var_sceneParams_8c18ad24->rec0_0x0c[2][4];
        v->simpleLightIntensity_0x0c4[0] = var_sceneParams_8c18ad24->rec0_0x0c[1][0];
        v->simpleLightIntensity_0x0c4[1] = var_sceneParams_8c18ad24->rec0_0x0c[1][1];
        v->simpleLightColor_0x0cc[0] = var_sceneParams_8c18ad24->rec0_0x0c[1][2];
        v->simpleLightColor_0x0cc[1] = var_sceneParams_8c18ad24->rec0_0x0c[1][3];
        v->simpleLightColor_0x0cc[2] = var_sceneParams_8c18ad24->rec0_0x0c[1][4];
    } else {
        v->simpleLightIntensity_0x0c4[0] = var_nightLightIntensityOn_8c1bbdb0[0];
        v->simpleLightIntensity_0x0c4[1] = var_nightLightIntensityOn_8c1bbdb0[1];
        v->simpleLightColor_0x0cc[0] = var_nightLightColorOn_8c1bbdd0[0];
        v->simpleLightColor_0x0cc[1] = var_nightLightColorOn_8c1bbdd0[1];
        v->simpleLightColor_0x0cc[2] = var_nightLightColorOn_8c1bbdd0[2];
    }

    if (*e->scriptBase_0x2f8 != TRAFFIC_OP_PARK) {
        v->posX_0x0f4 = seg->x_0x04 + (dist - 2.0f) * seg->dirX_0x0c + e->originJitterX_0x2ec;
        v->posZ_0x0fc = seg->z_0x08 + (dist - 2.0f) * seg->dirZ_0x10 + e->originJitterZ_0x2f0;
    }

    GroundQueryFindPolygon_8c020914(&ground, v->posX_0x0f4, 0.0f, v->posZ_0x0fc);
    GroundProbeInterpolateHeight_8c020f7e(&ground, (NJS_POINT3 *)&v->posX_0x0f4);

    dims = &init_variantDims_8c0460c8[variantIdx];
    v->width_0x23c = dims->width;
    v->length_0x240 = dims->length;
    v->height_0x244 = dims->height;
    v->halfHeight_0x248 = dims->height / 2.0f;
    v->groundOffset_0x24c = dims->groundOffset;
    v->steering_0x258 = 0;
    v->mirror_0x268 = 0;
    v->pitchCos_0x270 = 1.0f;
    v->pitchSin_0x26c = 0.0f;

    if (*e->scriptBase_0x2f8 != TRAFFIC_OP_PARK) {
        v->headingDirZ_0x278 = seg->dirZ_0x10;
        v->headingDirX_0x274 = seg->dirX_0x0c;
    } else {
        v->headingDirZ_0x278 = njCos(v->heading_0x250);
        v->headingDirX_0x274 = njSin(v->heading_0x250);
    }

    v->probe0_0x100.x = v->posX_0x0f4 - v->width_0x23c * v->headingDirX_0x274;
    v->probe0_0x100.z = v->posZ_0x0fc - v->width_0x23c * v->headingDirZ_0x278;
    v->probe0_0x100.y = v->posY_0x0f8;
    v->probe2_0x118.y = v->posY_0x0f8;
    v->probe3_0x124.y = v->posY_0x0f8;
    v->ground0_0x190.vertexIds_0x08 = 0;
    v->ground0_0x190.count_0x0c = 0;
    v->ground1_0x1a0.vertexIds_0x08 = 0;
    v->ground1_0x1a0.count_0x0c = 0;
    v->ground2_0x1b0.vertexIds_0x08 = 0;
    v->ground2_0x1b0.count_0x0c = 0;
    v->ground3_0x1c0.vertexIds_0x08 = 0;
    v->ground3_0x1c0.count_0x0c = 0;
    v->driveState_0x2b4 = 0;
    v->pathRecord_0x2b8 = seg;
    v->blockDistance_0x2c0 = dist;
    v->recordDistance_0x2bc = dist;
    v->pathOffset_0x2c4 = 2.0f;
    v->busAheadFlag_0x2d4 = 0;
    v->lightFadeState_0x2d8 = 0;
    v->lightFadeTrigger_0x2dc = 0;

    if (*e->scriptBase_0x2f8 != TRAFFIC_OP_PARK) {
        speed = ip[2];
        e->cruiseSpeed_0x414 = speed / 65536.0f;
        v->speed_0x27c = e->cruiseSpeed_0x414 / 2.0f;
        for (i = 1; i < 4; i++) {
            v->accelHistory_0x280[i] = 0.0f;
        }
        v->accelRate_0x290 = init_variantAccel_8c0461c8[variantIdx];
        e->followSpeedCap_0x418 = 9999.0f;
        e->obstacleLimitActive_0x424 = 0;
        e->stopLimitActive_0x428 = 0;
        e->lookaheadMargin_0x41c = RAND_UNIT() + 1.0f;
        e->turnState_0x42c = 0;
        e->signalWaitState_0x448 = 0;
        e->signalWaitId_0x450 = 0xffffffff;
        e->crossingWaitState_0x458 = 0;
        e->heldCrossingId_0x498 = 0;
        e->mergeWaitState_0x468 = 0;
        e->laneChangeState_0x474 = 0;
        ip += init_scriptOpWords_8c0460bc[TRAFFIC_OP_DRIVE];
        *scriptIp = ip;
        e->busDistance_0x490 = 9999.0f;
        e->lookaheadCacheLen_0x4ec = 0.0f;
        e->lookaheadCursor_0x4f4 = seg;
        e->lookaheadCursorBlock_0x4f8 = e->blockIndex_0x300;
        e->lookaheadCursorDist_0x4fc = dist + 2.5f;
        TrafficLookaheadInit_8c02df3c(e);
    } else {
        v->speed_0x27c = 0.0f;
    }
}

/* Re-aims the body at its front point. */
void TrafficUpdateHeading_8c026bc4(Vehicle *vehicle)
{
    Vehicle *v = vehicle;
    float dx = v->probe0_0x100.x - v->posX_0x0f4;
    float dz = v->probe0_0x100.z - v->posZ_0x0fc;
    float dist = njSqrt(dx * dx + dz * dz);
    float dirX, dirZ;
    float halfDx, halfDz;
    int angle;

    v->headingDirX_0x274 = dirX = dx / dist;
    v->headingDirZ_0x278 = dirZ = dz / dist;

    v->probe0_0x100.x = dirX * v->width_0x23c + v->posX_0x0f4;
    v->probe0_0x100.z = dirZ * v->width_0x23c + v->posZ_0x0fc;
    v->probe1_0x10c.x = dirX * v->length_0x240 + v->posX_0x0f4;
    v->probe1_0x10c.z = dirZ * v->length_0x240 + v->posZ_0x0fc;

    halfDz = v->halfHeight_0x248 * dirZ;
    halfDx = v->halfHeight_0x248 * dirX;
    v->probe2_0x118.x = v->posX_0x0f4 - halfDz;
    v->probe2_0x118.z = v->posZ_0x0fc + halfDx;
    v->probe3_0x124.x = v->posX_0x0f4 + halfDz;
    v->probe3_0x124.z = v->posZ_0x0fc - halfDx;

    angle = (int)((acosf(dirZ) * 65536.0) / 6.283184);
    if (dirX < 0.0f) {
        angle = -angle;
    }
    v->heading_0x250 = angle;
}


/* Returns 0 once the path block runs out, leaving the position alone. */
Sint32 TrafficAdvanceOnPath_8c026ca2(Vehicle *vehicle)
{
    TrafficEntry *e = (TrafficEntry *)vehicle;
    PathRecord *seg = e->base.pathRecord_0x2b8;
    float dist = e->base.recordDistance_0x2bc;
    float segX, segY;
    float dx, dy, len;
    Sint32 angle;

    while (1) {
        if (seg->length_0x00 > dist) {
            break;
        }
        dist -= seg->length_0x00;
        seg++;
        if (seg->length_0x00 == 0.0f) {
            e->base.pathRecord_0x2b8 = seg;
            e->base.recordDistance_0x2bc = dist;
            e->base.blockDistance_0x2c0 = dist;
            return 0;
        }
    }

    e->base.pathRecord_0x2b8 = seg;
    e->base.recordDistance_0x2bc = dist;

    segX = e->base.pathPointX_0x0ec = dist * seg->dirX_0x0c + seg->x_0x04 + e->originJitterX_0x2ec;
    segY = e->base.pathPointZ_0x0f0 = dist * seg->dirZ_0x10 + seg->z_0x08 + e->originJitterZ_0x2f0;

    dx = e->base.posX_0x0f4 - segX;
    dy = e->base.posZ_0x0fc - segY;
    len = njSqrt(dx * dx + dy * dy);
    dx /= len;
    dy /= len;

    e->base.posX_0x0f4 = e->base.pathOffset_0x2c4 * dx + segX;
    e->base.posZ_0x0fc = e->base.pathOffset_0x2c4 * dy + segY;

    angle = (Sint32)((acosf(dy) * 65536.0) / 6.283184);
    if (dx <= 0.0f) {
        angle = -angle;
    }
    e->base.targetHeading_0x254 = angle;

    return 1;
}

/* Turns a loaded *_MAC_CPU1.DAT's self-relative offsets into pointers. */
void TrafficRelocatePlacementTable_8c026da4(void *handle)
{
    Sint32 *outer;
    TrafficPlacement *rec;

    for (outer = (Sint32 *)handle; *outer != 0; outer++) {
        *outer += (Sint32)handle;
        rec = (TrafficPlacement *)*outer;
        for (; rec->script_0x04 != NULL; rec++) {
            rec->script_0x04 = (Uint16 *)((Uint8 *)rec->script_0x04 + (Sint32)handle);
        }
    }
}

/* Sets var_trafficSignalFrames_8c227e24[id] to 1 for every signal id a
 * SIGNAL_WAIT in the current segment's placement scripts names, 0 for the
 * rest; all ids up to maxId when the segment lists no scene object types. */
void TrafficMarkSignalIdsInUse_8c026dcc(int maxId)
{
    CourseSegment *seg;
    Uint8 *typeIds;
    TrafficPlacement *rec;
    Uint16 *ip;
    int i;

    seg = StopGetSegment_8c02cd6a(var_currentSegment_8c228708);
    if ((typeIds = seg->sceneObjectTypeIds_0x14) != NULL) {
        for (i = 0; i < maxId; i++) {
            var_trafficSignalFrames_8c227e24[i] = 0;
        }

        for (; *typeIds != 0xff; typeIds++) {
            for (rec = ((TrafficPlacement **)var_currentCourse_8c1bb868.macCpu1_0x24)[*typeIds];
                 rec->script_0x04 != NULL; rec++) {
                for (ip = rec->script_0x04; *ip != TRAFFIC_OP_END; ip += init_scriptOpWords_8c0460bc[*ip]) {
                    if (*ip == TRAFFIC_OP_SIGNAL_WAIT) {
                        var_trafficSignalFrames_8c227e24[ip[1]] = 1;
                    }
                }
            }
        }
    } else {
        for (i = 0; i <= maxId; i++) {
            var_trafficSignalFrames_8c227e24[i] = 1;
        }
    }
}

/* Walks the TrafficPathScanNext_8c02f212 hits from `other` and returns the
 * speed `vehicle` may drive at without hitting one ahead of it (9999.0f = no
 * limit). Hits behind `vehicle` get their followSpeedCap_0x418 set instead.
 * The scan stops at the player bus. */
float TrafficComputeBlockedSpeed_8c026eaa(Vehicle *vehicle, TrafficEntry *other)
{
    Vehicle *o;
    float result = 9999.0f;
    float dx, dz;
    float bx, bz;

    for (; other != NULL; other = (TrafficEntry *)TrafficPathScanNext_8c02f212()) {
        o = &other->base;
        if (other != (TrafficEntry *)var_playerBus_8c1bbd9c) {
            if (vehicle->blockDistance_0x2c0 < o->blockDistance_0x2c0) {
                result = o->speed_0x27c - 0.18518518f;
                if (result < 0.0f) {
                    result = 0.0f;
                }
            } else {
                other->followSpeedCap_0x418 = vehicle->speed_0x27c - 0.18518518f;
                if (other->followSpeedCap_0x418 < 0.0f) {
                    other->followSpeedCap_0x418 = 0.0f;
                }
            }
        } else {
            dx = o->probe0_0x100.x - o->posX_0x0f4;
            dz = o->probe0_0x100.z - o->posZ_0x0fc;
            bx = o->probe0_0x100.x - var_busState_8c1bb9d0.base.posX_0x0f4;
            bz = o->probe0_0x100.z - var_busState_8c1bb9d0.base.posZ_0x0fc;
            if (dx * bx + dz * bz < 0.0f) {
                result = var_busState_8c1bb9d0.base.speed_0x27c - 0.18518518f;
                if (result < 0.0f) {
                    result = 0.0f;
                }
            }
            break;
        }
    }

    return result;
}

void TrafficBlinkTurnSignal_8c026f7e(Vehicle *vehicle)
{
    TrafficEntry *e = (TrafficEntry *)vehicle;

    if ((e->base.blinkCounter_0x260++ & 0x10) == 0) {
        if (e->laneChangeDir_0x47c == 0) {
            e->base.blinker_0x080 |= 2;
        } else {
            e->base.blinker_0x080 |= 4;
        }
    }
}

/* Distance to the end of the current path block. */
float TrafficRemainingPathDistance_8c026fb0(Vehicle *vehicle)
{
    PathRecord *seg = vehicle->pathRecord_0x2b8;
    float remaining = -vehicle->recordDistance_0x2bc;

    do {
        remaining += seg->length_0x00;
        seg++;
    } while (seg->length_0x00 != 0.0f);

    return remaining;
}

void TrafficSeekPathRecord_8c026fcc(Vehicle *vehicle, PathRecord *seg)
{
    TrafficEntry *e = (TrafficEntry *)vehicle;
    Vehicle *v = vehicle;
    float dist = v->blockDistance_0x2c0;

    while (1) {
        if (seg->length_0x00 > dist) {
            break;
        }
        dist -= seg->length_0x00;
        seg++;
        if (seg->length_0x00 == 0.0f) {
            seg = e->pathBlocks_0x304[++e->blockIndex_0x300];
        }
    }

    e->pathBlocks_0x304[e->blockIndex_0x300] = seg;
    v->pathRecord_0x2b8 = seg;
    v->recordDistance_0x2bc = dist;
}


/* Runs the script up to the next halt. Returns 0 when it reaches END
 * before any SPAWN or DRIVE on this call. */
Sint32 TrafficRunEntryScript_8c027012(TrafficEntry *e)
{
    Vehicle *v = &e->base;
    Uint16 *ip = e->scriptCursor_0x2fc;
    Sint32 spawned = FALSE;
    Sint32 running = TRUE;
    float speed;

    /* An unknown opcode hangs, as in the original. */
    while (running) {
        switch (*ip) {
        case TRAFFIC_OP_SPAWN:
            initEntryState_8c026748(e, &ip);
            e->spawnProgress_0x2e8 = 0.0f;
            spawned = TRUE;
            break;
        case TRAFFIC_OP_DRIVE:
            /* Halts without consuming itself: it runs on the next call. */
            if (spawned) {
                running = FALSE;
                break;
            }
            spawned = TRUE;
            ip += 2;
            v->pathRecord_0x2b8 = e->pathBlocks_0x304[++e->blockIndex_0x300];
            speed = *ip++;
            e->cruiseSpeed_0x414 = speed / 65536.0f;
#ifdef NAOMI_OVERRIDE_TRAFFIC_SPEED
            if (var_tampered_8c173ca8 == 1) {
                e->cruiseSpeed_0x414 = 100.0f;
            }
#endif
            break;
        case TRAFFIC_OP_TURN_LEFT:
            ip++;
            e->turnState_0x42c = 1;
            e->turnDir_0x430 = 0;
            e->turnStartSignalId_0x434 = *ip++;
            e->turnEndSignalId_0x438 = *ip++;
            break;
        case TRAFFIC_OP_TURN_RIGHT:
            ip++;
            e->turnState_0x42c = 1;
            e->turnDir_0x430 = 1;
            e->turnStartSignalId_0x434 = *ip++;
            e->turnEndSignalId_0x438 = *ip++;
            break;
        case TRAFFIC_OP_NOP:
            ip++;
            ip++;
            ip++;
            break;
        case TRAFFIC_OP_SIGNAL_WAIT:
            ip++;
            e->signalWaitState_0x448 = 2;
            e->signalWaitId_0x450 = *ip++;
            e->signalWaitArmedBlock_0x454 = e->blockIndex_0x300;
            break;
        case TRAFFIC_OP_CROSSING_WAIT:
            ip++;
            e->crossingWaitState_0x458 = 2;
            e->crossingId_0x45c = *ip++;
            e->crossingExitSignalId_0x460 = *ip++;
            e->crossingArmedBlock_0x464 = e->blockIndex_0x300;
            break;
        case TRAFFIC_OP_MERGE_WAIT:
            ip++;
            e->mergeWaitState_0x468 = 2;
            e->mergeWaitSignalId_0x46c = *ip++;
            e->mergeWaitArmedBlock_0x470 = e->blockIndex_0x300;
            break;
        case TRAFFIC_OP_LANE_CHANGE:
            ip++;
            e->laneChangeState_0x474 = 1;
            e->laneChangeSignalId_0x478 = *ip++;
            e->laneChangeDir_0x47c = *ip++;
            e->laneChangePath_0x484 = var_cpuPathBlocks_8c227e1c[*ip++];
            e->laneChangeArmedBlock_0x480 = e->blockIndex_0x300;
            break;
        case TRAFFIC_OP_END:
            if (spawned) {
                running = FALSE;
            } else {
                return 0;
            }
            break;
        case TRAFFIC_OP_PARK:
            ip++;
            v->posX_0x0f4 = (float)*ip++ / 10.0f;
            v->posZ_0x0fc = (float)*ip++ / 10.0f;
            v->heading_0x250 = *ip;
            v->targetHeading_0x254 = v->heading_0x250 + 0x8000;
            initEntryState_8c026748(e, &ip);
            running = FALSE;
            break;
        }
    }

    e->scriptCursor_0x2fc = ip;
    return 1;
}

/* Returns 0 only when the task can't be allocated or the spawn box is
 * occupied. Typecodes 0x1c/0x1e only run on the days in init_dayMasks_8c046208. */
STATIC Sint32 spawnEntry_8c0272b8(Uint16 typeCode, Uint16 *script, float progress)
{
    Task *task;
    TrafficEntry *e;
    Vehicle *v;
    Uint32 mask;
    Sint32 code;

    if ((typeCode & 0xff) == 0x1c || (typeCode & 0xff) == 0x1e) {
        mask = 1;
        mask <<= var_progress_8c1ba1cc.days_0x00 - 1;
        if ((mask &
             init_dayMasks_8c046208[var_route_8c18ad1c][var_timeOfDay_8c18ad20]) == 0) {
            return 1;
        }
    }

    if (*script != TRAFFIC_OP_PARK) {
        if (!TaskInstall_8c014ae8(var_tasks_8c1bac28, TrafficDriveVehicleTask_8c025b98, &task, (void **)&e, 0x514)) {
            return 0;
        }
        e->isParked_0x2e4 = 0;
    } else {
        if (!TaskInstall_8c014ae8(var_tasks_8c1bac28, TrafficDriveParkedTask_8c02656a, &task, (void **)&e, 0x514)) {
            return 0;
        }
        e->isParked_0x2e4 = 1;
    }

    v = &e->base;
    if (typeCode & TRAFFIC_TYPE_NO_LOOP) {
        e->animKind_0x48c = 4;
    } else {
        e->animKind_0x48c = 3;
    }

    if (typeCode & TRAFFIC_TYPE_ELEVATED) {
        v->groundProbeFn_0x2c8 = GroundProbeTrackPolygonAtHeight_8c021290;
        v->convexQueryFn_0x2cc = AttrQueryFindConvexPolygonAtHeight_8c02eab4;
    } else {
        v->groundProbeFn_0x2c8 = GroundProbeTrackPolygon_8c020b6c;
        v->convexQueryFn_0x2cc = AttrQueryFindConvexPolygon_8c02e51c;
    }

    typeCode &= TRAFFIC_TYPE_SLOT_MASK;
    e->variantIndex_0x2e0 = typeCode >> 1;

    if (var_routeModelSlots_8c1bbddc[typeCode].texlist_0x08 == (NJS_TEXLIST *)-1) {
        /* Reported as spawned, as in the original. */
        TaskUninstall_8c014b66(task);
        return 1;
    }

    e->extraLightFlags_0x510 = 0;
    if (typeCode == 0x14 || typeCode == 0x16) {
        if (AsqGetRandomA_8c012166() & 1) {
            e->extraLightFlags_0x510 |= 0x40;
        }
    }

    if (*script != TRAFFIC_OP_PARK) {
        TrafficResolvePathBlocks_8c026710(e, script);

        if (TrafficPathScanFirst_8c02f0c8(task, e, e->pathBlocks_0x304[0], 0, progress, 8.0f)) {
            TaskUninstall_8c014b66(task);
            return 0;
        }

        e->spawnProgress_0x2e8 = progress;
        e->originJitterX_0x2ec = RAND_RANGE(-0.5f, 0.5f);
        e->originJitterZ_0x2f0 = RAND_RANGE(-0.5f, 0.5f);
    }

    e->spawnPresetId_0x2f4 = var_activeTrafficPreset_8c227e14;
    e->scriptCursor_0x2fc = e->scriptBase_0x2f8 = script;

    e->base.parts.texlistLarge_0x004 = var_routeModelSlots_8c1bbddc[typeCode].texlist_0x08;
    e->base.parts.modelLarge_0x00c = var_routeModelSlots_8c1bbddc[typeCode].nj_0x0c;
    code = typeCode;
    e->base.parts.texlistSmall_0x008 = var_routeModelSlots_8c1bbddc[code + 1].texlist_0x08;
    e->base.parts.modelSmall_0x010 = var_routeModelSlots_8c1bbddc[code + 1].nj_0x0c;
    e->base.parts.shadowModel_0x014 = var_trafficModels_8c1bc3f4[init_variantBodyType_8c04622c[e->variantIndex_0x2e0]].njDest;

    BusDrawBindVehicleParts_8c02786c(&e->base.parts, typeCode);
    TrafficRunEntryScript_8c027012(e);

    if (*script != TRAFFIC_OP_PARK) {
        TrafficAdvanceOnPath_8c026ca2(v);
    }
    TrafficUpdateHeading_8c026bc4(v);

    return 1;
}

/* DrawFn; flag selects the mirror view's light direction. */
STATIC void applyLighting_8c02756a(int flag)
{
    NJS_VECTOR *dir;

    if (flag == 0) {
        dir = &var_busSimpleLightDir_8c227db8;
    } else {
        dir = &var_mirrorLightDir_8c227dc4;
    }

    njCnkSetSimpleLight(dir->x, dir->y, dir->z);
    njCnkSetEasyLight(dir->x, dir->y, dir->z);
}

/* Spawns the active preset's placements in turn and runs the traffic tasks. */
STATIC void updateTask_8c0275d4(TrafficUpdateTask *task, void *state)
{
    TrafficPlacement *rec;
    Uint32 presetMask;
    Sint32 presetId;

    (void)state;

    if (var_runState_8c2285c4.runPhase_0x00 == 0) {
        return;
    }

    var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariCpu_0x18;
    var_activeAttrGrid_8c228b3c = var_currentCourse_8c1bb868.attrCpu_0x20;
    SignalClearCrossingOccupied_8c028958();
    var_occupiedGroup_8c228b44 = (Sint32 *)-1;

    presetMask = var_busState_8c1bb9d0.scenePresetIds_0x3bc & ATTR_MARK_TRAFFIC_PRESET_MASK;
    if (task->presetState_0x0c != 0) {
        if (presetMask != 0) {
            presetId = (Sint32)presetMask >> ATTR_MARK_TRAFFIC_PRESET_SHIFT;
            if (var_activeTrafficPreset_8c227e14 != presetId) {
                var_activeTrafficPreset_8c227e14 = presetId;
                task->queuedItem_0x18 = (TrafficPlacement *)var_trafficPresetTable_8c227e18[var_activeTrafficPreset_8c227e14];
                task->presetState_0x0c = 0;
            }
        }
    } else if (presetMask == 0) {
        task->presetState_0x0c = 2;
    }

    rec = task->queuedItem_0x18;
    if (rec->script_0x04 != NULL) {
        if (task->counter_0x08++ > (Sint32)rec->threshold_0x02) {
            if ((task->presetState_0x0c != 1 && rec->progress_0x08 != 0.0f) ||
                spawnEntry_8c0272b8(rec->typeCode_0x00, rec->script_0x04,
                                    rec->progress_0x08)) {
                task->queuedItem_0x18 = rec + 1;
                task->counter_0x08 = 0;
            }
        }
    }

    RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, applyLighting_8c02756a, 0);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, applyLighting_8c02756a, 1);
    TaskRunGroup_8c014b42(var_tasks_8c1bac28);
}

/* At night, also caches the scene's light on/off levels and their 20-frame
 * fade steps. */
void TrafficInit_8c02769e(void)
{
    TrafficUpdateTask *task;
    void *state;

    var_cpuPathBlocks_8c227e1c = var_currentCourse_8c1bb868.lineCpu_0x1c;
    var_trafficPresetTable_8c227e18 = (Sint32 *)var_currentCourse_8c1bb868.macCpu1_0x24;

    switch (var_route_8c18ad1c) {
    case ROUTE_WANGAN:
        var_signalGroups_8c228b40 = init_signalGroupsWangan_8c04c980;
        break;
    case ROUTE_SHINJUKU:
        var_signalGroups_8c228b40 = init_signalGroupsShinjuku_8c04caec;
        break;
    case ROUTE_OME:
        var_signalGroups_8c228b40 = init_signalGroupsOme_8c04cd38;
        break;
    }

    if (var_timeOfDay_8c18ad20 == TIME_OF_DAY_NIGHT) {
        var_nightLightIntensityOn_8c1bbdb0[0] = var_sceneParams_8c18ad24->rec0_0x0c[2][0];
        var_nightLightIntensityOn_8c1bbdb0[1] = var_sceneParams_8c18ad24->rec0_0x0c[2][1];
        var_nightLightColorOn_8c1bbdd0[0] = var_sceneParams_8c18ad24->rec0_0x0c[2][2];
        var_nightLightColorOn_8c1bbdd0[1] = var_sceneParams_8c18ad24->rec0_0x0c[2][3];
        var_nightLightColorOn_8c1bbdd0[2] = var_sceneParams_8c18ad24->rec0_0x0c[2][4];
        var_nightLightIntensityOff_8c1bbda8[0] = var_sceneParams_8c18ad24->rec0_0x0c[1][0];
        var_nightLightIntensityOff_8c1bbda8[1] = var_sceneParams_8c18ad24->rec0_0x0c[1][1];
        var_nightLightColorOff_8c1bbdc4[0] = var_sceneParams_8c18ad24->rec0_0x0c[1][2];
        var_nightLightColorOff_8c1bbdc4[1] = var_sceneParams_8c18ad24->rec0_0x0c[1][3];
        var_nightLightColorOff_8c1bbdc4[2] = var_sceneParams_8c18ad24->rec0_0x0c[1][4];

        var_nightLightIntensityStep_8c1bbda0[0] = (var_nightLightIntensityOn_8c1bbdb0[0] - var_nightLightIntensityOff_8c1bbda8[0]) / 20.0f;
        var_nightLightIntensityStep_8c1bbda0[1] = (var_nightLightIntensityOn_8c1bbdb0[1] - var_nightLightIntensityOff_8c1bbda8[1]) / 20.0f;
        var_nightLightColorStep_8c1bbdb8[0] = (var_nightLightColorOn_8c1bbdd0[0] - var_nightLightColorOff_8c1bbdc4[0]) / 20.0f;
        var_nightLightColorStep_8c1bbdb8[1] = (var_nightLightColorOn_8c1bbdd0[1] - var_nightLightColorOff_8c1bbdc4[1]) / 20.0f;
        var_nightLightColorStep_8c1bbdb8[2] = (var_nightLightColorOn_8c1bbdd0[2] - var_nightLightColorOff_8c1bbdc4[2]) / 20.0f;
    }

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, updateTask_8c0275d4, (Task **)&task, &state, 0);
    task->queuedItem_0x18 = (TrafficPlacement *)var_trafficPresetTable_8c227e18[var_activeTrafficPreset_8c227e14];
    task->counter_0x08 = 0;
    task->presetState_0x0c = 1;

    SignalClearCrossingOccupied_8c028958();
}
