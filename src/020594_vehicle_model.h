/* 8c020594 */
#ifndef _020594_VEHICLE_MODEL_H
#define _020594_VEHICLE_MODEL_H

#include <shinobi.h>

#include "026710_traffic.h" /* Vehicle */

/* Pitch from the forward ground probe, roll from the lateral pair;
 * width_0x23c and height_0x244 are their spacings. Also caches the pitch for
 * the camera. */
void VehicleModelPlace_8c020594(NJS_MATRIX *matrix, Vehicle *v);

#endif // _020594_VEHICLE_MODEL_H
