/* 8c026710 */
#ifndef _026710_TRAFFIC_H
#define _026710_TRAFFIC_H

#include <shinobi.h>

#include "020914_ground_query.h" /* GroundQueryResult */
#include "02e51c_attr_query.h" /* AttrQueryResult */

typedef void *(*AttrQueryFn)(AttrQueryResult *out, float x, float y, float z);

/* One straight piece of a path block; a block is a run of these ended by
 * length == 0. */
typedef struct {
    float length_0x00;
    float x_0x04;
    float z_0x08;
    float dirX_0x0c;
    float dirZ_0x10;
} PathRecord;

/* One CPU-vehicle placement record from the course's *_MAC_CPU1.DAT; a run
 * of these is ended by script == NULL. `script` is stored as an offset from
 * the file base until relocated. */
typedef struct {
    Sint16 typeCode_0x00;
    Uint16 threshold_0x02; /* frames after the previous record */
    Uint16 *script_0x04;
    float progress_0x08; /* start distance along the path */
} TrafficPlacement;

/* State common to every vehicle. BusState (1ba1c8_globals.h) has the same
 * layout up to 0x2e0 and is passed to code that only reads this part. */
typedef struct {
    Uint32 typeCode_0x000;
    NJS_TEXLIST *texlistLarge_0x004;
    NJS_TEXLIST *texlistSmall_0x008;
    NJS_OBJECT *modelLarge_0x00c;
    void *modelSmall_0x010;
    void *shadowModel_0x014;
    NJS_OBJECT *bodyNode_0x018;
    NJS_OBJECT *frontWheelA_0x01c;
    NJS_OBJECT *frontWheelB_0x020;
    NJS_OBJECT *rearWheelA_0x024;
    NJS_OBJECT *rearWheelB_0x028;
    /* Shown from bits 0-4 of blinker_0x080: 0 brake, 1/2 turn signals,
     * 3/4 running lights. */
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
    /* Zeroed, never read. */
    Uint32 field_0x064;
    Uint32 field_0x068;
    Uint32 field_0x06c;
    Sint32 distanceTraveled_0x070;
    Sint32 steerAngle_0x074;
    Sint32 pitchAngle_0x078;
    Sint32 rollAngle_0x07c;
    Uint32 blinker_0x080;
    NJS_MATRIX worldMatrix_0x084;
    float simpleLightIntensity_0x0c4[2];
    float simpleLightColor_0x0cc[3];
    float easyLightIntensity_0x0d8[2];
    float easyLightColor_0x0e0[3];
    float pathPointX_0x0ec;
    float pathPointZ_0x0f0;
    float posX_0x0f4;
    float posY_0x0f8;
    float posZ_0x0fc;
    /* Probe points, from posX_0x0f4 along n, the unit vector towards
     * probe0 (TrafficUpdateHeading_8c026bc4): probe0 = pos + width_0x23c n,
     * probe1 = pos + length_0x240 n, probe2/3 = pos -/+ halfHeight_0x248 to
     * either side. ground0/1 are sampled under probe2/3 and ground2 under
     * probe0 (on the bus: under probe4); ground3 is only cleared. The rest
     * are the bus's (see BusState). Clearing count_0x0c forces a re-probe. */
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
    float headingX_0x230; /* bus only, like the rest up to headingZ_0x238 */
    Sint32 field_0x234;
    float headingZ_0x238;
    float width_0x23c;
    float length_0x240;
    float height_0x244;
    float halfHeight_0x248;
    float groundOffset_0x24c;
    Sint32 heading_0x250;
    Sint32 targetHeading_0x254;
    Sint32 steering_0x258; /* drives steerAngle_0x074 */
    int signalSide_0x25c; /* bus only: 0 = off, 1 = left, 2 = right */
    Uint32 blinkCounter_0x260;
    Uint32 field_0x264;
    /* Bus: a MirrorSelect. Traffic: set while drawn in the mirror view. */
    Sint32 mirror_0x268;
    float pitchSin_0x26c;
    float pitchCos_0x270;
    float headingDirX_0x274;
    float headingDirZ_0x278;
    float speed_0x27c;
    float accelHistory_0x280[4]; /* recent speed deltas, oldest first */
    float accelRate_0x290; /* not used by the bus */
    Sint32 field_0x294;
    Sint32 field_0x298;
    /* Knockback direction. */
    float dirX_0x29c;
    float dirZ_0x2a0;
    Sint32 field_0x2a4;
    Sint32 field_0x2a8;
    float dirX2_0x2ac; /* bus only, a copy of dirX/dirZ */
    float dirZ2_0x2b0;
    /* Traffic: 0 = driving, 1 = knockback, 2 = driving while easing back
     * onto the path after a knockback, 3 = waiting for the spawn box to
     * clear after a script reload. Bus: see BusState. */
    Sint32 driveState_0x2b4;
    /* The bus walks LinePoints here, same layout. */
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
    Uint32 field_0x420;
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
    Uint32 laneChangeTimer_0x488;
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
void TrafficUpdateHeading_8c026bc4(TrafficEntry *entry);
Sint32 TrafficAdvanceOnPath_8c026ca2(TrafficEntry *entry);
void TrafficRelocatePlacementTable_8c026da4(void *handle);
void TrafficMarkSignalIdsInUse_8c026dcc(int maxId);
float TrafficComputeBlockedSpeed_8c026eaa(TrafficEntry *entry, TrafficEntry *other);
void TrafficBlinkTurnSignal_8c026f7e(TrafficEntry *entry);
float TrafficRemainingPathDistance_8c026fb0(TrafficEntry *entry);
void TrafficSeekPathRecord_8c026fcc(TrafficEntry *entry, PathRecord *seg);
Sint32 TrafficRunEntryScript_8c027012(TrafficEntry *entry);
void TrafficInit_8c02769e(void);

#endif // _026710_TRAFFIC_H
