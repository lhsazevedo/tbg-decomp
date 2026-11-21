/* @unit VehicleModel */
#include <shinobi.h>
#include "includes.h" /* TWO_PI, NM_STATIC */
#include "serial_debug.h"

#include "1ba1c8_globals.h"
#include "020594_vehicle_model.h"

/* ====================
 * Forward Declarations
 * ====================
 */

NM_STATIC Float unusedStepToward_8c020676(Float step, NJS_POINT3 *from, NJS_POINT3 *to,
                              NJS_POINT3 *out);

/* ====================
 * Functions
 * ====================
 */

void VehicleModelPlace_8c020594(NJS_MATRIX *matrix, BusState *bus)
{
    Float *m = *matrix;
    Float dy = bus->posHistory_0x100[0].y - bus->posY_0x0f8;
    Float width = bus->width_0x23c;
    Float dirZ = bus->headingDirZ_0x278;
    Float dirX = bus->headingDirX_0x274;
    Float dist = njSqrt(width * width + dy * dy);
    Float cosT = width / dist;
    Float sinT = dy / dist;
    Float angle;

    bus->pitchCos_0x270 = cosT;
    bus->pitchSin_0x26c = sinT;

    m[0] = dirZ;
    m[1] = 0.0f;
    m[2] = -dirX;
    m[3] = 0.0f;

    m[4] = -(dirX * sinT);
    m[5] = cosT;
    m[6] = -(dirZ * sinT);
    m[7] = 0.0f;

    m[8] = dirX * cosT;
    m[9] = sinT;
    m[10] = dirZ * cosT;
    m[11] = 0.0f;

    angle = atan2f(bus->posHistory_0x100[3].y - bus->posHistory_0x100[2].y,
                    bus->height_0x244);
    njRotateZ(matrix, (Sint32)(angle * 65536.0f / TWO_PI));

    m[12] = bus->posX_0x0f4;
    m[13] = bus->posY_0x0f8;
    m[14] = bus->posZ_0x0fc;
    m[15] = 1.0f;
}

/* Returns the from-to distance. */
NM_STATIC Float unusedStepToward_8c020676(Float step, NJS_POINT3 *from, NJS_POINT3 *to,
                              NJS_POINT3 *out)
{
    Float dist = njDistanceP2P(from, to);
    Float scale = dist / step;

    out->x = (to->x - from->x) / scale;
    out->y = (to->y - from->y) / scale;
    out->z = (to->z - from->z) / scale;

    return dist;
}
