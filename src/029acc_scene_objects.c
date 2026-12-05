/* @unit SceneObjects */
/* 8c029acc */
#include <shinobi.h>

#include "029acc_scene_objects.h"
#include "011120_asset_queues.h"
#include "013ae8_route.h"
#include "014a9c_tasks.h"
#include "021b9c_tile_draw.h"
#include "02239c_render_queue.h"
#include "028258_signal.h"
#include "02b2f0_grading.h"
#include "024b4c_bus_camera.h"
#include "1ba1c8_globals.h"
#include "includes.h"
#include "version.h"

/* ====================
 * Type Declarations
 * ====================
 */

/* The crossing lamp model and its 16 grandchildren. */
typedef struct {
    NJS_OBJECT *root;
    NJS_OBJECT *lamps[16];
} FumiLampNodes;

/* A struct, not two floats: the copy compiles to SHC's __quick_evn_mvn. */
typedef struct {
    float posX_0x00;
    float posZ_0x04;
} ObjectAssetType5Extra;

/* A type-2/3 row's flags, as AssetRequestSlot keeps them. */
typedef struct {
    Sint8 sceneGate;
    Sint8 taskFlag;
    Uint8 fogEnable;
    Uint8 control3DEnable;
#ifdef NAOMI_ADD_SCENE_OBJECT_START_PHASE
    Sint8 startPhase;
#endif
} SceneObjectFlags;

/* The data of a {type, data} table row. */
typedef struct {
    char *njFile_0x00;
    char *pvmFile_0x04;
    int pvmCount_0x08;
    union {
        char *motionFile;          /* type 0 */
        char *datFile;             /* type 1 */
        SceneObjectFlags flags;    /* type 2 */
        struct {
            char *file;
            SceneObjectFlags flags;
        } motion;                  /* type 3 */
        int taskFlag;              /* type 4 */
        ObjectAssetType5Extra pos; /* type 5 */
    } ext_0x0c;
} SceneObjectRow;

/* Which members a row uses depends on its type. */
typedef struct {
    NJS_TEXLIST *pvm_0x00;
    NJS_CNK_OBJECT *nj_0x04;
    void *dat_0x08;                 /* NJS_MOTION for types 0/3, DatBlob for type 1 */
    ObjectAssetType5Extra pos_0x0c; /* type 5 */
    Sint8 sceneGate_0x14;           /* types 2/3: scenePresetIds_0x3bc top byte to wait for */
    Sint8 taskFlag_0x15;            /* type 3: loop the motion; type 4: fog enable */
    Uint8 fogEnable_0x16;            /* types 2/3 */
    Uint8 control3DEnable_0x17;      /* types 2/3 */
#ifdef NAOMI_ADD_SCENE_OBJECT_START_PHASE
    Sint8 startPhase_0x18;          /* types 2/3 */
#endif
} AssetRequestSlot;

/* A type-1 row's DAT file: a header, then one child-visibility bitmask per
 * animation step. */
typedef struct {
    int nNodes_0x00;                   /* mask bit n is child n; bit 0 unused */
    int framesPerStep_0x04;
    int stepCount_0x08;
    int step_0x0c;
    int tick_0x10;
    Uint32 *masks_0x14;
    NJS_TEXLIST *texlist_0x18;
    NJS_CNK_OBJECT *model_0x1c;
    Uint32 masks_0x20[1];              /* stepCount_0x08 entries */
} DatBlob;

/* State of every row task, whatever its type; each type uses a subset. */
typedef struct RowTaskState {
    char field_0x00[0x40];
    NJS_TEXLIST *texlist_0x40;
    NJS_CNK_OBJECT *model_0x44;
    void *dat_0x48;                    /* as AssetRequestSlot.dat_0x08; type 6: the train motion */
    ObjectAssetType5Extra pos_0x4c;    /* type-5 only */
    int phase_0x54;                    /* types 2/3/6 */
    float frame_0x58;
    float frameLimit_0x5c;
    float trainFrame_0x60;             /* type-6 only */
    float trainFrameLimit_0x64;        /* type-6 only; zeroed once the train has passed */
    NJS_ARGB material_0x68;            /* type-5 only */
    Uint8 fogEnable_0x78;              /* types 2/3 */
    Uint8 control3DEnable_0x79;        /* types 2/3 */
    Uint8 field_0x7a[2];
} RowTaskState;

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC AssetRequestSlot var_assetRequestSlots_8c228288[16];
/* {type, data} pairs terminated by type -1; -1 when no table is loaded. */
STATIC int *var_assetRequestTable_8c228408;
/* Type-6 (railway crossing) assets: fixed files, so at most one crossing. */
STATIC void *var_fumiGateModel_8c22840c;
STATIC void *var_fumiTexlist_8c228410;
STATIC void *var_fumiCloseMotion_8c228414;
STATIC void *var_fumiOpenMotion_8c228418;
STATIC void *var_fumiLampModel_8c22841c;
STATIC void *var_fumiLampTexlist_8c228420;
STATIC void *var_fumiTrainModel_8c228424;
STATIC void *var_fumiTrainTexlist_8c228428;
STATIC void *var_fumiTrainMotionA_8c22842c;
STATIC void *var_fumiTrainMotionB_8c228430;
STATIC FumiLampNodes var_fumiLampNodes_8c228434;

/* ====================
 * Forward Declarations
 * ====================
 */

void SceneObjectsFreeAssetRequests_8c029cfe(void);

/* ====================
 * Functions
 * ====================
 */

void SceneObjectsClearAssetRequestTable_8c029acc(void)
{
    var_assetRequestTable_8c228408 = (int *)-1;
}

void SceneObjectsStartAssetRequests_8c029ad4(int *table)
{
    AssetRequestSlot *slot;
    int rowIndex;
    SceneObjectRow *row;

    if (table != NULL) {
        if (var_assetRequestTable_8c228408 != table) {
            SceneObjectsFreeAssetRequests_8c029cfe();
            var_assetRequestTable_8c228408 = table;
            for (rowIndex = 0; *table != -1; table += 2, rowIndex++) {
                slot = &var_assetRequestSlots_8c228288[rowIndex];
                switch (*table) {
                case 0:
                    row = *(SceneObjectRow **)(table + 1);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, row->ext_0x0c.motionFile, &slot->dat_0x08, 0);
                    break;
                case 1:
                    row = *(SceneObjectRow **)(table + 1);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, row->njFile_0x00, &slot->nj_0x04, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, row->pvmFile_0x04, &slot->pvm_0x00, row->pvmCount_0x08, 0);
                    AsqRequestDat_8c011182(var_commonDirCopy_8c18ad8c, row->ext_0x0c.datFile, &slot->dat_0x08);
                    break;
                case 2:
                    row = *(SceneObjectRow **)(table + 1);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, row->njFile_0x00, &slot->nj_0x04, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, row->pvmFile_0x04, &slot->pvm_0x00, row->pvmCount_0x08, 0);
                    slot->sceneGate_0x14 = row->ext_0x0c.flags.sceneGate;
                    slot->taskFlag_0x15 = row->ext_0x0c.flags.taskFlag;
                    slot->fogEnable_0x16 = row->ext_0x0c.flags.fogEnable;
                    slot->control3DEnable_0x17 = row->ext_0x0c.flags.control3DEnable;
#ifdef NAOMI_ADD_SCENE_OBJECT_START_PHASE
                    slot->startPhase_0x18 = row->ext_0x0c.flags.startPhase;
#endif
                    break;
                case 3:
                    row = *(SceneObjectRow **)(table + 1);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, row->njFile_0x00, &slot->nj_0x04, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, row->pvmFile_0x04, &slot->pvm_0x00, row->pvmCount_0x08, 0);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, row->ext_0x0c.motion.file, &slot->dat_0x08, 0);
                    slot->sceneGate_0x14 = row->ext_0x0c.motion.flags.sceneGate;
                    slot->taskFlag_0x15 = row->ext_0x0c.motion.flags.taskFlag;
                    slot->fogEnable_0x16 = row->ext_0x0c.motion.flags.fogEnable;
                    slot->control3DEnable_0x17 = row->ext_0x0c.motion.flags.control3DEnable;
#ifdef NAOMI_ADD_SCENE_OBJECT_START_PHASE
                    slot->startPhase_0x18 = row->ext_0x0c.motion.flags.startPhase;
#endif
                    break;
                case 4:
                    row = *(SceneObjectRow **)(table + 1);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, row->njFile_0x00, &slot->nj_0x04, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, row->pvmFile_0x04, &slot->pvm_0x00, row->pvmCount_0x08, 0);
                    slot->taskFlag_0x15 = row->ext_0x0c.taskFlag;
                    break;
                case 5:
                    row = *(SceneObjectRow **)(table + 1);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, row->njFile_0x00, &slot->nj_0x04, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, row->pvmFile_0x04, &slot->pvm_0x00, row->pvmCount_0x08, 0);
                    slot->pos_0x0c = row->ext_0x0c.pos;
                    break;
                case 6:
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, "O_FUMI_00.njd", &var_fumiGateModel_8c22840c, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, "O_FUMI.pvm", &var_fumiTexlist_8c228410, 2, 0);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, "O_FUMI_00.njm", &var_fumiCloseMotion_8c228414, 0);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, "O_FUMI_01.njm", &var_fumiOpenMotion_8c228418, 0);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, "O_FUMI_LAMP.njd", &var_fumiLampModel_8c22841c, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, "O_FUMI_LAMP.pvm", &var_fumiLampTexlist_8c228420, 0x10, 0);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, "od_chu00.njd", &var_fumiTrainModel_8c228424, 0);
                    AsqRequestPvm_8c011ac0(var_commonDirCopy_8c18ad8c, "od_chu00.pvm", &var_fumiTrainTexlist_8c228428, 0x10, 0);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, "o01_tra0.njm", &var_fumiTrainMotionA_8c22842c, 0);
                    AsqRequestNj_8c011492(var_commonDirCopy_8c18ad8c, "o01_tra1.njm", &var_fumiTrainMotionB_8c228430, 0);
                    break;
                }
            }
        }
    } else {
        SceneObjectsFreeAssetRequests_8c029cfe();
    }
}
void SceneObjectsFreeAssetRequests_8c029cfe(void)
{
    AssetRequestSlot *slot;
    int *entry;
    int rowIndex;

    if (var_assetRequestTable_8c228408 == (int *)-1) {
        return;
    }

    for (entry = var_assetRequestTable_8c228408, rowIndex = 0; *entry != -1; entry += 2, rowIndex++) {
        slot = &var_assetRequestSlots_8c228288[rowIndex];
        switch (*entry) {
        case 0:
            syFree(slot->dat_0x08);
            break;
        case 1:
        case 3:
            syFree(slot->nj_0x04);
            AsqReleaseAndFreeTexlist_8c011e3c(slot->pvm_0x00);
            syFree(slot->dat_0x08);
            break;
        case 2:
        case 4:
        case 5:
            syFree(slot->nj_0x04);
            AsqReleaseAndFreeTexlist_8c011e3c(slot->pvm_0x00);
            break;
        case 6:
            syFree(var_fumiGateModel_8c22840c);
            AsqReleaseAndFreeTexlist_8c011e3c(var_fumiTexlist_8c228410);
            syFree(var_fumiCloseMotion_8c228414);
            syFree(var_fumiOpenMotion_8c228418);
            syFree(var_fumiLampModel_8c22841c);
            AsqReleaseAndFreeTexlist_8c011e3c(var_fumiLampTexlist_8c228420);
            syFree(var_fumiTrainModel_8c228424);
            AsqReleaseAndFreeTexlist_8c011e3c(var_fumiTrainTexlist_8c228428);
            syFree(var_fumiTrainMotionA_8c22842c);
            syFree(var_fumiTrainMotionB_8c228430);
            break;
        }
    }
    var_assetRequestTable_8c228408 = (int *)-1;
}
STATIC void drawFlyByModel_8c029e46(int state)
{
    RowTaskState *st = (RowTaskState *)state;

    njSetTexture(st->texlist_0x40);
    njCnkSimpleDrawMotion(st->model_0x44, (NJS_MOTION *)st->dat_0x48, st->frame_0x58);
}
STATIC void flyByModelTask_8c029e68(Task *task, RowTaskState *state)
{
    state->frame_0x58 += 1.0f;
    if (state->frame_0x58 < state->frameLimit_0x5c) {
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawFlyByModel_8c029e46, (int)state);
    } else {
        TaskUninstall_8c014b66(task);
    }
}
/* Every 16-63 frames, runs the row's motion once on a random route model. */
STATIC void rowFlyByTask_8c029e94(Task *task, RowTaskState *state)
{
    Task *newTask;
    RowTaskState *newState;
    int idx;

    if (--task->field_0x08 < 0) {
        if (TaskInstall_8c014ae8(var_tasks_8c1bb448, &flyByModelTask_8c029e68, &newTask,
                (void **)&newState, sizeof(RowTaskState))) {
            do {
                idx = AsqGetRandomInRangeA_8c012178(0xd);
                idx = idx * 2 + 1;
            } while (var_routeModelSlots_8c1bbddc[idx].texlist_0x08 == (NJS_TEXLIST *)-1);
            newState->texlist_0x40 = var_routeModelSlots_8c1bbddc[idx].texlist_0x08;
            newState->model_0x44 = var_routeModelSlots_8c1bbddc[idx].nj_0x0c;
            newState->dat_0x48 = state->dat_0x48;
            newState->frame_0x58 = 0.0f;
            newState->frameLimit_0x5c = state->frameLimit_0x5c;
        }
        task->field_0x08 = AsqGetRandomInRangeA_8c012178(0x30) + 0x10;
    }
}
STATIC void drawDatModel_8c029f2a(int state)
{
    DatBlob *dat = (DatBlob *)((RowTaskState *)state)->dat_0x48;
    njSetTexture(dat->texlist_0x18);
    njCnkSimpleDrawObject(dat->model_0x1c);
}
STATIC void initDatBlob_8c029f42(DatBlob *dat, NJS_TEXLIST *texlist, NJS_CNK_OBJECT *model)
{
    dat->step_0x0c = 0;
    dat->tick_0x10 = 0;
    dat->texlist_0x18 = texlist;
    dat->model_0x1c = model;
    dat->masks_0x14 = dat->masks_0x20;
}
/* Returns 0, step unadvanced, if the model has fewer than nNodes_0x00
 * children. */
STATIC int advanceDatBlob_8c029f54(DatBlob *dat)
{
    if (dat->tick_0x10 == 0) {
        NJS_CNK_OBJECT *node;
        int nodeIndex;

        node = dat->model_0x1c->child;
        for (nodeIndex = 1; nodeIndex < dat->nNodes_0x00; nodeIndex++) {
            if (dat->masks_0x14[dat->step_0x0c] & (1 << nodeIndex)) {
                node->evalflags = 0x36;
            } else {
                node->evalflags = 0x3e;
            }
            if (node->sibling != NULL) {
                node = node->sibling;
            } else if (nodeIndex != dat->nNodes_0x00 - 1) {
                return 0;
            }
        }
        dat->step_0x0c++;
        if (dat->step_0x0c >= dat->stepCount_0x08) {
            dat->step_0x0c = 0;
        }
    }
    dat->tick_0x10++;
    if (dat->tick_0x10 >= dat->framesPerStep_0x04) {
        dat->tick_0x10 = 0;
    }
    return 1;
}
STATIC void rowDatTask_8c029fcc(Task *task, RowTaskState *state)
{
    advanceDatBlob_8c029f54((DatBlob *)state->dat_0x48);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawDatModel_8c029f2a, (int)state);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, drawDatModel_8c029f2a, (int)state);
}
STATIC void drawRowModel_8c02a048(int state)
{
    RowTaskState *st = (RowTaskState *)state;

    if (!st->control3DEnable_0x79) {
        njControl3D(0);
    }
    if (!st->fogEnable_0x78) {
        njFogDisable();
    }
    njSetTexture(st->texlist_0x40);
    njCnkSimpleDrawObject(st->model_0x44);
    njFogEnable();
    njControl3D(0x100);
}
/* Appears once scenePresetIds_0x3bc's top byte matches task->field_0x08. */
STATIC void rowModelTask_8c02a08a(Task *task, RowTaskState *state)
{
    switch (state->phase_0x54) {
    case 0:
        if (task->field_0x08 == (int)(var_busState_8c1bb9d0.scenePresetIds_0x3bc & 0xff000000)) {
            state->phase_0x54 = state->phase_0x54 + 1;
        }
        break;
    case 1:
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawRowModel_8c02a048, (int)state);
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, drawRowModel_8c02a048, (int)state);
        break;
    }
}
STATIC void drawRowMotionModel_8c02a0d6(int state)
{
    RowTaskState *st = (RowTaskState *)state;

    if (!st->control3DEnable_0x79) {
        njControl3D(0);
    }
    if (!st->fogEnable_0x78) {
        njFogDisable();
    }
    njSetTexture(st->texlist_0x40);
    njCnkSimpleDrawMotion(st->model_0x44, (NJS_MOTION *)st->dat_0x48, st->frame_0x58);
    njFogEnable();
    njControl3D(0x100);
}
/* Triggered like rowModelTask_8c02a08a; task->field_0x0c loops the motion. */
STATIC void rowMotionModelTask_8c02a120(Task *task, RowTaskState *state)
{
    switch (state->phase_0x54) {
    case 0:
        if (task->field_0x08 == (int)(var_busState_8c1bb9d0.scenePresetIds_0x3bc & 0xff000000)) {
            state->phase_0x54 = state->phase_0x54 + 1;
        }
        return;
    case 1:
        state->frame_0x58 += 1.0f;
        if (state->frame_0x58 < state->frameLimit_0x5c) {
            RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawRowMotionModel_8c02a0d6, (int)state);
        } else if (task->field_0x0c != 0) {
            state->frame_0x58 = 0.0f;
        } else {
            TaskUninstall_8c014b66(task);
        }
        break;
    }
}
STATIC void drawRowSimpleModel_8c02a1b2(int state, int fogEnable)
{
    njControl3D(0);
    if (fogEnable == 0) {
        njFogDisable();
    }
    njSetTexture(((RowTaskState *)state)->texlist_0x40);
    njCnkSimpleDrawObject(((RowTaskState *)state)->model_0x44);
    njFogEnable();
    njControl3D(0x100);
}
STATIC void rowSimpleModelTask_8c02a1f0(Task *task, RowTaskState *state)
{
    RenderQueueDraw2_8c022420(RENDER_LAYER_MAIN, drawRowSimpleModel_8c02a1b2, (int)state, task->field_0x08);
}
STATIC void drawRowMaterialModel_8c02a206(int state)
{
    RowTaskState *st = (RowTaskState *)state;

    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    njSetConstantMaterial(&st->material_0x68);
    njSetTexture(st->texlist_0x40);
    njCnkSimpleDrawObject(st->model_0x44);
    njControl3D(0x100);
}
/* Material alpha runs from -0.5 within 10 of the bus to 0 at 20 and beyond. */
STATIC void rowMaterialModelTask_8c02a27c(void *task, RowTaskState *state)
{
    float x;
    float z;
    float dist;

    if (var_cameraMode_8c227d9c >= 2) {
        x = (var_busState_8c1bb9d0.posX_0x2fc + var_busState_8c1bb9d0.base.posX_0x0f4) / 2.0f;
        z = (var_busState_8c1bb9d0.posZ_0x304 + var_busState_8c1bb9d0.base.posZ_0x0fc) / 2.0f;
        dist = njSqrt((x - state->pos_0x4c.posX_0x00) * (x - state->pos_0x4c.posX_0x00)
                      + (z - state->pos_0x4c.posZ_0x04) * (z - state->pos_0x4c.posZ_0x04));
        if (dist > 20.0f) {
            state->material_0x68.a = 0.0f;
        } else {
            dist -= 10.0f;
            if (dist < 0.0f) {
                dist = 0.0f;
            }
            state->material_0x68.a = dist * 0.05f - 0.5f;
        }
    } else {
        state->material_0x68.a = 0.0f;
    }
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawRowMaterialModel_8c02a206, (int)state);
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, drawRowMaterialModel_8c02a206, (int)state);
}
/* lamps[0..7] and [8..15]: the children of the root's first two children. */
STATIC void resolveObjectGrandchildren_8c02a322(FumiLampNodes *nodes)
{
    NJS_OBJECT *node;

    node = nodes->root->child->child;
    nodes->lamps[0] = node;
    node = node->sibling;
    nodes->lamps[1] = node;
    node = node->sibling;
    nodes->lamps[2] = node;
    node = node->sibling;
    nodes->lamps[3] = node;
    node = node->sibling;
    nodes->lamps[4] = node;
    node = node->sibling;
    nodes->lamps[5] = node;
    node = node->sibling;
    nodes->lamps[6] = node;
    node = node->sibling;
    nodes->lamps[7] = node;

    node = nodes->root->child->sibling->child;
    nodes->lamps[8] = node;
    node = node->sibling;
    nodes->lamps[9] = node;
    node = node->sibling;
    nodes->lamps[10] = node;
    node = node->sibling;
    nodes->lamps[11] = node;
    node = node->sibling;
    nodes->lamps[12] = node;
    node = node->sibling;
    nodes->lamps[13] = node;
    node = node->sibling;
    nodes->lamps[14] = node;
    node = node->sibling;
    nodes->lamps[15] = node;
}
/* Never called in the original. */
NM_STATIC void setGrandchildEvalFlags_8c02a370(FumiLampNodes *nodes, Uint8 selector)
{
    switch (selector) {
    case 0:
        nodes->lamps[0]->evalflags = 0x37;
        nodes->lamps[1]->evalflags = 0x37;
        nodes->lamps[2]->evalflags = 0x3f;
        nodes->lamps[3]->evalflags = 0x3f;
        nodes->lamps[4]->evalflags = 0x3f;
        nodes->lamps[5]->evalflags = 0x3f;
        nodes->lamps[6]->evalflags = 0x3f;
        nodes->lamps[7]->evalflags = 0x3f;
        nodes->lamps[8]->evalflags = 0x37;
        nodes->lamps[9]->evalflags = 0x37;
        nodes->lamps[10]->evalflags = 0x3f;
        nodes->lamps[11]->evalflags = 0x3f;
        nodes->lamps[12]->evalflags = 0x3f;
        nodes->lamps[13]->evalflags = 0x3f;
        nodes->lamps[14]->evalflags = 0x3f;
        nodes->lamps[15]->evalflags = 0x3f;
        break;
    case 1:
        nodes->lamps[0]->evalflags = 0x3f;
        nodes->lamps[1]->evalflags = 0x3f;
        nodes->lamps[2]->evalflags = 0x37;
        nodes->lamps[3]->evalflags = 0x37;
        nodes->lamps[4]->evalflags = 0x3f;
        nodes->lamps[5]->evalflags = 0x3f;
        nodes->lamps[6]->evalflags = 0x3f;
        nodes->lamps[7]->evalflags = 0x37;
        nodes->lamps[8]->evalflags = 0x3f;
        nodes->lamps[9]->evalflags = 0x3f;
        nodes->lamps[10]->evalflags = 0x37;
        nodes->lamps[11]->evalflags = 0x37;
        nodes->lamps[12]->evalflags = 0x3f;
        nodes->lamps[13]->evalflags = 0x3f;
        nodes->lamps[14]->evalflags = 0x3f;
        nodes->lamps[15]->evalflags = 0x37;
        break;
    case 2:
        nodes->lamps[0]->evalflags = 0x3f;
        nodes->lamps[1]->evalflags = 0x3f;
        nodes->lamps[2]->evalflags = 0x3f;
        nodes->lamps[3]->evalflags = 0x3f;
        nodes->lamps[4]->evalflags = 0x37;
        nodes->lamps[5]->evalflags = 0x37;
        nodes->lamps[6]->evalflags = 0x37;
        nodes->lamps[7]->evalflags = 0x3f;
        nodes->lamps[8]->evalflags = 0x3f;
        nodes->lamps[9]->evalflags = 0x3f;
        nodes->lamps[10]->evalflags = 0x3f;
        nodes->lamps[11]->evalflags = 0x3f;
        nodes->lamps[12]->evalflags = 0x37;
        nodes->lamps[13]->evalflags = 0x37;
        nodes->lamps[14]->evalflags = 0x37;
        nodes->lamps[15]->evalflags = 0x3f;
        break;
    default:
        break;
    }
}
STATIC void drawFumiCrossing_8c02a47c(int state)
{
    RowTaskState *st = (RowTaskState *)state;

    njSetTexture((NJS_TEXLIST *)var_fumiTexlist_8c228410);
    switch (st->phase_0x54) {
    case 0:
    case 1:
        njCnkSimpleDrawMotion((NJS_CNK_OBJECT *)var_fumiGateModel_8c22840c, (NJS_MOTION *)var_fumiCloseMotion_8c228414,
                              st->frame_0x58);
        break;
    case 2:
    case 3:
    case 4:
        njCnkSimpleDrawMotion((NJS_CNK_OBJECT *)var_fumiGateModel_8c22840c, (NJS_MOTION *)var_fumiOpenMotion_8c228418,
                              st->frame_0x58);
        break;
    }

    njSetTexture((NJS_TEXLIST *)var_fumiLampTexlist_8c228420);
    njCnkSimpleDrawObject((NJS_CNK_OBJECT *)var_fumiLampModel_8c22841c);

    if (st->trainFrameLimit_0x64 > 0.0f) {
        njSetTexture((NJS_TEXLIST *)var_fumiTrainTexlist_8c228428);
        njCnkSimpleDrawMotion(st->model_0x44, (NJS_MOTION *)st->dat_0x48, st->trainFrame_0x60);
    }
}
/* Phases: 0 idle until scenePresetIds_0x3bc's top byte is set, 1 gate closing,
 * 2 train passing, 3 gate opening, 4 done. */
STATIC void fumiCrossingTask_8c02a4f8(void *task, RowTaskState *state)
{
    switch (state->phase_0x54) {
    case 0:
        if (var_busState_8c1bb9d0.scenePresetIds_0x3bc & 0xff000000) {
            state->phase_0x54++;
            *var_trafficSignalFrames_8c227e24 = 0;
        }
        return;
    case 1:
        state->frame_0x58 += 1.0f;
        if (state->frame_0x58 >= state->frameLimit_0x5c) {
            state->phase_0x54 = state->phase_0x54 + 1;
            state->frame_0x58 = 0.0f;
            state->frameLimit_0x5c = (float)((NJS_MOTION *)var_fumiOpenMotion_8c228418)->nbFrame - 1.0f;
        }
        break;
    case 2:
        state->trainFrame_0x60 += 1.0f;
        if (state->trainFrame_0x60 >= state->trainFrameLimit_0x64) {
            state->phase_0x54 = state->phase_0x54 + 1;
            state->trainFrameLimit_0x64 = 0.0f;
        }
        break;
    case 3:
        state->frame_0x58 += 1.0f;
        if (state->frame_0x58 >= state->frameLimit_0x5c) {
            state->phase_0x54 = state->phase_0x54 + 1;
            state->frame_0x58 = state->frameLimit_0x5c;
        }
    case 4:
        break;
    }
    RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, drawFumiCrossing_8c02a47c, (int)state);
}
/* arg0 is the draw layer. */
STATIC void setSimpleLightCallback_8c02a5d0(int arg0)
{
    NJS_VECTOR *dir = (arg0 == 0) ? &var_simpleLightDir_8c2264d8 : &var_mirrorSimpleLightDir_8c2264e4;

    njCnkSetSimpleLight(dir->x, dir->y, dir->z);
    njCnkSetSimpleLightIntensity(var_simpleLightIntensity_8c2264f0[0], var_simpleLightIntensity_8c2264f0[1]);
    njCnkSetSimpleLightColor(var_simpleLightColor_8c2264f8[0], var_simpleLightColor_8c2264f8[1], var_simpleLightColor_8c2264f8[2]);
}
STATIC void execRowTaskGroupTask_8c02a60e(void)
{
    if (var_runState_8c2285c4.runPhase_0x00 != 0) {
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MAIN, setSimpleLightCallback_8c02a5d0, 0);
        RenderQueueDraw_8c0223ea(RENDER_LAYER_MIRROR, setSimpleLightCallback_8c02a5d0, 1);
        TaskRunGroup_8c014b42(var_tasks_8c1bb448);
    }
}
void SceneObjectsInstall_8c02a6ac(void)
{
    int *entry;
    int rowIndex;
    Task *task;
    RowTaskState *state;

    if (var_assetRequestTable_8c228408 == (int *)-1) {
        return;
    }

    for (entry = var_assetRequestTable_8c228408, rowIndex = 0; *entry != -1; entry += 2, rowIndex++) {
        switch (*entry) {
#ifdef NAOMI_ADD_SCENE_OBJECT_START_PHASE
        default: /* a guess; shapes the scratch registers */
            break;
#endif
        case 0:
            TaskInstall_8c014ae8(var_tasks_8c1bb448, &rowFlyByTask_8c029e94, &task, (void **)&state, sizeof(RowTaskState));
            state->dat_0x48 = var_assetRequestSlots_8c228288[rowIndex].dat_0x08;
            state->frameLimit_0x5c = (float)((NJS_MOTION *)var_assetRequestSlots_8c228288[rowIndex].dat_0x08)->nbFrame - 1.0f;
            task->field_0x08 = 0;
            break;
        case 1:
            TaskInstall_8c014ae8(var_tasks_8c1bb448, &rowDatTask_8c029fcc, &task, (void **)&state, sizeof(RowTaskState));
            initDatBlob_8c029f42((DatBlob *)var_assetRequestSlots_8c228288[rowIndex].dat_0x08, var_assetRequestSlots_8c228288[rowIndex].pvm_0x00, var_assetRequestSlots_8c228288[rowIndex].nj_0x04);
            state->dat_0x48 = var_assetRequestSlots_8c228288[rowIndex].dat_0x08;
            break;
        case 2:
            TaskInstall_8c014ae8(var_tasks_8c1bb448, &rowModelTask_8c02a08a, &task, (void **)&state, sizeof(RowTaskState));
#ifdef NAOMI_ADD_SCENE_OBJECT_START_PHASE
            state->phase_0x54 = var_assetRequestSlots_8c228288[rowIndex].startPhase_0x18;
#else
            state->phase_0x54 = 0;
#endif
            state->texlist_0x40 = var_assetRequestSlots_8c228288[rowIndex].pvm_0x00;
            state->model_0x44 = var_assetRequestSlots_8c228288[rowIndex].nj_0x04;
            task->field_0x08 = (int)var_assetRequestSlots_8c228288[rowIndex].sceneGate_0x14 << 0x18;
            task->field_0x0c = (void *)(int)var_assetRequestSlots_8c228288[rowIndex].taskFlag_0x15;
            state->fogEnable_0x78 = var_assetRequestSlots_8c228288[rowIndex].fogEnable_0x16;
            state->control3DEnable_0x79 = var_assetRequestSlots_8c228288[rowIndex].control3DEnable_0x17;
            break;
        case 3:
            TaskInstall_8c014ae8(var_tasks_8c1bb448, &rowMotionModelTask_8c02a120, &task, (void **)&state, sizeof(RowTaskState));
#ifdef NAOMI_ADD_SCENE_OBJECT_START_PHASE
            state->phase_0x54 = var_assetRequestSlots_8c228288[rowIndex].startPhase_0x18;
#else
            state->phase_0x54 = 0;
#endif
            state->texlist_0x40 = var_assetRequestSlots_8c228288[rowIndex].pvm_0x00;
            state->model_0x44 = var_assetRequestSlots_8c228288[rowIndex].nj_0x04;
            state->dat_0x48 = var_assetRequestSlots_8c228288[rowIndex].dat_0x08;
            state->frame_0x58 = 0.0f;
            state->frameLimit_0x5c = (float)((NJS_MOTION *)var_assetRequestSlots_8c228288[rowIndex].dat_0x08)->nbFrame - 1.0f;
            task->field_0x08 = (int)var_assetRequestSlots_8c228288[rowIndex].sceneGate_0x14 << 0x18;
            task->field_0x0c = (void *)(int)var_assetRequestSlots_8c228288[rowIndex].taskFlag_0x15;
            state->fogEnable_0x78 = var_assetRequestSlots_8c228288[rowIndex].fogEnable_0x16;
            state->control3DEnable_0x79 = var_assetRequestSlots_8c228288[rowIndex].control3DEnable_0x17;
            break;
        case 4:
            TaskInstall_8c014ae8(var_tasks_8c1bb448, &rowSimpleModelTask_8c02a1f0, &task, (void **)&state, sizeof(RowTaskState));
            state->texlist_0x40 = var_assetRequestSlots_8c228288[rowIndex].pvm_0x00;
            state->model_0x44 = var_assetRequestSlots_8c228288[rowIndex].nj_0x04;
            task->field_0x08 = (int)var_assetRequestSlots_8c228288[rowIndex].taskFlag_0x15;
            break;
        case 5:
            TaskInstall_8c014ae8(var_tasks_8c1bb448, &rowMaterialModelTask_8c02a27c, &task, (void **)&state, sizeof(RowTaskState));
            state->texlist_0x40 = var_assetRequestSlots_8c228288[rowIndex].pvm_0x00;
            state->model_0x44 = var_assetRequestSlots_8c228288[rowIndex].nj_0x04;
            state->pos_0x4c = var_assetRequestSlots_8c228288[rowIndex].pos_0x0c;
            state->material_0x68.r = state->material_0x68.g = state->material_0x68.b = 0.0f;
            break;
        case 6:
            /* Original bug: passes state (stale from the previous row), not
             * &state, as the out-param. */
            TaskInstall_8c014ae8(var_tasks_8c1bb448, &fumiCrossingTask_8c02a4f8, &task, (void **)state, sizeof(RowTaskState));
            state->phase_0x54 = 0;
            state->frame_0x58 = 0.0f;
            state->frameLimit_0x5c = (float)((NJS_MOTION *)var_fumiCloseMotion_8c228414)->nbFrame - 1.0f;
            state->trainFrame_0x60 = 0.0f;
            if (AsqGetRandomInRangeA_8c012178(2)) {
                state->dat_0x48 = var_fumiTrainMotionA_8c22842c;
            } else {
                state->dat_0x48 = var_fumiTrainMotionB_8c228430;
            }
            state->trainFrameLimit_0x64 = (float)((NJS_MOTION *)state->dat_0x48)->nbFrame - 1.0f;
            var_fumiLampNodes_8c228434.root = (NJS_OBJECT *)var_fumiLampModel_8c22841c;
            resolveObjectGrandchildren_8c02a322(&var_fumiLampNodes_8c228434);
            break;
        }
    }

    TaskInstall_8c014ae8(var_tasks_8c1ba5e8, &execRowTaskGroupTask_8c02a60e, &task, (void **)&state, 0);
}
