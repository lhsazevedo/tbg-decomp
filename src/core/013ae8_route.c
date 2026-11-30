/* @unit Route */
#include <shinobi.h>
#include "011120_asset_queues.h"
#include "012324_input.h"
#include "0129cc_game.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "014f54_sprite.h"
#include "015034_text.h"
#include "02171c_tile_stream.h"
#include "021b9c_tile_draw.h"
#include "026710_traffic.h"
#include "0289ac_pedestrians.h"
#include "029acc_scene_objects.h"
#include "02a9fc_message_box.h"
#include "02af78_event.h"
#include "02c884_stop.h"
#include "02b2f0_grading.h"
#include "04ce10_line_nodes.h"
#include "024b4c_bus_camera.h"
#include "1ba1c8_globals.h"
#include "0100bc_sound.h"
#include "01594c_attract.h"
#include "01614c_replay_menu.h"
#include "016d2c_course_menu.h"
#include "01fa78_hud.h"
#include "02239c_render_queue.h"
#include "023be8_cabinet.h"
#include "028ce4_title.h"
#include "0275ac_quad_sprite.h"
#include "0475c4.h"
#include "includes.h" /* STATIC */
#include "serial_debug.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

#ifdef SERIAL_DEBUG
char *DEBUG_routeLoadStateNames[] = {
    "INIT",
    "POST_LOAD",
    "WAIT",
    "IDLE",
    "DONE",
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    "EXIT",
#endif
};

char *DEBUG_segmentReloadStateNames[] = {
    "POST_LOAD",
    "WAIT",
    "IDLE",
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    "HOLD",
#endif
    "DONE",
};
#endif

/* ====================
 * Type Declarations
 * ====================
 */

typedef enum {
    SEGMENT_RELOAD_STATE_POST_LOAD = 0,
    SEGMENT_RELOAD_STATE_WAIT      = 1,
    SEGMENT_RELOAD_STATE_IDLE      = 2,
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    SEGMENT_RELOAD_STATE_HOLD      = 3,
    SEGMENT_RELOAD_STATE_DONE      = 4,
#else
    SEGMENT_RELOAD_STATE_DONE      = 3,
#endif
} SegmentReloadState;

/* RouteLoadTask with its own state enum. */
typedef struct {
    TaskAction action;
    void *state;
    SegmentReloadState stage_0x08;
    int frame_0x0c;
    int field_0x10;
    int field_0x14;
    void *queuedItem_0x18;
    int field_0x1c;
} SegmentReloadTask;

/* Placeholder types for the nested table/record
   tree hung off the CourseSegment pointer slots. */
typedef struct { int count; void *ptr; } IntPtr;           /* {count, rec*} lists, {-1,NULL}-terminated */
typedef struct { char *a, *b; int n0, n1; } Rec_ssii;
typedef struct { char *a, *b; int n; float f0, f1; } Rec_ssiff;
typedef struct { char *a, *b; int n; char *c; } Rec_ssis;
typedef struct {
    char *a, *b; int n; Uint8 flags[4];
#if NAOMI_CHANGE_SCENE_OBJECT_START_PHASE
    Sint8 startPhase;
#endif
} Rec_ssib; /* scene-object type 2 */
typedef struct {
    char *a, *b; int n; char *c; Uint8 flags[4];
#if NAOMI_CHANGE_SCENE_OBJECT_START_PHASE
    Sint8 startPhase;
#endif
} Rec_ssisb; /* scene-object type 3 */

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
typedef struct {
    void *sheet_0x00; /* load_arcade.bin */
    NJS_TEXLIST *texlist_0x04;
    NJS_TEXNAME *texname_0x08;
    /* frames left before the load may end; counted down on the screen */
    int timer_0x0c;
    int frame_0x10;
    int field_0x14;
} LoadingScreen;

typedef void (*LoadScreenDrawFn)(int arg);

/* globals' var_8c1d8d20, as the attract demo's loading screen reads it. */
typedef struct {
    int field_0x00[3];
    int field_0x0c;
} ArcadeStatus;
#endif

/* ==========================
 * Non-initialized Globals
 * ==========================
 */

char var_commonDir_8c18ad6c[0x20];
char var_pvrDir_8c18ad4c[0x20];
char var_commonDirCopy_8c18ad8c[0x20];

CourseConfig *var_currentCourseConfig_8c18ad18;

enum ROUTE var_route_8c18ad1c;

ViewParams *var_viewParams_8c18ad28;

char var_datDir_8c18ad2c[0x20];

enum TIME_OF_DAY var_timeOfDay_8c18ad20;

CourseSceneParams *var_sceneParams_8c18ad24;

int var_loadLatch_8c18adac;

Sint8 *var_routeModelIndexes_8c18adb0;

void *var_datFiles_8c18adb4[4];

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
STATIC LoadingScreen var_loadingScreen_8c1a7624;
#endif

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
STATIC void drawLoadingDemo_8c026cf8(int arg);
STATIC void drawLoadingRoute_8c026d62(int arg);
#endif

/* ======================
 * Initialized Globals
 * ======================
 */

#include "013ae8_route.data.inc"

/* ======================
 * Forward Declarations
 * ======================
 */

void RouteSetLatch_8c014330(void);
void RouteClearLatch_8c014322(void);
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
STATIC int loadingHoldDone_8c026b98(void);
STATIC void endLoadingScreen_8c026dc0(void);
STATIC void startLoadingScreen_8c026dca(void);
/* No prototype: unusedLoadTask_8c014784 calls it without the argument. */
STATIC void drawLoadingScreen_8c026e2c();
#endif

/* ==========
 * Functions
 * ==========
 */

STATIC void requestVehicleAssets_8c013ae8(void)
{
    LOG_DEBUG(("[ROUTE] requesting vehicle assets\n"))

    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, "front.njd", &var_frontNj_8c1bc434, 0);
    AsqRequestPvm_8c011ac0(var_commonDir_8c18ad6c, "front.pvm", &var_frontTexlist_8c1bc430, 0xf, 0);

    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, "syanai.njd", &var_interiorNj_8c1bc43c, 0);
    AsqRequestPvm_8c011ac0(var_commonDir_8c18ad6c, "syanai.pvm", &var_interiorTexlist_8c1bc438, 0x40, 0x80000000);

    AsqRequestPvm_8c011ac0(var_commonDir_8c18ad6c, "mark.pvm", &var_markTexlist_8c1bc418, 3, 0);
    AsqRequestPvm_8c011ac0(var_commonDir_8c18ad6c, "busstop.pvm", &var_busStopTexlist_8c1bc424, 1, 0);

#if NAOMI_CHANGE_ATTRACT_GUIDE
    if (var_isAttractDemo_8c1bb8d4 != 0) {
        AttractRequestAssets_8c02817c();
    }
#endif

    var_trafficModels_8c1bc3f4 = AsqRequestModels_8c012030(var_commonDir_8c18ad6c, init_trafficModelFiles_8c043d64, 0);
}

void RouteFreeVehicleAssets_8c013b5a(void)
{
    Uint32 i;

    if (var_interiorTexlist_8c1bc438 != (NJS_TEXLIST *) -1) {
        LOG_DEBUG(("[ROUTE] freeing vehicle assets\n"))

#if !NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE
        njSetTexture(var_interiorTexlist_8c1bc438);
        for (i = 0; i < var_interiorTexlist_8c1bc438->nbTexture; i++) {
            njReleaseCacheTextureNum(i);
        }
#endif
        AsqReleaseAndFreeTexlist_8c011e3c(var_interiorTexlist_8c1bc438);
        syFree(var_interiorNj_8c1bc43c);

        AsqReleaseAndFreeTexlist_8c011e3c(var_frontTexlist_8c1bc430);
        syFree(var_frontNj_8c1bc434);

        AsqReleaseAndFreeTexlist_8c011e3c(var_markTexlist_8c1bc418);
        AsqReleaseAndFreeTexlist_8c011e3c(var_busStopTexlist_8c1bc424);

        var_interiorTexlist_8c1bc438 = (NJS_TEXLIST *) -1;
    }
}

void RouteClearModelSlots_8c013bbc(ModelSlot *slots, int count)
{
    ModelSlot *slot;

    for (slot = &slots[count - 1]; slot >= slots; slot--) {
        slot->texlist_0x08 = (NJS_TEXLIST *) -1;
    }
}

/* models: -1-terminated slot indices. */
STATIC void syncRouteModelAssets_8c013c34(Sint8 *models)
{
    Sint32 i;

    LOG_DEBUG(("[ROUTE] reconciling route-model assets (models=%p)\n", models))

    for (i = 0; i < 0x20; i++) {
        var_routeModelSlots_8c1bbddc[i].requested_0x00 = 0;
        var_routeModelSlots_8c1bbddc[i].needsLoad_0x04 = 0;
    }

    while ((i = *models) != -1) {
        var_routeModelSlots_8c1bbddc[i].requested_0x00 = 1;
        models++;
        if (var_routeModelSlots_8c1bbddc[i].texlist_0x08 == (NJS_TEXLIST *) -1) {
            var_routeModelSlots_8c1bbddc[i].needsLoad_0x04 = 1;
        }
    }

    for (i = 0; i < 0x20; i++) {
        if (var_routeModelSlots_8c1bbddc[i].needsLoad_0x04 != 0) {
            if (var_timeOfDay_8c18ad20 != TIME_OF_DAY_NIGHT) {
                AsqRequestNj_8c011492(var_commonDir_8c18ad6c, init_routeModelFilesDay_8c043dc4[i * 2], 0, &var_routeModelSlots_8c1bbddc[i].nj_0x0c);
                AsqRequestPvm_8c011ac0(var_commonDir_8c18ad6c, init_routeModelFilesDay_8c043dc4[i * 2 + 1], &var_routeModelSlots_8c1bbddc[i].texlist_0x08, 0x60, 0);
            } else {
                AsqRequestNj_8c011492(var_commonDir_8c18ad6c, init_routeModelFilesNight_8c043ecc[i * 2], 0, &var_routeModelSlots_8c1bbddc[i].nj_0x0c);
                AsqRequestPvm_8c011ac0(var_commonDir_8c18ad6c, init_routeModelFilesNight_8c043ecc[i * 2 + 1], &var_routeModelSlots_8c1bbddc[i].texlist_0x08, 0x60, 0);
            }
        } else if (var_routeModelSlots_8c1bbddc[i].requested_0x00 == 0) {
            if (var_routeModelSlots_8c1bbddc[i].texlist_0x08 != (NJS_TEXLIST *) -1) {
                AsqReleaseAndFreeTexlist_8c011e3c(var_routeModelSlots_8c1bbddc[i].texlist_0x08);
                syFree(var_routeModelSlots_8c1bbddc[i].nj_0x0c);
                var_routeModelSlots_8c1bbddc[i].texlist_0x08 = (NJS_TEXLIST *) -1;
            }
        }
    }
}

STATIC void finishAssetLoad_8c013d42(void)
{
    LOG_DEBUG(("[ROUTE] asset load finished\n"))

    RouteSetLatch_8c014330();
    AsqFreeQueues_8c011f7e();
}

void RouteStartModelLoadPass_8c013d78(void)
{
    LOG_DEBUG(("[ROUTE] starting route-model load pass\n"))

    AsqInitQueues_8c011f36(0, 0x40, 0, 0x40);
    AsqResetQueues_8c011f6c();
    RouteClearLatch_8c014322();
    syncRouteModelAssets_8c013c34(var_routeModelIndexes_8c18adb0);
    AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, finishAssetLoad_8c013d42);
}

void RouteFreeAllModels_8c013dae(void)
{
    int i;

    LOG_DEBUG(("[ROUTE] releasing all route-model assets\n"))

    for (i = 0; i < 0x20; i++) {
        if (var_routeModelSlots_8c1bbddc[i].texlist_0x08 != (NJS_TEXLIST *) -1) {
            AsqReleaseAndFreeTexlist_8c011e3c(var_routeModelSlots_8c1bbddc[i].texlist_0x08);
            syFree(var_routeModelSlots_8c1bbddc[i].nj_0x0c);
            var_routeModelSlots_8c1bbddc[i].texlist_0x08 = (NJS_TEXLIST *) -1;
        }
    }
}

/* Textures only, no njd. */
STATIC void syncPedestrianAssets_8c013df6(Sint8 *models)
{
    int i;

    LOG_DEBUG(("[ROUTE] reconciling pedestrian textures (models=%p)\n", models))

    for (i = 0; i < 0x41; i++) {
        var_pedestrianAssets_8c1bbfdc[i].requested_0x00 = 0;
        var_pedestrianAssets_8c1bbfdc[i].needsLoad_0x04 = 0;
    }

    while ((i = *models) != -1) {
        var_pedestrianAssets_8c1bbfdc[i].requested_0x00 = 1;
        models++;
        if (var_pedestrianAssets_8c1bbfdc[i].texlist_0x08 == (NJS_TEXLIST *) -1) {
            var_pedestrianAssets_8c1bbfdc[i].needsLoad_0x04 = 1;
        }
    }

    for (i = 0; i < 0x41; i++) {
        if (var_pedestrianAssets_8c1bbfdc[i].needsLoad_0x04 != 0) {
            AsqRequestPvm_8c011ac0(var_commonDir_8c18ad6c, init_pedestrianPvmNames_8c043fd8[i], &var_pedestrianAssets_8c1bbfdc[i].texlist_0x08, 2, 0);
        } else if (var_pedestrianAssets_8c1bbfdc[i].requested_0x00 == 0) {
            if (var_pedestrianAssets_8c1bbfdc[i].texlist_0x08 != (NJS_TEXLIST *) -1) {
                AsqReleaseAndFreeTexlist_8c011e3c(var_pedestrianAssets_8c1bbfdc[i].texlist_0x08);
                var_pedestrianAssets_8c1bbfdc[i].texlist_0x08 = (NJS_TEXLIST *) -1;
            }
        }
    }
}

void RouteFreePedestrianAssets_8c013ee4(void)
{
    int i;

    LOG_DEBUG(("[ROUTE] releasing pedestrian textures\n"))

    for (i = 0; i < 0x41; i++) {
        if (var_pedestrianAssets_8c1bbfdc[i].texlist_0x08 != (NJS_TEXLIST *) -1) {
            AsqReleaseAndFreeTexlist_8c011e3c(var_pedestrianAssets_8c1bbfdc[i].texlist_0x08);
            var_pedestrianAssets_8c1bbfdc[i].texlist_0x08 = (NJS_TEXLIST *) -1;
        }
    }
}

STATIC void freeSegmentAssets_8c013f22(void)
{
    CourseSegment *entry;

    LOG_DEBUG(("[ROUTE] freeing pairs for segment (index=%d)\n", var_currentSegment_8c228708))

    entry = &var_currentCourseConfig_8c18ad18->segments_0x08[var_currentSegment_8c228708];
    if (entry->modelFiles_0x28 != 0) {
        AsqFreeModels_8c0120fe(&var_segmentModels_8c1bc3f0);
    }
    if (entry->tileRegionList_0x0c != 0) {
        TileStreamReleaseAll_8c021a24();
    }
}

STATIC void syncSegmentAssets_8c013f78(void)
{
    CourseSegment *entry;
    char **names;
    int i;

    LOG_DEBUG(("[ROUTE] syncing assets for segment (index=%d)\n", var_currentSegment_8c228708))

    entry = &var_currentCourseConfig_8c18ad18->segments_0x08[var_currentSegment_8c228708];

    if (entry->viewParams_0x24 != 0) {
        var_viewParams_8c18ad28 = entry->viewParams_0x24;
        var_tileDrawSpan_8c226504 = var_viewParams_8c18ad28->tileWindowSpan_0x00 - 1;
        var_tileDrawRadius_8c226508 = var_tileDrawSpan_8c226504 / 2;
        var_farClipDepth_8c227dd0 = var_viewParams_8c18ad28->farClipDepth_0x04;
    }

    if (entry->modelFiles_0x28 != 0) {
        var_segmentModels_8c1bc3f0 = AsqRequestModels_8c012030(var_commonDir_8c18ad6c, entry->modelFiles_0x28, 0x10);
    }

    /* A cutscene's own model set replaces the segment's traffic models.
     * Cutscenes only run in PLAY_MODE_NORMAL. */
    if (var_cutsceneActive_8c1bb900 == 0 || var_playMode_8c1bb8d0 != PLAY_MODE_NORMAL) {
        if (entry->routeModelIndexes_0x10 != 0) {
            var_routeModelIndexes_8c18adb0 = entry->routeModelIndexes_0x10;
            syncRouteModelAssets_8c013c34(entry->routeModelIndexes_0x10);
        }
    } else {
        if (entry->routeModelIndexes_0x10 != 0) {
            var_routeModelIndexes_8c18adb0 = entry->routeModelIndexes_0x10;
        }
        syncRouteModelAssets_8c013c34(init_cutsceneRouteModels_8c043fd4);
    }

    if (entry->pedestrianModelList_0x18 != 0) {
        syncPedestrianAssets_8c013df6(entry->pedestrianModelList_0x18);
    }

    SceneObjectsStartAssetRequests_8c029ad4(entry->sceneObjectList_0x1c);

    if (entry->tileRegionList_0x0c != 0) {
        var_currentTileRegionList_8c226534 = entry->tileRegionList_0x0c;
        for (i = 0, names = entry->datFilenames_0x20; i < 4; i++, names++) {
            AsqRequestDat_8c011182(var_datDir_8c18ad2c, *names, &var_datFiles_8c18adb4[i]);
        }
    } else {
        var_currentTileRegionList_8c226534 = (void *)-1;
    }

    if (var_cutsceneActive_8c1bb900 != 0 && var_playMode_8c1bb8d0 == PLAY_MODE_NORMAL) {
        MessageBoxRequestAssets_8c02aa36();
    }
}

/* Also selects the course's config. */
STATIC void requestCourseAssets_8c014088(void)
{
#if NAOMI_CHANGE_ARCADE_COURSES
    OperatorSettings settings;
#endif

    LOG_DEBUG(("[ROUTE] requesting course %d models\n", var_currentCourse_8c1bb868.courseId_0x00))

    var_currentCourseConfig_8c18ad18 = init_courseTable_8c043ca4[var_currentCourse_8c1bb868.courseId_0x00];
    var_route_8c18ad1c = var_currentCourseConfig_8c18ad18->route_0x00;
    var_timeOfDay_8c18ad20 = var_currentCourseConfig_8c18ad18->timeOfDay_0x04;
    var_sceneParams_8c18ad24 = var_currentCourseConfig_8c18ad18->sceneParams_0x10;
#if NAOMI_CHANGE_ARCADE_COURSES
    settings = CabinetGetOperatorSettings_8c0249be();
    var_currentCourseConfig_8c18ad18->ukn_0x0c = var_currentCourseConfig_8c18ad18->schedules_0x68[settings.schedule_0x00];
#endif

    switch (var_route_8c18ad1c) {
        case ROUTE_SHINJUKU: {
            switch (var_timeOfDay_8c18ad20) {
                case TIME_OF_DAY_DAY:
                case TIME_OF_DAY_EVENING: {
#if NAOMI_CHANGE_COMMON_DIR
                    strcpy(var_commonDir_8c18ad6c, "\\COMMON");
#else
                    strcpy(var_commonDir_8c18ad6c, "\\SD_COMMON");
#endif
                    strcpy(var_pvrDir_8c18ad4c, "\\SD_PVR");
                    break;
                }
                case TIME_OF_DAY_NIGHT: {
#if NAOMI_CHANGE_COMMON_DIR
                    strcpy(var_commonDir_8c18ad6c, "\\COMMON");
#else
                    strcpy(var_commonDir_8c18ad6c, "\\SN_COMMON");
#endif
                    strcpy(var_pvrDir_8c18ad4c, "\\SN_PVR");
                    break;
                }
            }
            break;
        }
        case ROUTE_WANGAN: {
            switch (var_timeOfDay_8c18ad20) {
                case TIME_OF_DAY_DAY:
                case TIME_OF_DAY_EVENING: {
#if NAOMI_CHANGE_COMMON_DIR
                    strcpy(var_commonDir_8c18ad6c, "\\COMMON");
#else
                    strcpy(var_commonDir_8c18ad6c, "\\WD_COMMON");
#endif
                    strcpy(var_pvrDir_8c18ad4c, "\\WD_PVR");
                    break;
                }
                case TIME_OF_DAY_NIGHT: {
#if NAOMI_CHANGE_COMMON_DIR
                    strcpy(var_commonDir_8c18ad6c, "\\COMMON");
#else
                    strcpy(var_commonDir_8c18ad6c, "\\WN_COMMON");
#endif
                    strcpy(var_pvrDir_8c18ad4c, "\\WN_PVR");
                    break;
                }
            }
            break;
        }
        case ROUTE_OME: {
            switch (var_timeOfDay_8c18ad20) {
                case TIME_OF_DAY_DAY:
                case TIME_OF_DAY_EVENING: {
                    strcpy(var_commonDir_8c18ad6c, "\\OD_COMMON");
                    strcpy(var_pvrDir_8c18ad4c, "\\OD_PVR");
                    break;
                }
                case TIME_OF_DAY_NIGHT: {
                    strcpy(var_commonDir_8c18ad6c, "\\ON_COMMON");
                    strcpy(var_pvrDir_8c18ad4c, "\\ON_PVR");
                    break;
                }
            }
            break;
        }
    }

    strcpy(var_commonDirCopy_8c18ad8c, var_commonDir_8c18ad6c);
    strcpy(var_datDir_8c18ad2c, var_commonDir_8c18ad6c);

    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->atariBusFile_0x1c, &var_currentCourse_8c1bb868.atariBus_0x04, 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->lineBusFile_0x20, &var_currentCourse_8c1bb868.lineBus_0x08, 0);
#if NAOMI_CHANGE_RELINE_BUS
    if (var_isAttractDemo_8c1bb8d4 == 0) {
        switch (var_route_8c18ad1c) {
            case ROUTE_SHINJUKU:
                AsqRequestNj_8c011492(var_commonDir_8c18ad6c, "s_reline_bus.dat", &var_currentCourse_8c1bb868.relineBus_0x50, 0);
                break;
            case ROUTE_WANGAN:
                AsqRequestNj_8c011492(var_commonDir_8c18ad6c, "w_reline_bus.dat", &var_currentCourse_8c1bb868.relineBus_0x50, 0);
                break;
        }
    }
#endif
    var_currentCourse_8c1bb868.lineNodes_0x0c = var_currentCourseConfig_8c18ad18->lineNodes_0x24;
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->attrBusFile_0x28, &var_currentCourse_8c1bb868.attrBus_0x10, 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->attrMarkFile_0x2c, &var_currentCourse_8c1bb868.attrMark_0x14, 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->atariCpuFile_0x30, &var_currentCourse_8c1bb868.atariCpu_0x18, 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->lineCpuFile_0x34, &var_currentCourse_8c1bb868.lineCpu_0x1c, 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->attrCpuFile_0x38, &var_currentCourse_8c1bb868.attrCpu_0x20, 0);
#if NAOMI_CHANGE_ARCADE_MAC_FILES
    if (var_isAttractDemo_8c1bb8d4 != 0) {
        AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macCpu1File_0x3c, &var_currentCourse_8c1bb868.macCpu1_0x24);
        AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macSignalFile_0x50, &var_currentCourse_8c1bb868.macSignal_0x38);
        AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macHumG0File_0x48, &var_currentCourse_8c1bb868.macHumG0_0x30);
        AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macHumM0File_0x4c, &var_currentCourse_8c1bb868.macHumM0_0x34);
    }
#else
    AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macCpu1File_0x3c, &var_currentCourse_8c1bb868.macCpu1_0x24);
#endif
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->atariHumFile_0x40, &var_currentCourse_8c1bb868.atariHum_0x28, 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->lineHumFile_0x44, 0, &var_currentCourse_8c1bb868.lineHum_0x2c);
#if !NAOMI_CHANGE_ARCADE_MAC_FILES
    AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macHumG0File_0x48, &var_currentCourse_8c1bb868.macHumG0_0x30);
    AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macHumM0File_0x4c, &var_currentCourse_8c1bb868.macHumM0_0x34);
    AsqRequestDat_8c011182(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->macSignalFile_0x50, &var_currentCourse_8c1bb868.macSignal_0x38);
#endif
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->tileLayer0File_0x54, &var_currentCourse_8c1bb868.tileLayers_0x3c[0], 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->tileLayer1File_0x58, &var_currentCourse_8c1bb868.tileLayers_0x3c[1], 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->tileLayer2File_0x5c, &var_currentCourse_8c1bb868.tileLayers_0x3c[2], 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->tileLayer3File_0x60, &var_currentCourse_8c1bb868.tileLayers_0x3c[3], 0);
    AsqRequestNj_8c011492(var_commonDir_8c18ad6c, var_currentCourseConfig_8c18ad18->tileLayer4File_0x64, &var_currentCourse_8c1bb868.tileLayers_0x3c[4], 0);

    requestVehicleAssets_8c013ae8();
    var_routeModels_8c1bc3ec = AsqRequestModels_8c012030(var_commonDir_8c18ad6c, init_signalModelFiles_8c0440dc, 0x10);
}

/* One bit with no fixed sense: a caller primes it one way, hands
 * AsqProcessQueues_8c011fe0 the other accessor as its completion callback, and
 * polls until it flips. The load tasks here wait for 1, most menus for 0. */
void RouteClearLatch_8c014322(void)
{
    LOG_DEBUG(("[ROUTE] load latch cleared\n"))

    var_loadLatch_8c18adac = 0;
}

int RouteGetLatch_8c01432a(void)
{
    return var_loadLatch_8c18adac;
}

void RouteSetLatch_8c014330(void)
{
    LOG_DEBUG(("[ROUTE] load latch set\n"))

    var_loadLatch_8c18adac = 1;
}

STATIC void routeLoadTask_8c014338(RouteLoadTask *task, void *state)
{
    switch (task->stage_0x08) {
        case ROUTE_LOAD_STATE_INIT:
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            startLoadingScreen_8c026dca();
#endif
            AsqResetQueues_8c011f6c();
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            njSetTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
            njLoadCacheTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
#endif
            requestCourseAssets_8c014088();
            RouteClearLatch_8c014322();
            AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteSetLatch_8c014330);
#if NAOMI_CHANGE_GAME_VIB_PLAYER
            CabinetVibReset_8c0243a2();
#endif
            task->stage_0x08++;
            LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
            return;

        case ROUTE_LOAD_STATE_POST_LOAD:
            if (RouteGetLatch_8c01432a() != 0) {
#if NAOMI_CHANGE_ARCADE_MAC_FILES
                CabinetLoadMacFiles_8c024012();
#endif
                TileStreamInit_8c02175a();
                TrafficRelocatePlacementTable_8c026da4(var_currentCourse_8c1bb868.macCpu1_0x24);
                PedestriansRelocateGroupDefs_8c028de8(var_currentCourse_8c1bb868.macHumG0_0x30);
                PedestriansRelocateGroupLists_8c028dd0(var_currentCourse_8c1bb868.macHumM0_0x34);
                StopSetup_8c02caba();
                // Arm this segment's cutscene first: syncSegmentAssets reads cutsceneActive.
                EventPickForSegment_8c02b170();
                AsqResetQueues_8c011f6c();
                syncSegmentAssets_8c013f78();
                RouteClearLatch_8c014322();
                AsqProcessQueues_8c011fe0(AsqNop_8c011120, TileStreamLoad_8c021810, TileStreamRequestUpload_8c02190a, 0, RouteSetLatch_8c014330);
                task->stage_0x08++;
                LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
            }
            break;

        case ROUTE_LOAD_STATE_WAIT:
            if (RouteGetLatch_8c01432a() != 0) {
                task->stage_0x08++;
                LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
                return;
#endif
            }
            break;

        case ROUTE_LOAD_STATE_IDLE:
            task->stage_0x08++;
            LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            break;

        case ROUTE_LOAD_STATE_DONE:
            if (loadingHoldDone_8c026b98()) {
                task->stage_0x08++;
            }
            break;

        case ROUTE_LOAD_STATE_EXIT:
#else
            return;

        case ROUTE_LOAD_STATE_DONE:
#endif
            TaskUninstall_8c014b66((Task *) task);
            AsqFreeQueues_8c011f7e();
            var_loadScreenActive_8c157a6c = 0;
#if NAOMI_CHANGE_RELINE_BUS
            var_hudState_8c22643c.relinePoint_0x3c = 0;
#endif
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            njReleaseTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
#endif
#if NAOMI_CHANGE_SEGMENT_START_CARDS
            if (var_isAttractDemo_8c1bb8d4 == 0) {
                FUN_8c0365e4();
            } else
#endif
#if NAOMI_CHANGE_ATTRACT_GUIDE
            /* The start switch went down during the demo's loading screen. */
            if (var_loadingStarted_8c1d90a4 != 0) {
                RenderQueueReset_8c02239c();
                var_8c1d9094.busCamera_0x00 = 0;
                ReplayMenuFreeSessionAssets_8c016182();
                CourseMenuFreeResourceGroup_8c0185c4(&var_8c1d9094.res_0x04);
                CabinetStartPlay_8c024976();
                CabinetInstallMotorSetup_8c024514();
            } else
#endif
            {
                GameEnterDrive_8c01306e();
                InputPollDrive_8c012970();
            }
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            endLoadingScreen_8c026dc0();
#endif
            return;
    }

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    drawLoadingScreen_8c026e2c(0);
#else
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &var_loadingResourceGroup_8c1bc3f8, 0);
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_loadingResourceGroup_8c1bc3f8, (task->frame_0x0c++ >> 2) % 6 + 1);
#endif
}

void RouteInstallLoad_8c0144fc(void)
{
    RouteLoadTask *task;
    void *state;

    LOG_DEBUG(("[ROUTE] installing routeLoadTask_8c014338\n"))

#if REV_A_FIX_ROUTE_LOAD_STALE_POINTERS
    var_routeModelIndexes_8c18adb0 = NULL;
    var_viewParams_8c18ad28 = NULL;
#endif

#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    njSetBackColor(0xff418dff, 0xff418dff, 0xff418dff);
#endif
    var_loadScreenActive_8c157a6c = 1;

    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, (void *) routeLoadTask_8c014338, (Task **) &task, &state, 0);
    task->stage_0x08 = ROUTE_LOAD_STATE_INIT;
    task->frame_0x0c = 0;

    njGarbageTexture(var_tex_8c157af8, 0xc00);

    AsqInitQueues_8c011f36(0x20, 0x800, 0x800, 0x40);
}

STATIC void segmentReloadTask_8c014550(SegmentReloadTask *task, void *state)
{
    switch (task->stage_0x08) {
        case SEGMENT_RELOAD_STATE_POST_LOAD:
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            startLoadingScreen_8c026dca();
#endif
            // Arm this segment's cutscene first: syncSegmentAssets reads cutsceneActive.
            EventPickForSegment_8c02b170();
            AsqResetQueues_8c011f6c();
            syncSegmentAssets_8c013f78();
            RouteClearLatch_8c014322();
            AsqProcessQueues_8c011fe0(AsqNop_8c011120, TileStreamLoad_8c021810, TileStreamRequestUpload_8c02190a, 0, RouteSetLatch_8c014330);
#if NAOMI_CHANGE_GAME_VIB_PLAYER
            CabinetVibReset_8c0243a2();
#endif
            task->stage_0x08++;
            LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_segmentReloadStateNames[task->stage_0x08]))
            break;

        case SEGMENT_RELOAD_STATE_WAIT:
            if (RouteGetLatch_8c01432a() != 0) {
                task->stage_0x08++;
                LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_segmentReloadStateNames[task->stage_0x08]))
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
                return;
#endif
            }
            break;

        case SEGMENT_RELOAD_STATE_IDLE:
            task->stage_0x08++;
            LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_segmentReloadStateNames[task->stage_0x08]))
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            break;

        case SEGMENT_RELOAD_STATE_HOLD:
            if (loadingHoldDone_8c026b98()) {
                task->stage_0x08++;
            }
            break;
#else
            return;
#endif

        case SEGMENT_RELOAD_STATE_DONE:
            TaskUninstall_8c014b66((Task *) task);
            AsqFreeQueues_8c011f7e();
            var_loadScreenActive_8c157a6c = 0;
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            njReleaseTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
#endif
#if NAOMI_CHANGE_SEGMENT_START_CARDS
            /* The cast is a no-op; without it SHC folds the + 1 into the load. */
            var_runState_8c2285c4.scheduleTime_0x14 = ((int *) var_currentCourseConfig_8c18ad18->ukn_0x0c)[(int)(var_prevStopSegment_8c22870c + 1)];
#endif
#if !NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE
            njSetTexture(var_interiorTexlist_8c1bc438);
            njLoadCacheTexture(var_interiorTexlist_8c1bc438);
#endif
#if NAOMI_CHANGE_SEGMENT_START_CARDS
            if (var_isAttractDemo_8c1bb8d4 == 0) {
                FUN_8c0366f4();
            } else
#endif
            {
                GameEnterDrive_8c01306e();
                InputPollDrive_8c012970();
                return;
            }
#if NAOMI_CHANGE_SEGMENT_START_CARDS && NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            endLoadingScreen_8c026dc0();
            break;
#endif
    }

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    drawLoadingScreen_8c026e2c(1);
#else
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &var_loadingResourceGroup_8c1bc3f8, 0);
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_loadingResourceGroup_8c1bc3f8, (task->frame_0x0c++ >> 2) % 6 + 1);
#endif
}

void RouteInstallSegmentReload_8c01468e(void)
{
    SegmentReloadTask *task;
    void *state;

    /* Below hard, and in practice, each segment boundary refunds 30 driver
     * points. */
    if (var_progress_8c1ba1cc.difficulty_0xc4 < 2 || var_playMode_8c1bb8d0 == PLAY_MODE_PRACTICE) {
#if NAOMI_CHANGE_SEGMENT_REFUND_SETTING
        var_runState_8c2285c4.driverPoints_0x0c += CabinetGetSegmentRefund_8c0249b8();
#else
        var_runState_8c2285c4.driverPoints_0x0c += 0x1e;
#endif
        if (var_runState_8c2285c4.driverPoints_0x0c > var_runState_8c2285c4.driverPointsMax_0x10) {
            var_runState_8c2285c4.driverPoints_0x0c = var_runState_8c2285c4.driverPointsMax_0x10;
        }
    }

    LOG_DEBUG(("[ROUTE] installing segmentReloadTask_8c014550\n"))

    var_loadScreenActive_8c157a6c = 1;
    TaskInstall_8c014ae8(var_tasks_8c1ba3c8, (void *) segmentReloadTask_8c014550, (Task **) &task, &state, 0);
    task->stage_0x08 = SEGMENT_RELOAD_STATE_POST_LOAD;
    task->frame_0x0c = 0;
    freeSegmentAssets_8c013f22();

    njGarbageTexture(var_tex_8c157af8, 0xc00);
    AsqInitQueues_8c011f36(0x20, 0x800, 0x800, 0x40);
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    njSetTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
    njLoadCacheTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
    njSetBackColor(0xff418dff, 0xff418dff, 0xff418dff);
#endif
}

/* routeLoadTask_8c014338 without TileStreamLoad_8c021810, rebinding the
 * interior texture at the end. Only RouteInstallUnusedLoad_8c014934 installs
 * it, and nothing calls that. */
STATIC void unusedLoadTask_8c014784(RouteLoadTask *task, void *state)
{
    switch (task->stage_0x08) {
        case ROUTE_LOAD_STATE_INIT:
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            startLoadingScreen_8c026dca();
#endif
            AsqResetQueues_8c011f6c();
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            njSetTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
            njLoadCacheTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
#endif
            requestCourseAssets_8c014088();
            RouteClearLatch_8c014322();
            AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, 0, 0, RouteSetLatch_8c014330);
            task->stage_0x08++;
            LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
            break;

        case ROUTE_LOAD_STATE_POST_LOAD:
            if (RouteGetLatch_8c01432a() != 0) {
                TileStreamInit_8c02175a();
                TrafficRelocatePlacementTable_8c026da4(var_currentCourse_8c1bb868.macCpu1_0x24);
                PedestriansRelocateGroupDefs_8c028de8(var_currentCourse_8c1bb868.macHumG0_0x30);
                PedestriansRelocateGroupLists_8c028dd0(var_currentCourse_8c1bb868.macHumM0_0x34);
                StopSetup_8c02caba();
                // Arm this segment's cutscene first: syncSegmentAssets reads cutsceneActive.
                EventPickForSegment_8c02b170();
                AsqResetQueues_8c011f6c();
                syncSegmentAssets_8c013f78();
                RouteClearLatch_8c014322();
                AsqProcessQueues_8c011fe0(AsqNop_8c011120, 0, TileStreamRequestUpload_8c02190a, 0, RouteSetLatch_8c014330);
                task->stage_0x08++;
                LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
            }
            break;

        case ROUTE_LOAD_STATE_WAIT:
            if (RouteGetLatch_8c01432a() != 0) {
                task->stage_0x08++;
                LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
                return;
            }
            break;

        case ROUTE_LOAD_STATE_IDLE:
            task->stage_0x08++;
            LOG_DEBUG(("[ROUTE] State changed: %s\n", DEBUG_routeLoadStateNames[task->stage_0x08]))
            return;

        case ROUTE_LOAD_STATE_DONE:
            TaskUninstall_8c014b66((Task *) task);
            AsqFreeQueues_8c011f7e();
            var_loadScreenActive_8c157a6c = 0;
#if !NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            njReleaseTexture(var_loadingResourceGroup_8c1bc3f8.tlist_0x00);
#endif
            njSetTexture(var_interiorTexlist_8c1bc438);
            njLoadCacheTexture(var_interiorTexlist_8c1bc438);
            GameEnterDrive_8c01306e();
            InputPollDrive_8c012970();
#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
            endLoadingScreen_8c026dc0();
#endif
            return;
    }

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
    drawLoadingScreen_8c026e2c();
#else
    SpriteDraw_8c014f54(0.0f, 0.0f, -5.0f, &var_loadingResourceGroup_8c1bc3f8, 0);
    SpriteDraw_8c014f54(0.0f, 0.0f, -4.0f, &var_loadingResourceGroup_8c1bc3f8, (task->frame_0x0c++ >> 2) % 6 + 1);
#endif
}

/* Unused twin of RouteInstallLoad_8c0144fc. */
void RouteInstallUnusedLoad_8c014934()
{
    RouteLoadTask *task;
    void *state;

#if REV_A_FIX_ROUTE_LOAD_STALE_POINTERS
    var_routeModelIndexes_8c18adb0 = NULL;
    var_viewParams_8c18ad28 = NULL;
#endif

    njSetBackColor(0xff418dff, 0xff418dff, 0xff418dff);
    var_loadScreenActive_8c157a6c = 1;

    TaskInstall_8c014ae8(
        var_tasks_8c1ba3c8,
        (void *) &unusedLoadTask_8c014784,
        (Task **) &task,
        &state,
        0
    );
    task->stage_0x08 = ROUTE_LOAD_STATE_INIT;
    task->frame_0x0c = 0;

    njGarbageTexture(var_tex_8c157af8, 0xc00);

    /* Half RouteInstallLoad_8c0144fc's dat/nj queue sizes. */
    AsqInitQueues_8c011f36(0x20, 0x400, 0x400, 0x40);
}

#if NAOMI_CHANGE_QUAD_SPRITE_SHEETS
void RouteFreeQuadSheet_8c026a3c(QuadSheet *sheet)
{
    if (sheet->texlist_0x00 != NULL) {
        njReleaseTexture(sheet->texlist_0x00);
    }
    syFree(sheet->texlist_0x00);
    if (sheet->texnames_0x04 != NULL) {
        syFree(sheet->texnames_0x04);
    }
    if (sheet->data_0x08 != NULL) {
        syFree(sheet->data_0x08);
    }
    sheet->texlist_0x00 = NULL;
    sheet->texnames_0x04 = NULL;
    sheet->data_0x08 = NULL;
}

int RouteRequestQuadSheet_8c026a7a(QuadSheet *sheet, char **names, char *datFile, int count)
{
    int i;

    if ((sheet->texlist_0x00 = syMalloc(sizeof(NJS_TEXLIST))) == NULL) {
        return 0;
    }
    if ((sheet->texnames_0x04 = syMalloc(count * sizeof(NJS_TEXNAME))) == NULL) {
        return 0;
    }
    sheet->texlist_0x00->textures = sheet->texnames_0x04;
    sheet->texlist_0x00->nbTexture = count;
    for (i = 0; i < count; i++) {
        njSetTextureName(&sheet->texnames_0x04[i], names[i], 0, 0);
    }
    AsqRequestTexlist_8c01181c("\\SYSTEM", sheet->texlist_0x00);
    AsqRequestDat_8c011182("\\SYSTEM", datFile, &sheet->data_0x08);
    return 1;
}
#endif

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
void RouteRequestLoadingScreen_8c026b54(void)
{
    var_loadingScreen_8c1a7624.texlist_0x04 = syMalloc(sizeof(NJS_TEXLIST));
    var_loadingScreen_8c1a7624.texname_0x08 = syMalloc(sizeof(NJS_TEXNAME));
    var_loadingScreen_8c1a7624.texlist_0x04->textures = var_loadingScreen_8c1a7624.texname_0x08;
    var_loadingScreen_8c1a7624.texlist_0x04->nbTexture = 1;
    njSetTextureName(var_loadingScreen_8c1a7624.texname_0x08, "load_arcade.pvr", 0, 0);
    AsqRequestTexlist_8c01181c("\\SYSTEM", var_loadingScreen_8c1a7624.texlist_0x04);
    AsqRequestDat_8c011182("\\SYSTEM", "load_arcade.bin", &var_loadingScreen_8c1a7624.sheet_0x00);
}

STATIC int loadingHoldDone_8c026b98(void)
{
    if (var_loadingScreen_8c1a7624.timer_0x0c <= 0) {
        return 1;
    }
    return 0;
}

/* The timer's bar, blinking every 10 frames. */
STATIC void drawLoadingTimer_8c026baa(void)
{
    int timer;
    int blink;

    if (--var_loadingScreen_8c1a7624.timer_0x0c < 0) {
        var_loadingScreen_8c1a7624.timer_0x0c = 0;
    }
    timer = var_loadingScreen_8c1a7624.timer_0x0c;
    blink = timer / 10;
    if (timer == 0 || blink % 2 != 0) {
        QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 5, 0, 288.0f + var_loadingScreen_8c1a7624.timer_0x0c * 1.4888889f, 232.0f, 0.3f);
    } else {
        QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 5, 1, 288.0f + var_loadingScreen_8c1a7624.timer_0x0c * 1.4888889f, 232.0f, 0.3f);
    }
}

/* Nine dots, one gap walking along them. */
STATIC void drawLoadingDots_8c026c34(void)
{
    int gap;
    int i;

    if (++var_loadingScreen_8c1a7624.frame_0x10 > 27) {
        var_loadingScreen_8c1a7624.frame_0x10 = 0;
    }
    gap = var_loadingScreen_8c1a7624.frame_0x10 / 3;
    for (i = 0; i < 9; i++) {
        if (gap != i) {
            QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 4, 0, 512.0f - i * 32.0f, 304.0f, 0.3f);
        }
    }
}

STATIC void drawLoadingDemo_8c026cf8(int arg)
{
    ArcadeStatus *status = (ArcadeStatus *) var_8c1d8d20;

    QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 6, 0, 256.0f, 144.0f, 0.3f);
    if (status->field_0x0c == 2 && CabinetGetSwitches_8c024c7e(1, 0x80) != 0 && var_loadingStarted_8c1d90a4 == 0) {
        CabinetApplyVolume_8c024294(1);
        sdMidiPlay(var_midiHandles_8c0fcd28[1], 1, 0, 0);
        var_loadingStarted_8c1d90a4 = 1;
        FUN_8c0499c4(0, 0);
    }
}

/* arg: show the current segment (else segment 0). */
STATIC void drawLoadingRoute_8c026d62(int arg)
{
    CourseConfig *config = init_courseTable_8c043ca4[var_currentCourse_8c1bb868.courseId_0x00];
    int segment;

    if (arg == 0) {
        segment = 0;
    } else {
        segment = var_currentSegment_8c228708;
    }
    switch (config->route_0x00) {
        case ROUTE_SHINJUKU:
            QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 0, segment, 256.0f, 144.0f, 0.3f);
            break;
        case ROUTE_WANGAN:
            QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 1, segment, 256.0f, 144.0f, 0.3f);
            break;
    }
}

STATIC void endLoadingScreen_8c026dc0(void)
{
    njSetBackColor(0, 0, 0);
}

STATIC void startLoadingScreen_8c026dca(void)
{
    var_loadingScreen_8c1a7624.timer_0x0c = 90;
    var_loadingScreen_8c1a7624.frame_0x10 = 0;
    njSetBackColor(0xfff5b757, 0xfff5b757, 0xfff5b757);
}

/* arg: drawLoadingRoute_8c026d62's. */
STATIC void drawLoadingScreen_8c026e2c(int arg)
{
    njSetTexture(var_loadingScreen_8c1a7624.texlist_0x04);
    njQuadTextureStart(1);
    njSetQuadTexture(0, -1);
    QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 2, 0, 48.0f, 32.0f, 0.3f);
    QuadSpriteDraw_8c027660(var_loadingScreen_8c1a7624.sheet_0x00, 3, 0, 246.0f, 224.0f, 0.3f);
    drawLoadingTimer_8c026baa();
    drawLoadingDots_8c026c34();
    init_8c061edc[var_isAttractDemo_8c1bb8d4](arg);
    njQuadTextureEnd();
    if (var_isAttractDemo_8c1bb8d4 != 0) {
        TitleDrawPrompt_8c02b8d4(2);
        TitleDrawCredits_8c02baec(1);
    }
}
#endif
