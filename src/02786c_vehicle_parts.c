/* @unit VehicleParts */

#include <shinobi.h>

#include "02786c_vehicle_parts.h"
#include "026710_traffic.h" /* VehicleParts */

/* ====================
 * Functions
 * ====================
 */

void VehiclePartsBind_8c02786c(VehicleParts *parts, Uint32 typeCode)
{
    NJS_OBJECT *node;

    parts->typeCode_0x000 = typeCode;

    parts->bodyNode_0x018 = parts->modelLarge_0x00c->child;
    parts->bodyNode_0x018->evalflags &= ~NJD_EVAL_UNIT_ANG;

    parts->frontWheelA_0x01c = parts->bodyNode_0x018->sibling;
    parts->frontWheelA_0x01c->evalflags &= ~NJD_EVAL_UNIT_ANG;

    parts->frontWheelB_0x020 = parts->frontWheelA_0x01c->sibling;
    parts->frontWheelB_0x020->evalflags &= ~NJD_EVAL_UNIT_ANG;

    parts->rearWheelA_0x024 = parts->frontWheelB_0x020->sibling;
    parts->rearWheelA_0x024->evalflags &= ~NJD_EVAL_UNIT_ANG;

    if (typeCode == 0x14 || typeCode == 0x16 || typeCode == 0x0e || typeCode == 0x10) {
        parts->rearWheelB_0x028 = parts->rearWheelA_0x024->sibling;
        parts->rearWheelB_0x028->evalflags &= ~NJD_EVAL_UNIT_ANG;
    }

    node = parts->modelLarge_0x00c->child->child;
    parts->blinkerLights_0x02c[0] = node;

    node = node->sibling;
    parts->blinkerLights_0x02c[1] = node;

    node = node->sibling;
    parts->blinkerLights_0x02c[2] = node;

    node = node->sibling;
    parts->blinkerLights_0x02c[3] = node;

    node = node->sibling;
    parts->blinkerLights_0x02c[4] = node;

    if (typeCode == 0x1a) {
        parts->bodyNight0_0x058 = node->child;
        parts->bodyNight1_0x05c = node->child->sibling;
        parts->bodyNight2_0x060 = node->child->sibling->sibling;
    }

    node = node->sibling;
    if (node != NULL) {
        if (typeCode == 0x1c || typeCode == 0x1e) {
            parts->turnLampA_0x040 = node;
        }

        node = node->sibling;
        if (node != NULL) {
            if (typeCode == 0x1a) {
                parts->turnLampC_0x048 = node;
            }

            if (typeCode == 0x14 || typeCode == 0x16) {
                parts->turnLampB_0x044 = node;
            }

            if (typeCode == 0x1a) {
                node = node->sibling->child;
                parts->bodyDay0_0x04c = node;

                node = node->sibling;
                parts->bodyDay1_0x050 = node;

                node = node->sibling;
                parts->bodyDay2_0x054 = node;
            }
        }
    }
}
