/* 8c026710 */
#ifndef _026710_TRAFFIC_H
#define _026710_TRAFFIC_H

#include <shinobi.h>

#include "020914_ground_query.h" /* GroundQueryResult */
#include "02e51c_attr_query.h" /* AttrQueryResult */

/* Vehicle speeds are in metres per physics frame. */
#define PHYSICS_FPS 30
#define SPEED_PER_KMH (3.6f * PHYSICS_FPS)
#define KMH_TO_SPEED(kmh) \
    ((kmh) / SPEED_PER_KMH)

typedef void *(*AttrQueryFn)(AttrQueryResult *out, float x, float y, float z);

/* One straight piece of a course line (lineCpu_0x1c for traffic, lineBus_0x08
 * for the bus): it starts at (x, z) and runs length along the unit direction
 * (dirX, dirZ). A block is a run of these ended by length == 0. */
typedef struct {
    float length_0x00;
    float x_0x04;
    float z_0x08;
    float dirX_0x0c;
    float dirZ_0x10;
} PathRecord;

/* TrafficPlacement typeCode bits. The slot indexes var_routeModelSlots_8c1bbddc
 * (always even: the large LOD, slot + 1 the small one); halved, it is the
 * variant index. */
#define TRAFFIC_TYPE_NO_LOOP   0x8000 /* despawn at script end, never restart */
#define TRAFFIC_TYPE_ELEVATED  0x4000 /* ground probes match polygon height */
#define TRAFFIC_TYPE_SLOT_MASK 0x0fff

/* Traffic script opcodes. A script is SPAWN, then per path block a DRIVE
 * and the cues armed for that block, then END; or PARK, END. Signal ids are
 * attr ids of the junction regions (TrafficEntry.signalId_0x410). */
#define TRAFFIC_OP_SPAWN         0
#define TRAFFIC_OP_DRIVE         1
#define TRAFFIC_OP_TURN_LEFT     2
#define TRAFFIC_OP_TURN_RIGHT    3
#define TRAFFIC_OP_NOP           4 /* 3 words, skipped; no script has one */
#define TRAFFIC_OP_SIGNAL_WAIT   5
#define TRAFFIC_OP_CROSSING_WAIT 6
#define TRAFFIC_OP_MERGE_WAIT    7
#define TRAFFIC_OP_LANE_CHANGE   8
#define TRAFFIC_OP_END           9
#define TRAFFIC_OP_PARK          10

/* Script instructions, as the words they are made of. */
/* On block 0, at the placement's progress. */
#define TRAFFIC_SPAWN() TRAFFIC_OP_SPAWN
/* block indexes lineCpu_0x1c; speed is the cruise speed * 65536. */
#define TRAFFIC_DRIVE(block, speed) TRAFFIC_OP_DRIVE, block, speed
/* A DRIVE speed. The scripts were made with 65520, not 65536, per unit. */
#define TRAFFIC_KMH(kmh) ((kmh) * 65520 / SPEED_PER_KMH)
/* Blink from startSignalId until endSignalId. */
#define TRAFFIC_TURN_LEFT(startSignalId, endSignalId) \
    TRAFFIC_OP_TURN_LEFT, startSignalId, endSignalId
#define TRAFFIC_TURN_RIGHT(startSignalId, endSignalId) \
    TRAFFIC_OP_TURN_RIGHT, startSignalId, endSignalId
/* Stop at the block's end until the signal shows frame 1 and the junction
 * is clear. */
#define TRAFFIC_SIGNAL_WAIT(signalId) TRAFFIC_OP_SIGNAL_WAIT, signalId
/* Stop while crossingId has pedestrians; mark it occupied until
 * exitSignalId. */
#define TRAFFIC_CROSSING_WAIT(crossingId, exitSignalId) \
    TRAFFIC_OP_CROSSING_WAIT, crossingId, exitSignalId
/* Stop while anyone else is on signalId. */
#define TRAFFIC_MERGE_WAIT(signalId) TRAFFIC_OP_MERGE_WAIT, signalId
/* From signalId, blink (dir 0 left) and move onto block. */
#define TRAFFIC_LANE_CHANGE(signalId, dir, block) \
    TRAFFIC_OP_LANE_CHANGE, signalId, dir, block
#define TRAFFIC_END() TRAFFIC_OP_END
/* Parked at (xTenths, zTenths) / 10, heading in BAMS. */
#define TRAFFIC_PARK(xTenths, zTenths, heading) \
    TRAFFIC_OP_PARK, xTenths, zTenths, heading

/* One CPU-vehicle placement record from the course's *_MAC_CPU1.DAT; a run
 * of these is ended by script == NULL. `script` is stored as an offset from
 * the file base until relocated. */
typedef struct {
    Uint16 typeCode_0x00;
    Uint16 threshold_0x02; /* frames after the previous record */
    Uint16 *script_0x04;
    float progress_0x08; /* start distance along the path */
} TrafficPlacement;

/* A vehicle's models and the nodes BusDrawBindVehicleParts_8c02786c picks out of
 * them. */
typedef struct {
    Uint32 typeCode_0x000;
    NJS_TEXLIST *texlistLarge_0x004;
    /* Far LOD; the bus has none and leaves them unset. */
    NJS_TEXLIST *texlistSmall_0x008;
    NJS_OBJECT *modelLarge_0x00c;
    void *modelSmall_0x010;
    void *shadowModel_0x014;
    /* Nodes of modelLarge_0x00c. Whether rearWheelB_0x028 and the turn lamps
     * exist depends on typeCode_0x000; the bus is type 0x1a. */
    NJS_OBJECT *bodyNode_0x018;
    NJS_OBJECT *frontWheelA_0x01c;
    NJS_OBJECT *frontWheelB_0x020;
    NJS_OBJECT *rearWheelA_0x024;
    NJS_OBJECT *rearWheelB_0x028;
    /* Shown from bits 0-4 of blinker_0x080: 0 brake, 1/2 turn signals,
     * 3/4 running lights (forced on at night/evening on the bus). */
    NJS_OBJECT *blinkerLights_0x02c[5];
    NJS_OBJECT *turnLampA_0x040;
    NJS_OBJECT *turnLampB_0x044;
    NJS_OBJECT *turnLampC_0x048;
    /* Body variants of typeCode 0x1a (the bus), one per route for day and
     * evening and one per route for night; unset for any other type. */
    NJS_OBJECT *bodyDay0_0x04c;
    NJS_OBJECT *bodyDay1_0x050;
    NJS_OBJECT *bodyDay2_0x054;
    NJS_OBJECT *bodyNight0_0x058;
    NJS_OBJECT *bodyNight1_0x05c;
    NJS_OBJECT *bodyNight2_0x060;
} VehicleParts;

/* State common to every vehicle: the first member of TrafficEntry and of
 * BusState (1ba1c8_globals.h). Where a slot means different things on the
 * bus and on CPU traffic, its comment says what it is on each. */
typedef struct {
    VehicleParts parts;
    /* Zeroed, never read. */
    Uint32 field_0x064;
    Uint32 field_0x068;
    Uint32 field_0x06c;

    /* Animation angles, BAMS. distanceTraveled spins the wheels (one world
     * unit per revolution). On the bus, pitch comes off a 4-frame
     * acceleration sum, roll off yaw rate times speed; both stay within a
     * few degrees. */
    Sint32 distanceTraveled_0x070;
    Sint32 steerAngle_0x074;
    Sint32 pitchAngle_0x078;
    Sint32 rollAngle_0x07c;
    Uint32 blinker_0x080;

    NJS_MATRIX worldMatrix_0x084;

    /* On the bus, a copy of the course's primary directional light row,
     * var_sceneParams_8c18ad24->rec0_0x0c[0]. */
    float simpleLightIntensity_0x0c4[2];
    float simpleLightColor_0x0cc[3];
    float easyLightIntensity_0x0d8[2];
    float easyLightColor_0x0e0[3];
    float pathPointX_0x0ec;
    float pathPointZ_0x0f0;

    /* Passed whole as one float[3]. */
    float posX_0x0f4;
    float posY_0x0f8;
    float posZ_0x0fc;

    /* Probe points, from posX_0x0f4 along n, the unit vector towards probe0,
     * and sideways by A = -s / B = +s.
     * Bus (BusDriveSampleGround_8c023938, s = 1.25):
     *   probe0 = pos + 4.9n, probe1 = pos + 8n, probe2/3 = pos + A/B,
     *   probe4 = probe1 + A, probe5 = pos + B (repeats probe3; probe1 + B
     *   was meant, see probe11), probe6/7 = pos - 2.6n + A/B,
     *   probe8/9 = pos - 2.6n + A/2 / B/2, probe10/11 = probe1 + A/B
     *   (probe10 repeats probe4).
     *   pos moves away from probe0 while driving: probe0 is the rear axle,
     *   probe1 the tail, pos - 2.6n the nose. placeBus_8c023310 seeds only
     *   probe0's and probe1's x/z; probe4/5's heights average into
     *   probe0.y. ground<k> is sampled under probe<k+2>.
     * Traffic (TrafficUpdateHeading_8c026bc4, s = halfHeight_0x248):
     *   probe0 = pos + width_0x23c n, probe1 = pos + length_0x240 n,
     *   probe2/3 = pos + A/B. ground0/1 are sampled under probe2/3 and
     *   ground2 under probe0 (unlike the bus); ground3 is only cleared.
     *   probe4-11 and ground4-9 are unused.
     * Clearing a ground sample's count_0x0c forces a re-probe. */
    NJS_POINT3 probe0_0x100;
    NJS_POINT3 probe1_0x10c;
    NJS_POINT3 probe2_0x118;
    NJS_POINT3 probe3_0x124;
    NJS_POINT3 probe4_0x130;
    NJS_POINT3 probe5_0x13c;
    NJS_POINT3 probe6_0x148;
    NJS_POINT3 probe7_0x154;
    NJS_POINT3 probe8_0x160;
    NJS_POINT3 probe9_0x16c;
    NJS_POINT3 probe10_0x178;
    NJS_POINT3 probe11_0x184;

    GroundQueryResult ground0_0x190;
    GroundQueryResult ground1_0x1a0;
    GroundQueryResult ground2_0x1b0;
    GroundQueryResult ground3_0x1c0;
    GroundQueryResult ground4_0x1d0;
    GroundQueryResult ground5_0x1e0;
    GroundQueryResult ground6_0x1f0;
    GroundQueryResult ground7_0x200;
    GroundQueryResult ground8_0x210;
    GroundQueryResult ground9_0x220;

    /* Bus only: probe0 - pos (x,z). */
    float headingX_0x230;
    Sint32 field_0x234;  /* never used; the pair has no y */
    float headingZ_0x238;
    /* Probe distances (see probe0_0x100). Constants on the bus, set by
     * placeBus_8c023310 except length_0x240; the bus reads none of them. */
    float width_0x23c;
    float length_0x240;
    float height_0x244;
    float halfHeight_0x248;
    float groundOffset_0x24c;

    Sint32 heading_0x250;
    Sint32 targetHeading_0x254;
    /* Steering angle, BAMS; drives steerAngle_0x074. */
    Sint32 steering_0x258;

    /* Bus only: turn signal, 0 = off, 1 = left, 2 = right. */
    int signalSide_0x25c;
    Uint32 blinkCounter_0x260;
    /* Never used. */
    Uint32 field_0x264;

    /* Bus: a MirrorSelect. Traffic: set while drawn in the mirror view. */
    Sint32 mirror_0x268;

    float pitchSin_0x26c;
    float pitchCos_0x270;
    /* Unit vector (x,z); on the bus seeded from the spawn stop area's
     * direction. */
    float headingDirX_0x274;
    float headingDirZ_0x278;
    float speed_0x27c;
    float accelHistory_0x280[4]; /* recent speed deltas, oldest first */

    float accelRate_0x290; /* not used by the bus */
    Sint32 field_0x294;
    Sint32 field_0x298;

    /* Collision knockback direction (unit vector). On the bus,
     * dirX2/dirZ2 hold a copy; role unclear. */
    float dirX_0x29c;
    float dirZ_0x2a0;

    Sint32 field_0x2a4;  /* never used */
    Sint32 field_0x2a8;  /* never used */
    float dirX2_0x2ac;
    float dirZ2_0x2b0;

    /* Bus: 0 = stopped at a bus stop (doorState_0x3c0 runs here),
     * 1 = driving, 2 = knockback after a collision, 3 = halted for good,
     * 4 = braking down to 3.
     * Traffic: 0 = driving, 1 = knockback, 2 = driving while easing back
     * onto the path after a knockback, 3 = waiting for the spawn box to
     * clear after a script reload. */
    Sint32 driveState_0x2b4;

    /* placeBus_8c023310 seeds the bus's with its spawn stop's
     * (StopGetArea_8c02cd7a). */
    PathRecord *pathRecord_0x2b8;
    float recordDistance_0x2bc; /* along pathRecord_0x2b8 */
    float blockDistance_0x2c0; /* from the start of the path block */
    /* Body distance from its path point; 2.0 once settled. */
    float pathOffset_0x2c4;
    GroundProbeFn groundProbeFn_0x2c8;
    AttrQueryFn convexQueryFn_0x2cc;
    AttrQueryFn polygonQueryFn_0x2d0; /* bus only */
    Uint32 busAheadFlag_0x2d4;
    Uint32 lightFadeState_0x2d8;
    Uint32 lightFadeTrigger_0x2dc;
} Vehicle;

/* Task state of a CPU vehicle. */
typedef struct {
    Vehicle base;
    Sint32 variantIndex_0x2e0;
    Sint32 isParked_0x2e4;
    float spawnProgress_0x2e8;
    float originJitterX_0x2ec;
    float originJitterZ_0x2f0;
    Sint32 spawnPresetId_0x2f4;
    Uint16 *scriptBase_0x2f8;
    Uint16 *scriptCursor_0x2fc;
    Sint32 blockIndex_0x300;
    PathRecord *pathBlocks_0x304[64]; /* ended by -1 */
    AttrQueryResult junction_0x404;
    Uint32 signalId_0x410;
    float cruiseSpeed_0x414;
    /* Speed of the vehicle ahead less a margin; 9999.0f = no cap. */
    float followSpeedCap_0x418;
    float lookaheadMargin_0x41c;
    float laneChangeStep_0x420; /* written, never read */
    Uint32 obstacleLimitActive_0x424;
    Uint32 stopLimitActive_0x428;
    Uint32 turnState_0x42c;
    Sint32 turnDir_0x430; /* picks the turn-signal bit */
    Uint32 turnStartSignalId_0x434;
    Uint32 turnEndSignalId_0x438;
    Uint8 padding_0x43c[0xc];
    Uint32 signalWaitState_0x448;
    Uint32 field_0x44c;
    Uint32 signalWaitId_0x450;
    Uint32 signalWaitArmedBlock_0x454;
    Uint32 crossingWaitState_0x458;
    Uint32 crossingId_0x45c;
    Uint32 crossingExitSignalId_0x460;
    Uint32 crossingArmedBlock_0x464;
    Uint32 mergeWaitState_0x468;
    Uint32 mergeWaitSignalId_0x46c;
    Uint32 mergeWaitArmedBlock_0x470;
    Uint32 laneChangeState_0x474;
    Uint32 laneChangeSignalId_0x478;
    Sint32 laneChangeDir_0x47c;
    Uint32 laneChangeArmedBlock_0x480;
    PathRecord *laneChangePath_0x484;
    Sint32 laneChangeTimer_0x488;
    Sint32 animKind_0x48c;
    float busDistance_0x490;
    Uint32 groundAligned_0x494;
    Uint32 heldCrossingId_0x498;
    /* Upcoming path points (x, z) 5 units apart, ended by x == 9999.0. */
    float lookaheadPoints_0x49c[10][2];
    float lookaheadCacheLen_0x4ec;
    Uint32 field_0x4f0;
    PathRecord *lookaheadCursor_0x4f4;
    Uint32 lookaheadCursorBlock_0x4f8;
    float lookaheadCursorDist_0x4fc;
    AttrQueryResult junction2_0x500;
    Uint32 atGroundJunction_0x50c;
    Uint32 extraLightFlags_0x510;
} TrafficEntry;

extern int var_activeTrafficPreset_8c227e14;

void TrafficResolvePathBlocks_8c026710(TrafficEntry *entry, Uint16 *script);
void TrafficUpdateHeading_8c026bc4(Vehicle *vehicle);
Sint32 TrafficAdvanceOnPath_8c026ca2(Vehicle *vehicle);
void TrafficRelocatePlacementTable_8c026da4(void *handle);
void TrafficMarkSignalIdsInUse_8c026dcc(int maxId);
float TrafficComputeBlockedSpeed_8c026eaa(Vehicle *vehicle, TrafficEntry *other);
void TrafficBlinkTurnSignal_8c026f7e(Vehicle *vehicle);
float TrafficRemainingPathDistance_8c026fb0(Vehicle *vehicle);
void TrafficSeekPathRecord_8c026fcc(Vehicle *vehicle, PathRecord *seg);
Sint32 TrafficRunEntryScript_8c027012(TrafficEntry *entry);
void TrafficInit_8c02769e(void);

#endif // _026710_TRAFFIC_H
