#include "shinobi.h"

#ifndef _02D19C_PASSENGER_H_
#define _02D19C_PASSENGER_H_

/* Passenger waypoints, bus-local except boardSpot1 and exitSpot3 (outside
 * the bus, in world space). Passengers jump from one to the next on the frame
 * var_passengersFadedOut_8c22895c is set.
 *
 * Named by sequence, not place: Ome fills them in reverse, swapping doors.
 * (0.15, 0.68, 0.27) is the fare box by the driver -- boardSpot2 on
 * flat-fare Shinjuku/Wangan, exitSpot2 on distance-fare Ome -- which is why
 * the voice lines play on boarding off Ome and on exiting on Ome. */
extern NJS_POINT3 var_boardSpot2_8c228910;
extern NJS_POINT3 var_boardSpot3_8c22891c;
extern NJS_POINT3 var_boardSpot1_8c228928;
extern NJS_POINT3 var_exitSpot1_8c228934;
extern NJS_POINT3 var_exitSpot2_8c228940;
extern NJS_POINT3 var_exitSpot3_8c22894c;
extern int var_passengerActed_8c228958;

/* Set for the one frame the passenger fade is fully out. */
extern int var_passengersFadedOut_8c22895c;

/* Color of the in-bus passengers; the alpha fades at 1/15 per frame. */
extern NJS_ARGB var_passengerFadeColor_8c228960;

/* Starts the stop scene, with a task per boarding and seated passenger. */
void PassengerStopSceneInit_8c02d968(void);

#endif /* _02D19C_PASSENGER_H_ */
