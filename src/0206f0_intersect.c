/* @unit Intersect */

#include <shinobi.h>

#include "0206f0_intersect.h"

/* ====================
 * Functions
 * ====================
 */

int IntersectSegments_8c0206f0(NJS_POINT2 *a0, NJS_POINT2 *a1, NJS_POINT2 *b0, NJS_POINT2 *b1, NJS_POINT2 *out)
{
    float dxa, dxb;
    float ma, ba, mb, bb;
    float denom;
    float x, y;

    dxa = a1->x - a0->x;
    if (dxa != 0.0f) {
        ma = (a1->y - a0->y) / dxa;
        ba = a0->y - ma * a0->x;
        dxb = b1->x - b0->x;
        if (dxb != 0.0f) {
            mb = (b1->y - b0->y) / dxb;
            denom = mb - ma;
            bb = b0->y - mb * b0->x;
            if (denom == 0.0f) {
                return 0; /* parallel, neither segment vertical */
            }
            x = (ba - bb) / denom;

            /* Original bug: stale out->x, not x. */
            y = out->x * ma + ba;
        } else {
            /* segment b is vertical */
            x = b0->x;
            y = x * ma + ba;
        }
    } else {
        /* segment a is vertical */
        dxb = b1->x - b0->x;
        if (dxb == 0.0f) {
            return 0; /* both vertical */
        }
        mb = (b1->y - b0->y) / dxb;
        bb = b0->y - mb * b0->x;
        x = a0->x;
        y = x * mb + bb;
    }

    if (a0->x <= a1->x) {
        if (a0->x > x) return 0;
        if (x > a1->x) return 0;
    } else {
        if (x > a0->x) return 0;
        if (a1->x > x) return 0;
    }

    if (b0->x <= b1->x) {
        if (b0->x > x) return 0;
        if (x > b1->x) return 0;
    } else {
        if (x > b0->x) return 0;
        if (b1->x > x) return 0;
    }

    out->x = x;
    out->y = y;
    return 1;
}
