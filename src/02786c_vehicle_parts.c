/* @unit VehicleParts */

#include <shinobi.h>

#include "02786c_vehicle_parts.h"
#include "026710_traffic.h" /* TrafficEntry */

/* ====================
 * Functions
 * ====================
 */

void VehiclePartsBind_8c02786c(TrafficEntry *entry, Uint32 typeCode)
{
    NJS_OBJECT *node;

    entry->base.typeCode_0x000 = typeCode;

    entry->base.bodyNode_0x018 = entry->base.modelLarge_0x00c->child;
    entry->base.bodyNode_0x018->evalflags &= ~NJD_EVAL_UNIT_ANG;

    entry->base.frontWheelA_0x01c = entry->base.bodyNode_0x018->sibling;
    entry->base.frontWheelA_0x01c->evalflags &= ~NJD_EVAL_UNIT_ANG;

    entry->base.frontWheelB_0x020 = entry->base.frontWheelA_0x01c->sibling;
    entry->base.frontWheelB_0x020->evalflags &= ~NJD_EVAL_UNIT_ANG;

    entry->base.rearWheelA_0x024 = entry->base.frontWheelB_0x020->sibling;
    entry->base.rearWheelA_0x024->evalflags &= ~NJD_EVAL_UNIT_ANG;

    if (typeCode == 0x14 || typeCode == 0x16 || typeCode == 0x0e || typeCode == 0x10) {
        entry->base.rearWheelB_0x028 = entry->base.rearWheelA_0x024->sibling;
        entry->base.rearWheelB_0x028->evalflags &= ~NJD_EVAL_UNIT_ANG;
    }

    node = entry->base.modelLarge_0x00c->child->child;
    entry->base.blinkerLights_0x02c[0] = node;

    node = node->sibling;
    entry->base.blinkerLights_0x02c[1] = node;

    node = node->sibling;
    entry->base.blinkerLights_0x02c[2] = node;

    node = node->sibling;
    entry->base.blinkerLights_0x02c[3] = node;

    node = node->sibling;
    entry->base.blinkerLights_0x02c[4] = node;

    if (typeCode == 0x1a) {
        entry->base.bodyNight0_0x058 = node->child;
        entry->base.bodyNight1_0x05c = node->child->sibling;
        entry->base.bodyNight2_0x060 = node->child->sibling->sibling;
    }

    node = node->sibling;
    if (node != NULL) {
        if (typeCode == 0x1c || typeCode == 0x1e) {
            entry->base.turnLampA_0x040 = node;
        }

        node = node->sibling;
        if (node != NULL) {
            if (typeCode == 0x1a) {
                entry->base.turnLampC_0x048 = node;
            }

            if (typeCode == 0x14 || typeCode == 0x16) {
                entry->base.turnLampB_0x044 = node;
            }

            if (typeCode == 0x1a) {
                node = node->sibling->child;
                entry->base.bodyDay0_0x04c = node;

                node = node->sibling;
                entry->base.bodyDay1_0x050 = node;

                node = node->sibling;
                entry->base.bodyDay2_0x054 = node;
            }
        }
    }
}
