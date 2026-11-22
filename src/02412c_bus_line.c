/* @unit BusLine */
#include <shinobi.h>
#include <math.h> /* acosf */

#include "includes.h" /* TWO_PI */
#include "1ba1c8_globals.h"
#include "023938_bus_drive.h" /* LineBusSegment, LineBusNode */
#include "02412c_bus_line.h"
#include "023310_bus_init.h"

/* ====================
 * Functions
 * ====================
 */

int BusLineAdvance_8c02412c(void)
{
    PathRecord *point = var_busState_8c1bb9d0.base.pathRecord_0x2b8;
    float remaining = var_busState_8c1bb9d0.base.recordDistance_0x2bc;
    float targetX, targetZ;
    float dx, dz, dist;
    int angleUnitsInt;

    for (;;) {
        if (point->length_0x00 > remaining) {
            break;
        }

        remaining -= point->length_0x00;
        point++;

        if (point->length_0x00 == 0.0f) {
            Uint16 nextIdx;

            nextIdx = var_busState_8c1bb9d0.currentLineNodeIdx_0x33c;

            /* At a junction, the turn signal picks the branch. */
            if (var_lineNodes_8c227d88[nextIdx].altNext_0x04[1] != LINE_NODE_NONE && var_busState_8c1bb9d0.base.signalSide_0x25c == 1) {
                nextIdx = var_lineNodes_8c227d88[nextIdx].altNext_0x04[1];
            } else if (var_lineNodes_8c227d88[nextIdx].altNext_0x04[2] != LINE_NODE_NONE && var_busState_8c1bb9d0.base.signalSide_0x25c == 2) {
                nextIdx = var_lineNodes_8c227d88[nextIdx].altNext_0x04[2];
            } else {
                nextIdx = var_lineNodes_8c227d88[nextIdx].altNext_0x04[0];
            }

            var_busState_8c1bb9d0.currentLineNodeIdx_0x33c = nextIdx;
            var_busState_8c1bb9d0.base.blockDistance_0x2c0 = remaining;
            point = var_lineSegments_8c227d84[nextIdx].points_0x00;
        }
    }

    var_busState_8c1bb9d0.base.pathRecord_0x2b8 = point;
    var_busState_8c1bb9d0.base.recordDistance_0x2bc = remaining;

    targetX = var_busState_8c1bb9d0.base.pathPointX_0x0ec = point->x_0x04 + remaining * point->dirX_0x0c;
    targetZ = var_busState_8c1bb9d0.base.pathPointZ_0x0f0 = point->z_0x08 + remaining * point->dirZ_0x10;

    dx = var_busState_8c1bb9d0.base.posX_0x0f4 - targetX;
    dz = var_busState_8c1bb9d0.base.posZ_0x0fc - targetZ;
    dist = njSqrt(dx * dx + dz * dz);
    dx /= dist;
    dz /= dist;

    var_busState_8c1bb9d0.base.posX_0x0f4 = targetX + var_busState_8c1bb9d0.base.pathOffset_0x2c4 * dx;
    var_busState_8c1bb9d0.base.posZ_0x0fc = targetZ + var_busState_8c1bb9d0.base.pathOffset_0x2c4 * dz;

    angleUnitsInt = acosf(dz) * 65536.0f / TWO_PI;
    if (dx <= 0.0f) {
        angleUnitsInt = -angleUnitsInt;
    }

    var_busState_8c1bb9d0.base.targetHeading_0x254 = angleUnitsInt;

    return 1;
}
