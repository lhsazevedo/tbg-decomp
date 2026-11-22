/* @unit Geom */
#include <shinobi.h>

#include "02081c_geom.h"

/* ====================
 * Functions
 * ====================
 */

float GeomDistanceXZ_8c02081c(NJS_POINT3 *a, PointXZ *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return njSqrt(dx * dx + dz * dz);
}

Bool GeomQuadOverlap_8c020842(NJS_POINT3 *a, NJS_POINT3 *b)
{
    Sint32 i, j;
    NJS_POINT3 *pa;
    NJS_POINT3 *pb;
    Float x, z;
    Float dx, dz;
    Float prevDx, prevDz;

    if (a->y - b->y > 5.0f) {
        return FALSE;
    }

    for (i = 0, pa = a; i < 4; i++, pa++) {
        x = pa->x;
        z = pa->z;
        dx = b[3].x - x;
        dz = b[3].z - z;

        for (j = 0, pb = b; j < 4; j++, pb++) {
            prevDx = dx;
            prevDz = dz;
            dx = pb->x - x;
            dz = pb->z - z;

            prevDz *= dx;
            prevDx *= dz;
            prevDz = prevDx - prevDz;
            if (0.0f > prevDz) {
                break;
            }
        }

        if (j == 4) {
            return TRUE;
        }
    }

    for (i = 0, pa = b; i < 4; i++, pa++) {
        x = pa->x;
        z = pa->z;
        dx = a[3].x - x;
        dz = a[3].z - z;

        for (j = 0, pb = a; j < 4; j++, pb++) {
            prevDx = dx;
            prevDz = dz;
            dx = pb->x - x;
            dz = pb->z - z;

            prevDz *= dx;
            prevDx *= dz;
            prevDz = prevDx - prevDz;
            if (0.0f > prevDz) {
                break;
            }
        }

        if (j == 4) {
            return TRUE;
        }
    }

    return FALSE;
}
