/* @unit BusInit */
#include <shinobi.h>
#include "includes.h" /* TWO_PI, STATIC */
#include "serial_debug.h"

#include "024b4c_bus_camera.h"
#include "014a9c_tasks.h"
#include "015034_text.h"
#include "1ba1c8_globals.h"
#include "01e27c_practice_menu.h" /* var_practiceRules_8c226410 */
#include "013ae8_route.h" /* CourseSceneParams, CourseSegment */
#include "02c884_stop.h"   /* StopGetArea_8c02cd7a */
#include "020914_ground_query.h"
#include "020b6c_ground_probe.h"
#include "023938_bus_drive.h"
#include "023310_bus_init.h"
#include "024280_bus_input.h"
#include "02786c_bus_draw.h" /* BusDrawBindVehicleParts_8c02786c */
#include "02e51c_attr_query.h"               /* AttrQueryFindConvexPolygon_8c02e51c, AttrQueryFindConvexPolygonAtHeight_8c02eab4, AttrQueryFindPolygon_8c02e69c, AttrQueryFindPolygonAtHeight_8c02ec50 */
#include "020594_vehicle_model.h" /* VehicleModelPlace_8c020594 */
#include "022bdc_bus.h"               /* BusTask_8c022bdc */
#include "01fa78_hud.h" /* var_hudState_8c22643c */

/* ====================
 * Non-initialized Globals
 * ====================
 */

LineBusSegment *var_lineSegments_8c227d84;
LineBusNode *var_lineNodes_8c227d88;

/* =====================
 * Functions
 * =====================
 */

STATIC void placeBus_8c023310(void)
{
    PathRecord *stopArea;
    GroundQueryResult groundResult;
    int ang;
    int i;

#if NAOMI_CHANGE_RELINE_BUS
    if (var_relineMode_8c1d8d1c == 0) {
        stopArea = StopGetArea_8c02cd7a(var_currentSegment_8c228708);
    } else {
        stopArea = StopGetRelineArea_8c0446de(var_hudState_8c22643c.relinePoint_0x3c);
    }
#else
    stopArea = StopGetArea_8c02cd7a(var_currentSegment_8c228708);
#endif

    var_busState_8c1bb9d0.base.field_0x064 = 0;
    var_busState_8c1bb9d0.base.field_0x068 = 0;
    var_busState_8c1bb9d0.base.field_0x06c = 0;
    var_busState_8c1bb9d0.base.distanceTraveled_0x070 = 0;
    var_busState_8c1bb9d0.base.steerAngle_0x074 = 0;
    var_busState_8c1bb9d0.base.pitchAngle_0x078 = 0;
    var_busState_8c1bb9d0.base.rollAngle_0x07c = 0;
    var_busState_8c1bb9d0.base.blinker_0x080 = 0;

    var_busState_8c1bb9d0.base.simpleLightIntensity_0x0c4[0] = var_sceneParams_8c18ad24->rec0_0x0c[0][0];
    var_busState_8c1bb9d0.base.simpleLightIntensity_0x0c4[1] = var_sceneParams_8c18ad24->rec0_0x0c[0][1];
    var_busState_8c1bb9d0.base.simpleLightColor_0x0cc[0] = var_sceneParams_8c18ad24->rec0_0x0c[0][2];
    var_busState_8c1bb9d0.base.simpleLightColor_0x0cc[1] = var_sceneParams_8c18ad24->rec0_0x0c[0][3];
    var_busState_8c1bb9d0.base.simpleLightColor_0x0cc[2] = var_sceneParams_8c18ad24->rec0_0x0c[0][4];

    var_busState_8c1bb9d0.base.posX_0x0f4 = stopArea->x_0x04;
    var_busState_8c1bb9d0.base.posZ_0x0fc = stopArea->z_0x08;

    GroundQueryFindPolygon_8c020914(&groundResult, var_busState_8c1bb9d0.base.posX_0x0f4, 0.0f,
                                    var_busState_8c1bb9d0.base.posZ_0x0fc);
    GroundProbeInterpolateHeight_8c020f7e(&groundResult, (NJS_POINT3 *)&var_busState_8c1bb9d0.base.posX_0x0f4);

    /* BusDriveSampleGround_8c023938 hardcodes these rather than reading them
     * back. */
    var_busState_8c1bb9d0.base.width_0x23c = 4.9f;
    var_busState_8c1bb9d0.base.height_0x244 = 2.5f;
    var_busState_8c1bb9d0.base.halfHeight_0x248 = 1.25f;
    var_busState_8c1bb9d0.base.groundOffset_0x24c = 2.6f;
    var_busState_8c1bb9d0.base.steering_0x258 = 0;

    if (var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE || (var_practiceRules_8c226410 & 8) == 8) {
        var_busState_8c1bb9d0.base.signalSide_0x25c = 0;
        var_busState_8c1bb9d0.base.mirror_0x268 = 3;
    } else {
        var_busState_8c1bb9d0.base.signalSide_0x25c = 2;
        var_busState_8c1bb9d0.base.mirror_0x268 = 2;
    }

    var_busState_8c1bb9d0.base.pitchCos_0x270 = 1.0f;
    var_busState_8c1bb9d0.base.pitchSin_0x26c = 0;

    var_busState_8c1bb9d0.base.headingDirZ_0x278 = stopArea->dirZ_0x10;
    var_busState_8c1bb9d0.base.headingDirX_0x274 = stopArea->dirX_0x0c;

    var_busState_8c1bb9d0.base.probe0_0x100.x =
        var_busState_8c1bb9d0.base.posX_0x0f4 - var_busState_8c1bb9d0.base.headingDirX_0x274 * 4.9f;
    var_busState_8c1bb9d0.base.probe0_0x100.z =
        var_busState_8c1bb9d0.base.posZ_0x0fc - var_busState_8c1bb9d0.base.headingDirZ_0x278 * 4.9f;
    var_busState_8c1bb9d0.base.probe0_0x100.y = var_busState_8c1bb9d0.base.posY_0x0f8;

    var_busState_8c1bb9d0.base.probe1_0x10c.x =
        var_busState_8c1bb9d0.base.posX_0x0f4 - var_busState_8c1bb9d0.base.headingDirX_0x274 * 8.0f;
    var_busState_8c1bb9d0.base.probe1_0x10c.z =
        var_busState_8c1bb9d0.base.posZ_0x0fc - var_busState_8c1bb9d0.base.headingDirZ_0x278 * 8.0f;
    var_busState_8c1bb9d0.base.probe1_0x10c.y = var_busState_8c1bb9d0.base.posY_0x0f8;

    var_busState_8c1bb9d0.base.probe2_0x118.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe3_0x124.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe4_0x130.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe5_0x13c.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe6_0x148.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe7_0x154.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe8_0x160.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe9_0x16c.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe10_0x178.y = var_busState_8c1bb9d0.base.posY_0x0f8;
    var_busState_8c1bb9d0.base.probe11_0x184.y = var_busState_8c1bb9d0.base.posY_0x0f8;

    /* Seeded as misses; attr_0x00/polyIdSlot_0x04 are left stale. */
    var_busState_8c1bb9d0.base.ground0_0x190.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground0_0x190.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground1_0x1a0.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground1_0x1a0.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground2_0x1b0.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground2_0x1b0.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground3_0x1c0.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground3_0x1c0.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground4_0x1d0.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground4_0x1d0.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground5_0x1e0.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground5_0x1e0.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground6_0x1f0.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground6_0x1f0.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground7_0x200.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground7_0x200.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground8_0x210.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground8_0x210.count_0x0c = 0;
    var_busState_8c1bb9d0.base.ground9_0x220.vertexIds_0x08 = 0;
    var_busState_8c1bb9d0.base.ground9_0x220.count_0x0c = 0;

    var_busState_8c1bb9d0.base.speed_0x27c = 0.0f;
    for (i = 1; i < 4; i++) {
        var_busState_8c1bb9d0.base.accelHistory_0x280[i] = 0.0f;
    }

    var_busState_8c1bb9d0.base.driveState_0x2b4 = 0;
    var_busState_8c1bb9d0.base.pathRecord_0x2b8 = stopArea;
    var_busState_8c1bb9d0.base.blockDistance_0x2c0 = 2.0f;
    var_busState_8c1bb9d0.base.recordDistance_0x2bc = 2.0f;
    var_busState_8c1bb9d0.base.pathOffset_0x2c4 = 2.0f;
    var_busState_8c1bb9d0.base.busAheadFlag_0x2d4 = 1;

    BusDriveSampleGround_8c023938();

    ang = (int)(acosf(var_busState_8c1bb9d0.base.headingDirZ_0x278) * 65536.0f / TWO_PI);
    if (var_busState_8c1bb9d0.base.posX_0x0f4 > var_busState_8c1bb9d0.base.probe0_0x100.x) {
        ang = -ang;
    }
    var_busState_8c1bb9d0.base.heading_0x250 = ang;
    var_busState_8c1bb9d0.base.targetHeading_0x254 = ang;

    if (var_playMode_8c1bb8d0 != PLAY_MODE_DEMO) {
        var_cameraMode_8c227d9c = 0;
        var_cameraCueBusy_8c227dac = 0;
    } else {
        var_cameraMode_8c227d9c = 5;
    }
}

void BusInitStart_8c023610(void)
{
    Task *installed_task;
    void *installed_state;
    NJS_OBJECT **body;
    NJS_OBJECT **last;
    CourseSegment *segment;
    int *result;

    var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariBus_0x04;
    var_activeAttrGrid_8c228b3c = var_currentCourse_8c1bb868.attrBus_0x10;
    var_lineSegments_8c227d84 = var_currentCourse_8c1bb868.lineBus_0x08;
    var_lineNodes_8c227d88 = var_currentCourse_8c1bb868.lineNodes_0x0c;

    var_busDoorLastFrame_8c227db4 = (float)var_busDoorMotion_8c1bc410->nbFrame - 1.0f;

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &BusTask_8c022bdc, &installed_task, &installed_state, 0);

    var_playerBus_8c1bbd9c = (Vehicle *)&var_busState_8c1bb9d0;
    var_busState_8c1bb9d0.base.parts.texlistLarge_0x004 = var_routeModelSlots_8c1bbddc[26].texlist_0x08;
    var_busState_8c1bb9d0.base.parts.modelLarge_0x00c = var_routeModelSlots_8c1bbddc[26].nj_0x0c;
    var_busState_8c1bb9d0.base.parts.shadowModel_0x014 = var_trafficModels_8c1bc3f4[8].njDest;
    BusDrawBindVehicleParts_8c02786c(&var_busState_8c1bb9d0.base.parts, 0x1a);

    /* Hide (NJD_EVAL_HIDE) every body variant but this route and time of
     * day's. */
    last = &var_busState_8c1bb9d0.base.parts.bodyNight2_0x060;
    for (body = &var_busState_8c1bb9d0.base.parts.bodyDay0_0x04c; body <= last; body++) {
        (*body)->evalflags = 0x3f;
    }

    /* Any other time of day leaves body one past the last variant, as in
     * the original. */
    switch (var_timeOfDay_8c18ad20) {
    case TIME_OF_DAY_DAY:
    case TIME_OF_DAY_EVENING:
        body = &var_busState_8c1bb9d0.base.parts.bodyDay0_0x04c;
        break;
    case TIME_OF_DAY_NIGHT:
        body = &var_busState_8c1bb9d0.base.parts.bodyNight0_0x058;
        break;
    }
    body += var_route_8c18ad1c;
    (*body)->evalflags = 0x37;

    /* Wangan segment 10 overlaps an elevated road. */
    if (var_route_8c18ad1c == ROUTE_WANGAN && var_currentSegment_8c228708 == 10) {
        var_busState_8c1bb9d0.base.groundProbeFn_0x2c8 = GroundProbeFindPolygonAtHeight_8c020fe4;
        var_busState_8c1bb9d0.base.convexQueryFn_0x2cc = AttrQueryFindConvexPolygonAtHeight_8c02eab4;
        var_busState_8c1bb9d0.base.polygonQueryFn_0x2d0 = AttrQueryFindPolygonAtHeight_8c02ec50;
    } else {
        var_busState_8c1bb9d0.base.groundProbeFn_0x2c8 = GroundQueryFindPolygon_8c020914;
        var_busState_8c1bb9d0.base.convexQueryFn_0x2cc = AttrQueryFindConvexPolygon_8c02e51c;
        var_busState_8c1bb9d0.base.polygonQueryFn_0x2d0 = AttrQueryFindPolygon_8c02e69c;
    }

    placeBus_8c023310();

    var_busState_8c1bb9d0.engineState_0x2e0 = 0;
    var_busState_8c1bb9d0.idleFrameCounter_0x2ec = 0;
    var_busState_8c1bb9d0.gear_0x2f4 = 0;
    var_busState_8c1bb9d0.laneTargetSearchDone_0x334 = 0;

    segment = StopGetSegment_8c02cd6a(var_currentSegment_8c228708);
    var_busState_8c1bb9d0.currentLineNodeIdx_0x33c = segment->stopAreaId_0x02;

    var_busState_8c1bb9d0.junctionA_0x340.vertexIds = 0;
    var_busState_8c1bb9d0.junctionA_0x340.count = 0;
    var_busState_8c1bb9d0.junctionB_0x35c.vertexIds = 0;
    var_busState_8c1bb9d0.junctionB_0x35c.count = 0;
    var_busState_8c1bb9d0.junctionC_0x378.vertexIds = 0;
    var_busState_8c1bb9d0.junctionC_0x378.count = 0;
    var_busState_8c1bb9d0.cpuAttr_0x394.vertexIds = 0;
    var_busState_8c1bb9d0.cpuAttr_0x394.count = 0;
    var_busState_8c1bb9d0.markAttr_0x3a4.vertexIds = 0;
    var_busState_8c1bb9d0.markAttr_0x3a4.count = 0;

    BusDriveSampleGround_8c023938();
    BusDriveApplyGround_8c023cba();

    VehicleModelPlace_8c020594(var_busState_8c1bb9d0.base.worldMatrix_0x084, var_playerBus_8c1bbd9c);

    result = AttrQueryFindPolygon_8c02e69c(&var_busState_8c1bb9d0.junctionA_0x340,
                           var_busState_8c1bb9d0.base.probe2_0x118.x,
                           var_busState_8c1bb9d0.base.probe2_0x118.y,
                           var_busState_8c1bb9d0.base.probe2_0x118.z);
    if (result != NULL) {
        var_busState_8c1bb9d0.junctionARoadFlags_0x34c = *result++;
        var_busState_8c1bb9d0.field_0x350 = *result++;
        var_busState_8c1bb9d0.field_0x354 = *result++;
        var_busState_8c1bb9d0.junctionARoadFlags2_0x358 = *result;
    } else {
        var_busState_8c1bb9d0.junctionARoadFlags_0x34c = 0;
        var_busState_8c1bb9d0.field_0x350 = 0;
        var_busState_8c1bb9d0.field_0x354 = 0;
        var_busState_8c1bb9d0.junctionARoadFlags2_0x358 = 0;
    }

    result = AttrQueryFindPolygon_8c02e69c(&var_busState_8c1bb9d0.junctionB_0x35c,
                           var_busState_8c1bb9d0.base.probe3_0x124.x,
                           var_busState_8c1bb9d0.base.probe3_0x124.y,
                           var_busState_8c1bb9d0.base.probe3_0x124.z);
    if (result != NULL) {
        var_busState_8c1bb9d0.junctionBRoadFlags_0x368 = *result++;
        var_busState_8c1bb9d0.junctionBAttr1_0x36c = *result++;
        var_busState_8c1bb9d0.field_0x370 = *result++;
        var_busState_8c1bb9d0.junctionBRoadFlags2_0x374 = *result;
    } else {
        var_busState_8c1bb9d0.junctionBRoadFlags_0x368 = 0;
        var_busState_8c1bb9d0.junctionBAttr1_0x36c = 0;
        var_busState_8c1bb9d0.field_0x370 = 0;
        var_busState_8c1bb9d0.junctionBRoadFlags2_0x374 = 0;
    }

    /* probe3_0x124 again, where BusTask_8c022bdc queries probe0_0x100. */
    result = AttrQueryFindPolygon_8c02e69c(&var_busState_8c1bb9d0.junctionC_0x378,
                           var_busState_8c1bb9d0.base.probe3_0x124.x,
                           var_busState_8c1bb9d0.base.probe3_0x124.y,
                           var_busState_8c1bb9d0.base.probe3_0x124.z);
    if (result != NULL) {
        var_busState_8c1bb9d0.junctionCRoadFlags_0x384 = *result++;
        var_busState_8c1bb9d0.field_0x388 = *result++;
        var_busState_8c1bb9d0.field_0x38c = *result++;
        var_busState_8c1bb9d0.junctionCRoadFlags2_0x390 = *result;
    } else {
        var_busState_8c1bb9d0.junctionCRoadFlags_0x384 = 0;
        var_busState_8c1bb9d0.field_0x388 = 0;
        var_busState_8c1bb9d0.field_0x38c = 0;
        var_busState_8c1bb9d0.junctionCRoadFlags2_0x390 = 0;
    }

    var_busState_8c1bb9d0.fallbackTaskMatchId_0x3a0 = 0;
    var_busState_8c1bb9d0.markDriveFlags_0x3b0 = 0;
    var_busState_8c1bb9d0.markCueByte_0x3b4 = 0;
    var_busState_8c1bb9d0.markAudioCue_0x3b8 = 0;
    var_busState_8c1bb9d0.scenePresetIds_0x3bc = 0;
    var_busState_8c1bb9d0.doorState_0x3c0 = 0;

    if ((var_playMode_8c1bb8d0 != PLAY_MODE_PRACTICE || (var_practiceRules_8c226410 & 8) == 8)
#if NAOMI_CHANGE_RELINE_BUS
        && var_relineMode_8c1d8d1c != 1
#endif
    ) {
        var_busState_8c1bb9d0.doorRequest_0x3c4 = 1;
    } else {
        var_busState_8c1bb9d0.doorRequest_0x3c4 = 0;
    }

    var_brakePressPeak_8c227d8c = 0;
    var_busState_8c1bb9d0.rpmRampAngle_0x2e4 = 0;
    var_busState_8c1bb9d0.targetRpm_0x2e8 = 0.0f;
    var_busState_8c1bb9d0.cameraYawEase_0x3c8 = 0;

#if NAOMI_CHANGE_RELINE_BUS
    if (var_relineMode_8c1d8d1c != 0) {
        BusCameraRestoreState_8c024b86();
    }
#endif
}
