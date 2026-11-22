/* 8c02786c */
#ifndef _02786C_BUS_DRAW_H
#define _02786C_BUS_DRAW_H

#include "026710_traffic.h" /* VehicleParts, Vehicle, TrafficEntry */

void BusDrawBindVehicleParts_8c02786c(VehicleParts *parts, Uint32 typeCode);

/* Poses a vehicle's model nodes from its state: wheels, body lean and lamps.
 * Only drives the extra nodes BusDrawBindVehicleParts_8c02786c bound for its type. */
void BusDrawUpdateModels_8c027958(Vehicle *v);

/* Run each frame at night. Forces the two running-light bits on and
 * crossfades the simple light over 20 frames; lightFadeTrigger_0x2dc, an
 * attribute of the CPU-grid polygon under the vehicle, picks the direction. */
void BusDrawFadeLights_8c028022(Vehicle *v);

/* accel is a moving vehicle's 4-frame speed-delta sum, 0 for a parked one.
 * Queues the vehicle's forward and mirror draws, then advances its wheels and
 * lean and re-aligns it to the ground. */
void BusDrawPlaceEntity_8c027c3c(TrafficEntry *entity, float accel);

#endif // _02786C_BUS_DRAW_H
