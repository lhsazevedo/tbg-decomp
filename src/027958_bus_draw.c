/* @unit BusDraw */

#include <shinobi.h>

#include "includes.h" /* STATIC */
#include "013ae8_route.h"
#include "1ba1c8_globals.h"
#include "026710_traffic.h"      /* TrafficEntry */
#include "020914_ground_query.h" /* GroundQueryResult */
#include "020b6c_ground_probe.h" /* GroundProbeTrackPolygonAtHeight_8c021290, GroundProbeInterpolateHeight_8c020f7e */
#include "020594_vehicle_model.h" /* VehicleModelPlace_8c020594 */
#include "022464_render.h"         /* RenderQueueDraw2_8c022420 */
#include "028258_signal.h" /* TrafficSignal */
#include "027958_bus_draw.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Every node this unit switches is authored with the same eval flags, so
 * showing and hiding one only moves NJD_EVAL_HIDE. */
#define EVAL_SHOWN  (NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL | \
                     NJD_EVAL_BREAK | NJD_EVAL_ZXY_ANG)
#define EVAL_HIDDEN (EVAL_SHOWN | NJD_EVAL_HIDE)

/* One world unit of travel is one full wheel revolution. */
#define WHEEL_TURNS_PER_UNIT 65536.0f

/* Suspension lean, in BAMS (0x10000 = 360 degrees): roll 1 degree per frame
 * up to 4, pitch 0.75 up to 3. */
#define ROLL_STEP_MAX   0x0b6
#define ROLL_MAX        0x2d8
#define PITCH_STEP_MAX  0x089
#define PITCH_MAX       0x222
#define PITCH_PER_ACCEL 45000.0f
#define ROLL_PER_STEER  1.0f

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void drawAhead_8c027a88(int entityArg, int lod);
STATIC void drawMirror_8c027bac(int entityArg, int lod);

/* ====================
 * Functions
 * ====================
 */

void BusDrawUpdateModels_8c027958(BusState *bus)
{
    bus->base.bodyNode_0x018->ang[0] = bus->base.pitchAngle_0x078;
    bus->base.bodyNode_0x018->ang[2] = bus->base.rollAngle_0x07c;
    bus->base.frontWheelA_0x01c->ang[0] = bus->base.distanceTraveled_0x070;
    bus->base.frontWheelA_0x01c->ang[1] = bus->base.steerAngle_0x074;
    bus->base.frontWheelB_0x020->ang[0] = bus->base.distanceTraveled_0x070;
    bus->base.frontWheelB_0x020->ang[1] = bus->base.steerAngle_0x074;
    bus->base.rearWheelA_0x024->ang[0] = bus->base.distanceTraveled_0x070;

    if (bus->base.blinker_0x080 & 1) {
        bus->base.blinkerLights_0x02c[0]->evalflags = EVAL_SHOWN;
    } else {
        bus->base.blinkerLights_0x02c[0]->evalflags = EVAL_HIDDEN;
    }
    if (bus->base.blinker_0x080 & 2) {
        bus->base.blinkerLights_0x02c[1]->evalflags = EVAL_SHOWN;
    } else {
        bus->base.blinkerLights_0x02c[1]->evalflags = EVAL_HIDDEN;
    }
    if (bus->base.blinker_0x080 & 4) {
        bus->base.blinkerLights_0x02c[2]->evalflags = EVAL_SHOWN;
    } else {
        bus->base.blinkerLights_0x02c[2]->evalflags = EVAL_HIDDEN;
    }
    if (bus->base.blinker_0x080 & 8) {
        bus->base.blinkerLights_0x02c[3]->evalflags = EVAL_SHOWN;
    } else {
        bus->base.blinkerLights_0x02c[3]->evalflags = EVAL_HIDDEN;
    }
    if (bus->base.blinker_0x080 & 16) {
        bus->base.blinkerLights_0x02c[4]->evalflags = EVAL_SHOWN;
    } else {
        bus->base.blinkerLights_0x02c[4]->evalflags = EVAL_HIDDEN;
    }

    switch (bus->base.typeCode_0x000) {
    /* Vehicle types with no extra nodes bound. */
    case 0x0:
    case 0x2:
    case 0x4:
    case 0x6:
    case 0x8:
    case 0x12:
        break;

    case 0x14:
    case 0x16:
        bus->base.rearWheelB_0x028->ang[0] = bus->base.distanceTraveled_0x070;
        if (bus->base.blinker_0x080 & 0x40) {
            bus->base.turnLampB_0x044->evalflags = EVAL_SHOWN;
        } else {
            bus->base.turnLampB_0x044->evalflags = EVAL_HIDDEN;
        }
        break;

    case 0xe:
    case 0x10:
        bus->base.rearWheelB_0x028->ang[0] = bus->base.distanceTraveled_0x070;
        break;

    case 0x1c:
    case 0x1e:
        if (bus->base.blinker_0x080 & 0x20) {
            bus->base.turnLampA_0x040->evalflags = EVAL_SHOWN;
        } else {
            bus->base.turnLampA_0x040->evalflags = EVAL_HIDDEN;
        }
        break;

    case 0x1a:
        if (bus->base.blinker_0x080 & 0x40) {
            bus->base.turnLampC_0x048->evalflags = EVAL_SHOWN;
        } else {
            bus->base.turnLampC_0x048->evalflags = EVAL_HIDDEN;
        }
        break;

    default:
        break;
    }
}


STATIC void drawAhead_8c027a88(int entityArg, int lod)
{
    TrafficEntry *entity = (TrafficEntry *)entityArg;

    njMultiMatrix(0, &entity->base.worldMatrix_0x084);

    if (lod == 0) {
        njCnkSetSimpleLightIntensity(entity->base.simpleLightIntensity_0x0c4[0],
                                     entity->base.simpleLightIntensity_0x0c4[1]);
        njCnkSetSimpleLightColor(entity->base.simpleLightColor_0x0cc[0],
                                 entity->base.simpleLightColor_0x0cc[1],
                                 entity->base.simpleLightColor_0x0cc[2]);
        BusDrawUpdateModels_8c027958((BusState *)entity);
        njSetTexture(entity->base.texlistLarge_0x004);
        njCnkSimpleDrawObject((NJS_CNK_OBJECT *)entity->base.modelLarge_0x00c);
        njControl3D(NJD_CONTROL_3D_MODEL_CLIP | NJD_CONTROL_3D_SHADOW |
                    NJD_CONTROL_3D_TRANS_MODIFIER);
        njCnkModDrawObject((NJS_CNK_OBJECT *)entity->base.shadowModel_0x014);
        njControl3D(NJD_CONTROL_3D_MODEL_CLIP);
    } else if (var_timeOfDay_8c18ad20 == TIME_OF_DAY_NIGHT) {
        njCnkSetSimpleLightIntensity(entity->base.simpleLightIntensity_0x0c4[0],
                                     entity->base.simpleLightIntensity_0x0c4[1]);
        njCnkSetSimpleLightColor(entity->base.simpleLightColor_0x0cc[0],
                                 entity->base.simpleLightColor_0x0cc[1],
                                 entity->base.simpleLightColor_0x0cc[2]);
        njSetTexture(entity->base.texlistSmall_0x008);
        njCnkSimpleDrawObject((NJS_CNK_OBJECT *)entity->base.modelSmall_0x010);
    } else {
        njCnkSetEasyLightIntensity(entity->base.easyLightIntensity_0x0d8[0],
                                   entity->base.easyLightIntensity_0x0d8[1]);
        njCnkSetEasyLightColor(entity->base.easyLightColor_0x0e0[0],
                               entity->base.easyLightColor_0x0e0[1],
                               entity->base.easyLightColor_0x0e0[2]);
        njSetTexture(entity->base.texlistSmall_0x008);
        njCnkEasyDrawObject((NJS_CNK_OBJECT *)entity->base.modelSmall_0x010);
    }
}

STATIC void drawMirror_8c027bac(int entityArg, int lod)
{
    TrafficEntry *entity = (TrafficEntry *)entityArg;

    njMultiMatrix(0, &entity->base.worldMatrix_0x084);

    if (lod == 0) {
        njCnkSetSimpleLightIntensity(entity->base.simpleLightIntensity_0x0c4[0],
                                     entity->base.simpleLightIntensity_0x0c4[1]);
        njCnkSetSimpleLightColor(entity->base.simpleLightColor_0x0cc[0],
                                 entity->base.simpleLightColor_0x0cc[1],
                                 entity->base.simpleLightColor_0x0cc[2]);
        BusDrawUpdateModels_8c027958((BusState *)entity);
        njSetTexture(entity->base.texlistLarge_0x004);
        njCnkSimpleDrawObject((NJS_CNK_OBJECT *)entity->base.modelLarge_0x00c);
    } else {
        njCnkSetEasyLightIntensity(entity->base.easyLightIntensity_0x0d8[0],
                                   entity->base.easyLightIntensity_0x0d8[1]);
        njCnkSetEasyLightColor(entity->base.easyLightColor_0x0e0[0],
                               entity->base.easyLightColor_0x0e0[1],
                               entity->base.easyLightColor_0x0e0[2]);
        njSetTexture(entity->base.texlistSmall_0x008);
        njCnkEasyDrawObject((NJS_CNK_OBJECT *)entity->base.modelSmall_0x010);
    }
}

void BusDrawPlaceEntity_8c027c3c(TrafficEntry *entity, float accel)
{
    TrafficEntry *e = entity;
    Vehicle *v = &entity->base;
    BusState *bus = &var_busState_8c1bb9d0;
    int registered = 0;
    float dx, dz, dist;
    float speed;
    int prev, delta;
    int steerAngle;

    /* 0.174 and 0.966 are cos 80 and cos 15 degrees. */
    dx = bus->posX_0x2fc - v->posX_0x0f4;
    dz = bus->posZ_0x304 - v->posZ_0x0fc;
    dist = njSqrt(dx * dx + dz * dz);
    if (dist < 200.0f &&
        0.174f <= (dz * bus->moveDeltaZ_0x310 + dx * bus->moveDeltaX_0x308) / (bus->moveDeltaMagnitude_0x314 * dist)) {
        if (dist < 55.0f) {
            RenderQueueDraw2_8c022420(RENDER_LAYER_MAIN, drawAhead_8c027a88, (int)v, 0);
        } else {
            RenderQueueDraw2_8c022420(RENDER_LAYER_MAIN, drawAhead_8c027a88, (int)v, 1);
        }
        registered = 1;
    }

    dx = v->posX_0x0f4 - bus->mirrorWorldOffsetX_0x318;
    dz = v->posZ_0x0fc - bus->mirrorWorldOffsetZ_0x320;
    dist = njSqrt(dx * dx + dz * dz);
    if (dist < 50.0f &&
        0.966f < (dz * bus->mirrorDirZ_0x32c + dx * bus->mirrorDirX_0x324) / (bus->mirrorDist_0x330 * dist)) {
        if (dist < 28.0f) {
            if (dist > 15.0f) {
                v->mirror_0x268 = 1;
            }
            RenderQueueDraw2_8c022420(RENDER_LAYER_MIRROR, drawMirror_8c027bac, (int)v, 0);
        } else {
            RenderQueueDraw2_8c022420(RENDER_LAYER_MIRROR, drawMirror_8c027bac, (int)v, 1);
        }
        registered = 1;
    }

    /* An entity on the polygon tracker re-aligns every frame. */
    if (v->groundProbeFn_0x2c8 == GroundProbeTrackPolygonAtHeight_8c021290) {
        registered = 1;
        e->groundAligned_0x494 = 0;
    }

    /* An undrawn entity near the bus keeps its physics. */
    if (registered || e->busDistance_0x490 < 85.333336f) {
        speed = v->speed_0x27c;
        v->distanceTraveled_0x070 -= (int)(speed * WHEEL_TURNS_PER_UNIT);

        steerAngle = v->targetHeading_0x254 - v->heading_0x250;
        v->steering_0x258 = steerAngle;
        v->steerAngle_0x074 = steerAngle;

        delta = (int)-((float)steerAngle * speed * ROLL_PER_STEER);
        prev = v->rollAngle_0x07c;
        delta -= prev;
        if (delta < 0) {
            if (delta < -ROLL_STEP_MAX) {
                delta = -ROLL_STEP_MAX;
            }
            delta += prev;
            if (delta < -ROLL_MAX) {
                delta = -ROLL_MAX;
            }
        } else {
            if (delta > ROLL_STEP_MAX) {
                delta = ROLL_STEP_MAX;
            }
            delta += prev;
            if (delta > ROLL_MAX) {
                delta = ROLL_MAX;
            }
        }
        v->rollAngle_0x07c = delta;

        delta = (int)(accel * PITCH_PER_ACCEL);
        prev = v->pitchAngle_0x078;
        delta -= prev;
        if (delta < 0) {
            if (delta < -PITCH_STEP_MAX) {
                delta = -PITCH_STEP_MAX;
            }
            delta += prev;
            if (delta < -PITCH_MAX) {
                delta = -PITCH_MAX;
            }
        } else {
            if (delta > PITCH_STEP_MAX) {
                delta = PITCH_STEP_MAX;
            }
            delta += prev;
            if (delta > PITCH_MAX) {
                delta = PITCH_MAX;
            }
        }
        v->pitchAngle_0x078 = delta;

        if (e->groundAligned_0x494 == 0 || v->speed_0x27c != 0.0f) {
            /* An entity being pushed out of a collision is probed against the
             * bus grid instead of its own. */
            if (v->driveState_0x2b4 != 1) {
                v->groundProbeFn_0x2c8(&v->ground0_0x190, v->probe2_0x118.x,
                                 v->probe2_0x118.y, v->probe2_0x118.z);
                v->groundProbeFn_0x2c8(&v->ground1_0x1a0, v->probe3_0x124.x,
                                 v->probe3_0x124.y, v->probe3_0x124.z);
                v->groundProbeFn_0x2c8(&v->ground2_0x1b0, v->probe0_0x100.x,
                                 v->probe0_0x100.y, v->probe0_0x100.z);
                GroundProbeInterpolateHeight_8c020f7e(&v->ground0_0x190, (float *)&v->probe2_0x118);
                GroundProbeInterpolateHeight_8c020f7e(&v->ground1_0x1a0, (float *)&v->probe3_0x124);
                v->posY_0x0f8 = (v->probe2_0x118.y + v->probe3_0x124.y) / 2.0f;
                GroundProbeInterpolateHeight_8c020f7e(&v->ground2_0x1b0, (float *)&v->probe0_0x100);
            } else {
                var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariBus_0x04;
                v->groundProbeFn_0x2c8(&v->ground0_0x190, v->probe2_0x118.x,
                                 v->probe2_0x118.y, v->probe2_0x118.z);
                v->groundProbeFn_0x2c8(&v->ground1_0x1a0, v->probe3_0x124.x,
                                 v->probe3_0x124.y, v->probe3_0x124.z);
                v->groundProbeFn_0x2c8(&v->ground2_0x1b0, v->probe0_0x100.x,
                                 v->probe0_0x100.y, v->probe0_0x100.z);
                GroundProbeInterpolateHeight_8c020f7e(&v->ground0_0x190, (float *)&v->probe2_0x118);
                GroundProbeInterpolateHeight_8c020f7e(&v->ground1_0x1a0, (float *)&v->probe3_0x124);
                v->posY_0x0f8 = (v->probe2_0x118.y + v->probe3_0x124.y) / 2.0f;
                GroundProbeInterpolateHeight_8c020f7e(&v->ground2_0x1b0, (float *)&v->probe0_0x100);
                var_activeGroundGrid_8c2264d4 = var_currentCourse_8c1bb868.atariCpu_0x18;
            }

            VehicleModelPlace_8c020594(&v->worldMatrix_0x084, (BusState *)v);
            e->groundAligned_0x494 = 1;
            return;
        }
    }

    e->groundAligned_0x494 = 0;
}


void BusDrawFadeLights_8c028022(BusState *bus)
{
    bus->base.blinker_0x080 |= 0x18;

    switch (bus->base.lightFadeState_0x2d8) {
    case 0: /* dark, waiting for the gate */
        if (bus->base.lightFadeTrigger_0x2dc != 0) {
            bus->base.lightFadeState_0x2d8 = 1;
        }
        break;

    case 1: /* fading up */
        bus->base.simpleLightIntensity_0x0c4[0] += var_nightLightIntensityStep_8c1bbda0[0];
        if (bus->base.simpleLightIntensity_0x0c4[0] < var_nightLightIntensityOn_8c1bbdb0[0]) {
            bus->base.simpleLightIntensity_0x0c4[1] += var_nightLightIntensityStep_8c1bbda0[1];
            bus->base.simpleLightColor_0x0cc[0] += var_nightLightColorStep_8c1bbdb8[0];
            bus->base.simpleLightColor_0x0cc[1] += var_nightLightColorStep_8c1bbdb8[1];
            bus->base.simpleLightColor_0x0cc[2] += var_nightLightColorStep_8c1bbdb8[2];
        } else {
            bus->base.simpleLightIntensity_0x0c4[0] = var_nightLightIntensityOn_8c1bbdb0[0];
            bus->base.simpleLightIntensity_0x0c4[1] = var_nightLightIntensityOn_8c1bbdb0[1];
            bus->base.simpleLightColor_0x0cc[0] = var_nightLightColorOn_8c1bbdd0[0];
            bus->base.simpleLightColor_0x0cc[1] = var_nightLightColorOn_8c1bbdd0[1];
            bus->base.simpleLightColor_0x0cc[2] = var_nightLightColorOn_8c1bbdd0[2];
            bus->base.lightFadeState_0x2d8 = 2;
        }
        break;

    case 2: /* lit, waiting for the gate to drop */
        if (bus->base.lightFadeTrigger_0x2dc == 0) {
            bus->base.lightFadeState_0x2d8 = 3;
        }
        break;

    case 3: /* fading down */
        bus->base.simpleLightIntensity_0x0c4[0] -= var_nightLightIntensityStep_8c1bbda0[0];
        if (bus->base.simpleLightIntensity_0x0c4[0] > var_nightLightIntensityOff_8c1bbda8[0]) {
            bus->base.simpleLightIntensity_0x0c4[1] -= var_nightLightIntensityStep_8c1bbda0[1];
            bus->base.simpleLightColor_0x0cc[0] -= var_nightLightColorStep_8c1bbdb8[0];
            bus->base.simpleLightColor_0x0cc[1] -= var_nightLightColorStep_8c1bbdb8[1];
            bus->base.simpleLightColor_0x0cc[2] -= var_nightLightColorStep_8c1bbdb8[2];
        } else {
            bus->base.simpleLightIntensity_0x0c4[0] = var_nightLightIntensityOff_8c1bbda8[0];
            bus->base.simpleLightIntensity_0x0c4[1] = var_nightLightIntensityOff_8c1bbda8[1];
            bus->base.simpleLightColor_0x0cc[0] = var_nightLightColorOff_8c1bbdc4[0];
            bus->base.simpleLightColor_0x0cc[1] = var_nightLightColorOff_8c1bbdc4[1];
            bus->base.simpleLightColor_0x0cc[2] = var_nightLightColorOff_8c1bbdc4[2];
            bus->base.lightFadeState_0x2d8 = 0;
        }
        break;
    }
}

void BusDrawSignal_8c0281ac(int objArg, int matrixArg)
{
    TrafficSignal *obj = (TrafficSignal *)objArg;
    NJS_MATRIX *matrix = (NJS_MATRIX *)matrixArg;

    switch (obj->frame_0x0c) {
    case 1:
        obj->lamps_0x10[0]->evalflags = EVAL_SHOWN;
        obj->lamps_0x10[1]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[2]->evalflags = EVAL_HIDDEN;
        break;
    case 2:
        obj->lamps_0x10[0]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[1]->evalflags = EVAL_SHOWN;
        obj->lamps_0x10[2]->evalflags = EVAL_HIDDEN;
        break;
    case 0:
        obj->lamps_0x10[0]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[1]->evalflags = EVAL_HIDDEN;
        obj->lamps_0x10[2]->evalflags = EVAL_SHOWN;
        break;
    }

    njMultiMatrix(0, matrix);
    njSetTexture(obj->tlist_0xb4);
    njCnkSimpleDrawObject((NJS_CNK_OBJECT *)obj->model_0xb8);
}

void BusDrawSignalAttachment_8c028206(int objArg, int matrixArg)
{
    TrafficSignal *obj = (TrafficSignal *)objArg;
    NJS_MATRIX *matrix = (NJS_MATRIX *)matrixArg;

    if (obj->drawA_0xc8 != 0) {
        obj->lamps_0x10[0]->evalflags &= ~NJD_EVAL_HIDE;
    } else {
        obj->lamps_0x10[0]->evalflags |= NJD_EVAL_HIDE;
    }

    njMultiMatrix(0, matrix);
    njSetTexture(obj->tlist_0xb4);
    njCnkSimpleDrawObject((NJS_CNK_OBJECT *)obj->model_0xb8);
}
