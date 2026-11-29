/* @unit Stop */

#include <shinobi.h>
#include <stdlib.h> /* rand */
#include "includes.h" /* STATIC */

#include "026710_traffic.h"
#include "015034_text.h"
#include "1ba1c8_globals.h"
#include "01fa78_hud.h" /* var_hudState_8c22643c */
#include "020214_drive_cue.h" /* var_driveCueState_8c2264b8 */
#include "01e27c_practice_menu.h" /* var_practiceRules_8c226410 */
#include "0289ac_pedestrians.h"
#include "013ae8_route.h" /* enum ROUTE */
#include "011120_asset_queues.h" /* AsqGetRandomInRangeA_8c012178 */
#include "014a9c_tasks.h" /* TaskUninstallGroup_8c014ab4 */
#include "020914_ground_query.h" /* GroundQueryFindPolygon_8c020914, GroundQueryResult */
#include "020b6c_ground_probe.h"
#include "02af78_event.h" /* EventScanCandidates_8c02b03c */
#include "01614c_replay_menu.h" /* ReplayMenuResetDemoCursor_8c016770 */
#include "02c884_stop.h" /* StopGetSegment_8c02cd6a */
#include "02239c_render_queue.h"
#include "022464_render.h" /* RenderQueueDraw_8c0223ea */
#include "0100bc_sound.h" /* SND_FADE_OUT_ADX */
#include "02b2f0_grading.h" /* GradeRunComplete_8c02c586, GradeOnFadePracticeEnd_8c02c784 */

/* ====================
 * Compiler Definitions
 * ====================
 */

#define MAX_WAITING ((int)(sizeof(var_waitingPassengers_8c228798) / \
                           sizeof(var_waitingPassengers_8c228798[0])))

/* ====================
 * Non-initialized Globals
 * ====================
 */

int var_segmentHasStop_8c2286a4[24];

int var_startStopIndex_8c228704;

int var_currentSegment_8c228708;

int var_prevStopSegment_8c22870c;
int var_nextStopSegment_8c228710;

int var_nextStopHeading_8c228714;

int var_seats_8c228718[31];

int var_waitingPassengerCount_8c228794;

WaitingPassengerSlot var_waitingPassengers_8c228798[16];

NJS_SPRITE var_passengerSprite_8c2288d8;

void* var_stopTaskGroup_8c2288f8;

/* Masked to 16 bits, not sign-extended. Never read. */
STATIC int var_currentStopHeading_8c2288fc;

STATIC NJS_POINT3 var_nextStopPoint_8c228900;

/* First node of the pedestrian path waiting passengers line up along. */
STATIC PedPathNode *var_nextStopArea_8c22890c;

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void advanceStopSegment_8c02ccae(void);

/* ====================
 * Functions
 * ====================
 */

STATIC void resetStopState_8c02c884(void)
{
    int i;

    for (i = 0; i < (int)(sizeof(var_seats_8c228718) /
                          sizeof(var_seats_8c228718[0])); i++) {
        var_seats_8c228718[i] = -1;
    }

    var_passengerSprite_8c2288d8.sx = 0.014f;
    var_passengerSprite_8c2288d8.sy = 0.014f;
    var_passengerSprite_8c2288d8.ang = 0;
    var_passengerSprite_8c2288d8.tanim = init_pedestrianTexAnims_8c04623c;
}

/* A candidate is only offered if its destination segment has a stop. Ome
 * lines them up without jitter. */
STATIC void pickWaitingPassengers_8c02c8ae(void)
{
    GroundQueryResult ground;
    void **candidates;
    CourseSegment *seg;
    char *list;
    void **slot;
    int candidateCount;
    int pick;
    int i;
    float counter;

    var_waitingPassengerCount_8c228794 = 0;
    var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariBus_0x04;

    ground.count_0x0c = 0;
    ground.vertexIds_0x08 = 0;
    GroundQueryFindPolygon_8c020914(&ground, var_nextStopPoint_8c228900.x, var_nextStopPoint_8c228900.y, var_nextStopPoint_8c228900.z);
    GroundProbeInterpolateHeight_8c020f7e(&ground, &var_nextStopPoint_8c228900);

    seg = StopGetSegment_8c02cd6a(var_nextStopSegment_8c228710);
    /* Original bug: the scan below isn't bounded by these 16 slots. */
    candidates = (void **)syMalloc(16 * sizeof(void *));

    list = (char *)seg->stopCandidates_0x08;
    candidateCount = 0;
    if (list != 0) {
        for (; list[1]; list += 2) {
            if (var_segmentHasStop_8c2286a4[list[1]]) {
                candidates[candidateCount] = list;
                candidateCount++;
            }
        }

        if (candidateCount != 0) {
            var_nextStopArea_8c22890c = ((PedPathInfo *)var_currentCourse_8c1bb868.lineHum_0x2c)[seg->ukn_0x06].pFirst_0x00;

#if NAOMI_CHANGE_ALL_STOP_CANDIDATES_WAIT
            var_waitingPassengerCount_8c228794 = candidateCount;
#else
            var_waitingPassengerCount_8c228794 = AsqGetRandomInRangeA_8c012178(candidateCount) + 1;
#endif
            if (var_waitingPassengerCount_8c228794 > MAX_WAITING) {
                var_waitingPassengerCount_8c228794 = MAX_WAITING;
            }

            i = 0, counter = 0.0f;
            for (; i < var_waitingPassengerCount_8c228794; i++, counter += 1.0f) {
                do {
                    pick = AsqGetRandomInRangeA_8c012178(candidateCount);
                    slot = &candidates[pick];
                } while (*slot == (void *)-1);

                var_waitingPassengers_8c228798[i].spot_0x00 = *slot;

                if (var_route_8c18ad1c != ROUTE_OME) {
                    var_waitingPassengers_8c228798[i].pos_0x04.x =
                        counter * var_nextStopArea_8c22890c->flStepX_0x0c + var_nextStopArea_8c22890c->flBaseX_0x04 + (float)rand() / 32768.0f - 0.5f;
                    var_waitingPassengers_8c228798[i].pos_0x04.z =
                        counter * var_nextStopArea_8c22890c->flStepZ_0x10 + var_nextStopArea_8c22890c->flBaseZ_0x08 + (float)rand() / 32768.0f - 0.5f;
                } else {
                    var_waitingPassengers_8c228798[i].pos_0x04.x = counter * var_nextStopArea_8c22890c->flStepX_0x0c + var_nextStopArea_8c22890c->flBaseX_0x04;
                    var_waitingPassengers_8c228798[i].pos_0x04.z = counter * var_nextStopArea_8c22890c->flStepZ_0x10 + var_nextStopArea_8c22890c->flBaseZ_0x08;
                }

                ground.count_0x0c = 0;
                ground.vertexIds_0x08 = 0;
                GroundQueryFindPolygon_8c020914(&ground, var_waitingPassengers_8c228798[i].pos_0x04.x, 0.0f,
                                                var_waitingPassengers_8c228798[i].pos_0x04.z);
                GroundProbeInterpolateHeight_8c020f7e(
                    &ground, &var_waitingPassengers_8c228798[i].pos_0x04);

                var_waitingPassengers_8c228798[i].index_0x10 = counter;

                *slot = (void *)-1;
            }
        }
    }

    syFree(candidates);
}

void StopUninstallGroup_8c02ca96(void)
{
    if (var_stopTaskGroup_8c2288f8 != (void *)-1) {
        TaskUninstallGroup_8c014ab4((Task *)var_stopTaskGroup_8c2288f8);
        syFree(var_stopTaskGroup_8c2288f8);
        var_stopTaskGroup_8c2288f8 = (void *)-1;
    }
}

/* Story-event segments and type-2 segments always get a stop; random
 * non-type-3 segments are added up to the course's stop count. */
void StopSetup_8c02caba(void)
{
    int i;
    int *candidate;
    int activeStopCount;
    int extraStopCount;
    int totalSegments;
    int pick;
    CourseSegment *segments;

    for (i = 0; i < (int)(sizeof(var_segmentHasStop_8c2286a4) / sizeof(var_segmentHasStop_8c2286a4[0])); i++) {
        var_segmentHasStop_8c2286a4[i] = 0;
    }

#if !NAOMI_CHANGE_NO_EVENT_STOPS
    EventScanCandidates_8c02b03c();
    candidate = var_eventCandidates_8c228520;
    for (i = 0; i < var_eventCandidateCount_8c228560; i++, candidate++) {
        var_segmentHasStop_8c2286a4[var_routeEvents_8c22851c[*candidate].segmentId_0x02] = 1;
    }
#endif

    segments = var_currentCourseConfig_8c18ad18->segments_0x08;
    activeStopCount = 0;
    totalSegments = 0;
    while (segments->type_0x00 != 0) {
        if (var_segmentHasStop_8c2286a4[totalSegments] != 0) {
            activeStopCount++;
        } else if (segments->type_0x00 == 2) {
            var_segmentHasStop_8c2286a4[totalSegments] = 1;
            activeStopCount++;
        }
        segments++;
        totalSegments++;
    }

    extraStopCount = AsqGetRandomInRangeA_8c012178(
                         var_currentCourseConfig_8c18ad18->randomStopCountMax_0x18 -
                         var_currentCourseConfig_8c18ad18->randomStopCountMin_0x14) +
                     var_currentCourseConfig_8c18ad18->randomStopCountMin_0x14 -
                     activeStopCount;

#if NAOMI_CHANGE_NO_EVENT_STOPS
    /* Shim: a placeholder for an unknown NAOMI edit (docs/naomi_decisions.md). */
    if (0) {
        totalSegments = 1;
    }
#endif

    /* Original bug: segments is left at the terminator, so the type-3 check
     * below reads past the end of the table. Fixed in Rev A. */
#if REV_A_FIX_STOP_SETUP_SEGMENT_REREAD
    segments = var_currentCourseConfig_8c18ad18->segments_0x08;
#endif
    if (extraStopCount > 0) {
        while (extraStopCount != 0) {
            pick = AsqGetRandomInRangeA_8c012178(totalSegments);
            if (segments[pick].type_0x00 != 3) {
                if (var_segmentHasStop_8c2286a4[pick] == 0) {
                    var_segmentHasStop_8c2286a4[pick] = 1;
                    extraStopCount--;
                }
            }
        }
    }

    ReplayMenuResetDemoCursor_8c016770();

    if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
        var_activeTrafficPreset_8c227e14 = 0;
        var_activePedPreset_8c22822c = 0;
    }

    var_nextStopSegment_8c228710 = var_startStopIndex_8c228704;
    var_prevStopSegment_8c22870c = var_startStopIndex_8c228704 - 1;

    resetStopState_8c02c884();
    pickWaitingPassengers_8c02c8ae();
    StopAdvance_8c02ccc6();
    advanceStopSegment_8c02ccae();

    if (var_progress_8c1ba1cc.difficulty_0xc4 < 1 && var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE) {
        var_runState_8c2285c4.driverPointsMax_0x10 = 200;
    } else {
        var_runState_8c2285c4.driverPointsMax_0x10 = 100;
    }
    var_runState_8c2285c4.driverPoints_0x0c = var_runState_8c2285c4.driverPointsMax_0x10;

#if NAOMI_CHANGE_STOP_SETUP_SCHEDULE
    var_runState_8c2285c4.runClock_0x18 = ((int *)var_currentCourseConfig_8c18ad18->ukn_0x0c)[var_prevStopSegment_8c22870c] - 0x1c2;
    var_runState_8c2285c4.scheduleTime_0x14 = ((int *)var_currentCourseConfig_8c18ad18->ukn_0x0c)[1];
#else
    if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE || (var_practiceRules_8c226410 & 2) == 2) {
        var_runState_8c2285c4.runClock_0x18 = var_runState_8c2285c4.scheduleTime_0x14 - 0x1c2;
    } else {
        var_runState_8c2285c4.runClock_0x18 = var_runState_8c2285c4.scheduleTime_0x14;
        var_runState_8c2285c4.scheduleTime_0x14 = 0;
    }
#endif
}

STATIC void advanceStopSegment_8c02ccae(void)
{
    var_runState_8c2285c4.scheduleTime_0x14 = ((int *)var_currentCourseConfig_8c18ad18->ukn_0x0c)[++var_prevStopSegment_8c22870c];
}

void StopAdvance_8c02ccc6(void)
{
    PathRecord *rec;
    int angle;

    var_currentSegment_8c228708 = var_nextStopSegment_8c228710;
    rec = StopGetArea_8c02cd7a(var_currentSegment_8c228708);
    angle = njArcTan2(rec->dirX_0x0c, rec->dirZ_0x10);
    var_currentStopHeading_8c2288fc = (Uint16)(angle + 0x8000);

    for (var_nextStopSegment_8c228710 = var_currentSegment_8c228708 + 1;
         var_segmentHasStop_8c2286a4[var_nextStopSegment_8c228710] == 0;
         var_nextStopSegment_8c228710++) {
    }

    rec = StopGetArea_8c02cd7a(var_nextStopSegment_8c228710);
    var_nextStopPoint_8c228900.x = rec->x_0x04;
    var_nextStopPoint_8c228900.z = rec->z_0x08;
    angle = njArcTan2(rec->dirX_0x0c, rec->dirZ_0x10);
    var_nextStopHeading_8c228714 = angle + 0x8000;
    if (var_nextStopHeading_8c228714 & 0x8000) {
        var_nextStopHeading_8c228714 |= 0xffff0000;
    }
}

#if NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F
void FUN_8c044618(void)
{
    PathRecord *rec;
    int angle;

    rec = StopGetArea_8c02cd7a(var_currentSegment_8c228708);
    angle = (int)(atan2f(rec->dirX_0x0c, rec->dirZ_0x10) * 65536.0f / TWO_PI);
    var_currentStopHeading_8c2288fc = (Uint16)(angle + 0x8000);

    for (var_nextStopSegment_8c228710 = var_currentSegment_8c228708 + 1;
         var_segmentHasStop_8c2286a4[var_nextStopSegment_8c228710] == 0;
         var_nextStopSegment_8c228710++) {
    }

    rec = StopGetArea_8c02cd7a(var_nextStopSegment_8c228710);
    var_nextStopPoint_8c228900.x = rec->x_0x04;
    var_nextStopPoint_8c228900.z = rec->z_0x08;
    angle = (int)(atan2f(rec->dirX_0x0c, rec->dirZ_0x10) * 65536.0f / TWO_PI);
    var_nextStopHeading_8c228714 = angle + 0x8000;
    if (var_nextStopHeading_8c228714 & 0x8000) {
        var_nextStopHeading_8c228714 |= 0xffff0000;
    }
}
#endif

CourseSegment *StopGetSegment_8c02cd6a(int segmentIndex)
{
    return &var_currentCourseConfig_8c18ad18->segments_0x08[segmentIndex];
}

PathRecord *StopGetArea_8c02cd7a(int segmentIndex)
{
    CourseSegment *seg = StopGetSegment_8c02cd6a(segmentIndex);
    return *(PathRecord **)((char *)var_currentCourse_8c1bb868.lineBus_0x08 + seg->stopAreaId_0x02 * 8);
}

#if NAOMI_CHANGE_RELINE_BUS
/* 99 is the course's first stop. */
PathRecord *StopGetRelineArea_8c0446de(int relinePoint)
{
    CourseSegment *seg = StopGetSegment_8c02cd6a(0);

    if (relinePoint == 99) {
        return *(PathRecord **)((char *)var_currentCourse_8c1bb868.lineBus_0x08 + seg->stopAreaId_0x02 * 8);
    }
    return *(PathRecord **)((char *)var_currentCourse_8c1bb868.relineBus_0x50 + relinePoint * 8);
}
#endif

#if NAOMI_CHANGE_ATTRACT_GUIDE
void drawStopMarker_8c02cd92(int arg0)
#else
STATIC void drawStopMarker_8c02cd92(int arg0)
#endif
{
    njUnitMatrix(&var_scratchMatrix_8c1bc46c);
    njTranslate(&var_scratchMatrix_8c1bc46c, var_nextStopPoint_8c228900.x, var_nextStopPoint_8c228900.y, var_nextStopPoint_8c228900.z);
    njRotateY(&var_scratchMatrix_8c1bc46c, var_nextStopHeading_8c228714);
    njMultiMatrix(0, &var_scratchMatrix_8c1bc46c);
    njSetTexture(var_fuuTexlist_8c1bc440);
    njCnkSimpleDrawMotion(var_fuuNj_8c1bc444, var_fuuNjm_8c1bc448, var_fuuFrame_8c1bc44c);
}

/* 0 cruising, 1 just departed, 2 approaching (marker drawn), 3 at the stop
 * (left to 02b464), 4 practice without stops: the run ends on markDriveFlags_0x3b0's top byte. */
void StopUpdateArrival_8c02ce48(void)
{
    int crossedSegment;
    float distance;

    switch (var_runState_8c2285c4.stopPhase_0x20) {
    case 0:
        if ((crossedSegment = var_busState_8c1bb9d0.markCueByte_0x3b4 & 0xff00) != 0) {
            crossedSegment >>= 8;
            if (crossedSegment == var_nextStopSegment_8c228710) {
                var_runState_8c2285c4.stopPhase_0x20 = 2;
                var_runState_8c2285c4.stopMinDistance_0x28 = 9999.0f;
                var_hudState_8c22643c.blinkTimer_0x18 = 0;
                pickWaitingPassengers_8c02c8ae();
                var_fuuFrame_8c1bc44c = 0.0f;
            } else if (crossedSegment == var_prevStopSegment_8c22870c) {
                var_runState_8c2285c4.stopPhase_0x20 = 1;
                var_hudState_8c22643c.blinkTimer_0x18 = 0;
            }
        }
        break;
    case 1:
        if ((var_busState_8c1bb9d0.markCueByte_0x3b4 & 0xff) != 0) {
            var_runState_8c2285c4.stopPhase_0x20 = 0;
            if (var_hudState_8c22643c.driveMarkIcon_0x14 != -1) {
                var_runState_8c2285c4.instructionBonusPending_0x7c = 1;
            }
            var_driveCueState_8c2264b8.announceRequested_0x0c = 0;
            advanceStopSegment_8c02ccae();
        }
        break;
    case 2:
        distance = njSqrt(
            (var_nextStopPoint_8c228900.x - var_busState_8c1bb9d0.base.posX_0x0f4) *
                (var_nextStopPoint_8c228900.x - var_busState_8c1bb9d0.base.posX_0x0f4) +
            (var_nextStopPoint_8c228900.z - var_busState_8c1bb9d0.base.posZ_0x0fc) *
                (var_nextStopPoint_8c228900.z - var_busState_8c1bb9d0.base.posZ_0x0fc));
        var_fuuFrame_8c1bc44c += 1.0f;
        if (var_fuuFrame_8c1bc44c >= var_fuuLastFrame_8c1bc450) {
            var_fuuFrame_8c1bc44c = 0.0f;
        }
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawStopMarker_8c02cd92, 0);
        if (distance < var_runState_8c2285c4.stopMinDistance_0x28) {
            var_runState_8c2285c4.stopMinDistance_0x28 = distance;
        }
#if NAOMI_CHANGE_STOP_ARRIVAL_RADIUS_5
        if (distance < 5.0f && var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
#else
        if (distance < 3.0f && var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
#endif
            var_busState_8c1bb9d0.base.driveState_0x2b4 = 3;
            var_runState_8c2285c4.stopPhase_0x20 = 3;
            var_runState_8c2285c4.runPhase_0x00 = 3;
            var_runState_8c2285c4.stopArrivalGrade_0x24 = 0;
        } else if (var_runState_8c2285c4.stopMinDistance_0x28 < 3.0f && var_busState_8c1bb9d0.base.speed_0x27c == 0.0f) {
            var_busState_8c1bb9d0.base.driveState_0x2b4 = 3;
            var_runState_8c2285c4.stopPhase_0x20 = 3;
            var_runState_8c2285c4.runPhase_0x00 = 3;
            var_runState_8c2285c4.stopArrivalGrade_0x24 = 0;
        } else if ((var_busState_8c1bb9d0.markCueByte_0x3b4 & 0xff) == var_nextStopSegment_8c228710) {
            var_busState_8c1bb9d0.base.driveState_0x2b4 = 4;
            var_runState_8c2285c4.stopPhase_0x20 = 3;
            var_runState_8c2285c4.runPhase_0x00 = 3;
            var_runState_8c2285c4.stopArrivalGrade_0x24 = 2;
        }
        break;
    case 3:
        break;
    case 4:
        if ((var_busState_8c1bb9d0.markDriveFlags_0x3b0 & 0xff000000) != 0) {
            var_busState_8c1bb9d0.base.driveState_0x2b4 = 4;
            var_runState_8c2285c4.stopPhase_0x20 = 3;
            var_runState_8c2285c4.stopArrivalGrade_0x24 = 0;
            var_runState_8c2285c4.runPhase_0x00 = 4;
            var_runState_8c2285c4.driveEndHold_0x08 = 0x1e;
            var_fadeCompleteCallback_8c22656c = GradeOnFadePracticeEnd_8c02c784;
            if (0 < var_runState_8c2285c4.driverPoints_0x0c && GradeRunComplete_8c02c586() != 0) {
                var_runState_8c2285c4.runPassed_0x04 = 1;
            }
            SND_FADE_OUT_ADX();
        }
        break;
    }
}
