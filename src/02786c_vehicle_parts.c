/* @unit VehicleParts */

#include <shinobi.h>

#include "02786c_vehicle_parts.h"
#include "026710_traffic.h" /* Vehicle */

/* ====================
 * Functions
 * ====================
 */

void VehiclePartsBind_8c02786c(Vehicle *v, Uint32 typeCode)
{
    NJS_OBJECT *node;

    v->typeCode_0x000 = typeCode;

    v->bodyNode_0x018 = v->modelLarge_0x00c->child;
    v->bodyNode_0x018->evalflags &= ~NJD_EVAL_UNIT_ANG;

    v->frontWheelA_0x01c = v->bodyNode_0x018->sibling;
    v->frontWheelA_0x01c->evalflags &= ~NJD_EVAL_UNIT_ANG;

    v->frontWheelB_0x020 = v->frontWheelA_0x01c->sibling;
    v->frontWheelB_0x020->evalflags &= ~NJD_EVAL_UNIT_ANG;

    v->rearWheelA_0x024 = v->frontWheelB_0x020->sibling;
    v->rearWheelA_0x024->evalflags &= ~NJD_EVAL_UNIT_ANG;

    if (typeCode == 0x14 || typeCode == 0x16 || typeCode == 0x0e || typeCode == 0x10) {
        v->rearWheelB_0x028 = v->rearWheelA_0x024->sibling;
        v->rearWheelB_0x028->evalflags &= ~NJD_EVAL_UNIT_ANG;
    }

    node = v->modelLarge_0x00c->child->child;
    v->blinkerLights_0x02c[0] = node;

    node = node->sibling;
    v->blinkerLights_0x02c[1] = node;

    node = node->sibling;
    v->blinkerLights_0x02c[2] = node;

    node = node->sibling;
    v->blinkerLights_0x02c[3] = node;

    node = node->sibling;
    v->blinkerLights_0x02c[4] = node;

    if (typeCode == 0x1a) {
        v->bodyNight0_0x058 = node->child;
        v->bodyNight1_0x05c = node->child->sibling;
        v->bodyNight2_0x060 = node->child->sibling->sibling;
    }

    node = node->sibling;
    if (node != NULL) {
        if (typeCode == 0x1c || typeCode == 0x1e) {
            v->turnLampA_0x040 = node;
        }

        node = node->sibling;
        if (node != NULL) {
            if (typeCode == 0x1a) {
                v->turnLampC_0x048 = node;
            }

            if (typeCode == 0x14 || typeCode == 0x16) {
                v->turnLampB_0x044 = node;
            }

            if (typeCode == 0x1a) {
                node = node->sibling->child;
                v->bodyDay0_0x04c = node;

                node = node->sibling;
                v->bodyDay1_0x050 = node;

                node = node->sibling;
                v->bodyDay2_0x054 = node;
            }
        }
    }
}
