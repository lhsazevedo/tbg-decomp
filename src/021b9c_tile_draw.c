/* @unit TileDraw */
#include <shinobi.h>

#include "includes.h" /* STATIC */
#include "serial_debug.h"
#include "1ba1c8_globals.h"
#include "011120_asset_queues.h" /* LoadedModel */
#include "013ae8_route.h"   /* CourseSceneParams */
#include "014a9c_tasks.h"        /* Task */
#include "021b9c_tile_draw.h"
#include "02171c_tile_stream.h"  /* TileIndex, TileStreamDrawTile_8c021b34 */
#include "02239c_render_queue.h"
#include "022464_render.h"         /* RenderQueueDraw, RenderQueueDraw2 */

/* ====================
 * Non-initialized Globals
 * ====================
 */

NJS_VECTOR var_simpleLightDir_8c2264d8;
NJS_VECTOR var_mirrorSimpleLightDir_8c2264e4;
float var_simpleLightIntensity_8c2264f0[2];
float var_simpleLightColor_8c2264f8[3];
int var_tileDrawSpan_8c226504;
int var_tileDrawRadius_8c226508;
TileIndex *var_tileLayerIndexes_8c22650c[5];
LoadedModel *var_tileLayerSlots_8c226520[5];
TileRect *var_currentTileRegionList_8c226534;
STATIC NJS_VECTOR var_easyLightDir_8c226538;
STATIC float var_easyLightIntensity_8c226544[2];
STATIC float var_easyLightColor_8c22654c[3];

/* ====================
 * Forward Declarations
 * ====================
 */
STATIC void drawTileGrid_8c021b9c(int width, int height);
STATIC void drawTileGridMirror_8c021ec4(int width, int height);

/* ====================
 * Functions
 * ====================
 */

/* Layers 0, 2 and 3 use the Easy light model, layer 1 Simple. */
STATIC void drawTileGrid_8c021b9c(int width, int height)
{
    int colStart, colEnd, row, rowEnd;
    int col, flatIndex;
    int busCol, busRow;

    busCol = (int)var_busState_8c1bb9d0.posX_0x2fc / 150;
    colStart = busCol - var_tileDrawRadius_8c226508;
    colEnd = colStart + var_tileDrawSpan_8c226504;
    if (colStart < 0) {
        colStart = 0;
    }
    if (colEnd >= width) {
        colEnd = width - 1;
    }

    busRow = (int)var_busState_8c1bb9d0.posZ_0x304 / 150;
    row = busRow - var_tileDrawRadius_8c226508;
    rowEnd = row + var_tileDrawSpan_8c226504;
    if (row < 0) {
        row = 0;
    }
    if (rowEnd >= height) {
        rowEnd = height - 1;
    }

    njControl3D(NJD_CONTROL_3D_MODEL_CLIP | NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

    for (; row <= rowEnd; row++) {
        for (col = colStart; col <= colEnd; col++) {
            flatIndex = row * width + col;

            if (var_tileLayerSlots_8c226520[0][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetEasyLight(var_easyLightDir_8c226538.x, var_easyLightDir_8c226538.y, var_easyLightDir_8c226538.z);
                njCnkSetEasyLightIntensity(var_easyLightIntensity_8c226544[0], var_easyLightIntensity_8c226544[1]);
                njCnkSetEasyLightColor(var_easyLightColor_8c22654c[0], var_easyLightColor_8c22654c[1], var_easyLightColor_8c22654c[2]);
                njSetTexture(var_tileLayerSlots_8c226520[0][flatIndex].texlist);
                njCnkEasyDrawObject(var_tileLayerSlots_8c226520[0][flatIndex].njDest);
            }

            if (var_tileLayerSlots_8c226520[1][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetSimpleLight(var_simpleLightDir_8c2264d8.x, var_simpleLightDir_8c2264d8.y, var_simpleLightDir_8c2264d8.z);
                njCnkSetSimpleLightIntensity(var_simpleLightIntensity_8c2264f0[0], var_simpleLightIntensity_8c2264f0[1]);
                njCnkSetSimpleLightColor(var_simpleLightColor_8c2264f8[0], var_simpleLightColor_8c2264f8[1], var_simpleLightColor_8c2264f8[2]);
                njSetTexture(var_tileLayerSlots_8c226520[1][flatIndex].texlist);
                njCnkSimpleDrawObject(var_tileLayerSlots_8c226520[1][flatIndex].njDest);
            }

            if (var_tileLayerSlots_8c226520[2][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetEasyLight(var_easyLightDir_8c226538.x, var_easyLightDir_8c226538.y, var_easyLightDir_8c226538.z);
                njCnkSetEasyLightIntensity(var_easyLightIntensity_8c226544[0], var_easyLightIntensity_8c226544[1]);
                njCnkSetEasyLightColor(var_easyLightColor_8c22654c[0], var_easyLightColor_8c22654c[1], var_easyLightColor_8c22654c[2]);
                njSetTexture(var_tileLayerSlots_8c226520[2][flatIndex].texlist);
                njCnkEasyDrawObject(var_tileLayerSlots_8c226520[2][flatIndex].njDest);
            }

            if (var_tileLayerSlots_8c226520[3][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetEasyLight(var_easyLightDir_8c226538.x, var_easyLightDir_8c226538.y, var_easyLightDir_8c226538.z);
                njCnkSetEasyLightIntensity(var_easyLightIntensity_8c226544[0], var_easyLightIntensity_8c226544[1]);
                njCnkSetEasyLightColor(var_easyLightColor_8c22654c[0], var_easyLightColor_8c22654c[1], var_easyLightColor_8c22654c[2]);
                njSetTexture(var_tileLayerSlots_8c226520[3][flatIndex].texlist);
                njCnkEasyDrawObject(var_tileLayerSlots_8c226520[3][flatIndex].njDest);
            }
        }
    }

    njControl3D(NJD_CONTROL_3D_MODEL_CLIP);
}

/* Differs from drawTileGrid_8c021b9c in layer 1's light direction and its
 * fixed 3x3 window. */
STATIC void drawTileGridMirror_8c021ec4(int width, int height)
{
    int colStart, colEnd, row, rowEnd;
    int col, flatIndex;
    int busCol, busRow;

    busCol = (int)var_busState_8c1bb9d0.posX_0x2fc / 150;
    colStart = busCol - 1;
    colEnd = colStart + 2;
    if (colStart < 0) {
        colStart = 0;
    }
    if (colEnd >= width) {
        colEnd = width - 1;
    }

    busRow = (int)var_busState_8c1bb9d0.posZ_0x304 / 150;
    row = busRow - 1;
    rowEnd = row + 2;
    if (row < 0) {
        row = 0;
    }
    if (rowEnd >= height) {
        rowEnd = height - 1;
    }

    njControl3D(NJD_CONTROL_3D_MODEL_CLIP | NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

    for (; row <= rowEnd; row++) {
        for (col = colStart; col <= colEnd; col++) {
            flatIndex = row * width + col;

            if (var_tileLayerSlots_8c226520[0][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetEasyLight(var_easyLightDir_8c226538.x, var_easyLightDir_8c226538.y, var_easyLightDir_8c226538.z);
                njCnkSetEasyLightIntensity(var_easyLightIntensity_8c226544[0], var_easyLightIntensity_8c226544[1]);
                njCnkSetEasyLightColor(var_easyLightColor_8c22654c[0], var_easyLightColor_8c22654c[1], var_easyLightColor_8c22654c[2]);
                njSetTexture(var_tileLayerSlots_8c226520[0][flatIndex].texlist);
                njCnkEasyDrawObject(var_tileLayerSlots_8c226520[0][flatIndex].njDest);
            }

            if (var_tileLayerSlots_8c226520[1][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetSimpleLight(var_mirrorSimpleLightDir_8c2264e4.x, var_mirrorSimpleLightDir_8c2264e4.y, var_mirrorSimpleLightDir_8c2264e4.z);
                njCnkSetSimpleLightIntensity(var_simpleLightIntensity_8c2264f0[0], var_simpleLightIntensity_8c2264f0[1]);
                njCnkSetSimpleLightColor(var_simpleLightColor_8c2264f8[0], var_simpleLightColor_8c2264f8[1], var_simpleLightColor_8c2264f8[2]);
                njSetTexture(var_tileLayerSlots_8c226520[1][flatIndex].texlist);
                njCnkSimpleDrawObject(var_tileLayerSlots_8c226520[1][flatIndex].njDest);
            }

            if (var_tileLayerSlots_8c226520[2][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetEasyLight(var_easyLightDir_8c226538.x, var_easyLightDir_8c226538.y, var_easyLightDir_8c226538.z);
                njCnkSetEasyLightIntensity(var_easyLightIntensity_8c226544[0], var_easyLightIntensity_8c226544[1]);
                njCnkSetEasyLightColor(var_easyLightColor_8c22654c[0], var_easyLightColor_8c22654c[1], var_easyLightColor_8c22654c[2]);
                njSetTexture(var_tileLayerSlots_8c226520[2][flatIndex].texlist);
                njCnkEasyDrawObject(var_tileLayerSlots_8c226520[2][flatIndex].njDest);
            }

            if (var_tileLayerSlots_8c226520[3][flatIndex].texlist != NULL) {
                njSetCamera(var_drawCamera_8c226558);
                njCnkSetEasyLight(var_easyLightDir_8c226538.x, var_easyLightDir_8c226538.y, var_easyLightDir_8c226538.z);
                njCnkSetEasyLightIntensity(var_easyLightIntensity_8c226544[0], var_easyLightIntensity_8c226544[1]);
                njCnkSetEasyLightColor(var_easyLightColor_8c22654c[0], var_easyLightColor_8c22654c[1], var_easyLightColor_8c22654c[2]);
                njSetTexture(var_tileLayerSlots_8c226520[3][flatIndex].texlist);
                njCnkEasyDrawObject(var_tileLayerSlots_8c226520[3][flatIndex].njDest);
            }
        }
    }

    njControl3D(NJD_CONTROL_3D_MODEL_CLIP);
}

/* Each light direction broadcasts one scene-param component to all three
 * axes before the camera transform. Original behaviour. */
STATIC void enqueueTask_8c0221d0(Task *task, void *state)
{
    njSetCamera(&var_camera_8c1bb904);

    var_easyLightDir_8c226538.x = var_sceneParams_8c18ad24->dir1_0x48.x;
    var_easyLightDir_8c226538.y = var_sceneParams_8c18ad24->dir1_0x48.x;
    var_easyLightDir_8c226538.z = var_sceneParams_8c18ad24->dir1_0x48.x;
    njCalcVector(NULL, &var_easyLightDir_8c226538, &var_easyLightDir_8c226538);

    var_simpleLightDir_8c2264d8.x = var_sceneParams_8c18ad24->dir2_0x68.x;
    var_simpleLightDir_8c2264d8.y = var_sceneParams_8c18ad24->dir2_0x68.x;
    var_simpleLightDir_8c2264d8.z = var_sceneParams_8c18ad24->dir2_0x68.x;
    njCalcVector(NULL, &var_simpleLightDir_8c2264d8, &var_simpleLightDir_8c2264d8);

    njSetCamera(&var_mirrorCamera_8c1bb944);

    var_mirrorSimpleLightDir_8c2264e4.x = var_sceneParams_8c18ad24->dir2_0x68.x;
    var_mirrorSimpleLightDir_8c2264e4.y = var_sceneParams_8c18ad24->dir2_0x68.x;
    var_mirrorSimpleLightDir_8c2264e4.z = var_sceneParams_8c18ad24->dir2_0x68.x;
    njCalcVector(NULL, &var_mirrorSimpleLightDir_8c2264e4, &var_mirrorSimpleLightDir_8c2264e4);

    RenderQueueDraw2_8c022420(RENDER_LAYER_MAIN, drawTileGrid_8c021b9c, var_tileLayerIndexes_8c22650c[0]->width, var_tileLayerIndexes_8c22650c[0]->height);
    RenderQueueDraw2_8c022420(RENDER_LAYER_MIRROR, drawTileGridMirror_8c021ec4, var_tileLayerIndexes_8c22650c[0]->width, var_tileLayerIndexes_8c22650c[0]->height);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, TileStreamDrawTile_8c021b34, (int)state);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, TileStreamDrawTile_8c021b34, (int)state);
}

void TileDrawInstall_8c0222dc(void)
{
    Task *task;
    LoadedModel *state;

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, enqueueTask_8c0221d0, &task, (void **)&state, 8);
    state->texlist = var_segmentModels_8c1bc3f0->texlist;
    state->njDest = var_segmentModels_8c1bc3f0->njDest;

    var_easyLightIntensity_8c226544[0] = var_sceneParams_8c18ad24->rec1_0x54.dif_0x00;
    var_easyLightIntensity_8c226544[1] = var_sceneParams_8c18ad24->rec1_0x54.amb_0x04;
    var_easyLightColor_8c22654c[0] = var_sceneParams_8c18ad24->rec1_0x54.r_0x08;
    var_easyLightColor_8c22654c[1] = var_sceneParams_8c18ad24->rec1_0x54.g_0x0c;
    var_easyLightColor_8c22654c[2] = var_sceneParams_8c18ad24->rec1_0x54.b_0x10;

    var_simpleLightIntensity_8c2264f0[0] = var_sceneParams_8c18ad24->rec2_0x74.dif_0x00;
    var_simpleLightIntensity_8c2264f0[1] = var_sceneParams_8c18ad24->rec2_0x74.amb_0x04;
    var_simpleLightColor_8c2264f8[0] = var_sceneParams_8c18ad24->rec2_0x74.r_0x08;
    var_simpleLightColor_8c2264f8[1] = var_sceneParams_8c18ad24->rec2_0x74.g_0x0c;
    var_simpleLightColor_8c2264f8[2] = var_sceneParams_8c18ad24->rec2_0x74.b_0x10;
}
