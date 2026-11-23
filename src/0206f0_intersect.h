#ifndef _0206F0_INTERSECT_H
#define _0206F0_INTERSECT_H

#include <shinobi.h>

/* Returns 1 and writes the hit to out, else 0. Original bug, kept: when
 * neither segment is vertical, y is taken from the stale out->x rather than
 * the solved x. */
int IntersectSegments_8c0206f0(NJS_POINT2 *a0, NJS_POINT2 *a1, NJS_POINT2 *b0, NJS_POINT2 *b1, NJS_POINT2 *out);

#endif // _0206F0_INTERSECT_H
