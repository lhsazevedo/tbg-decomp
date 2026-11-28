/* 8c01594c: the attract loop's demo playback */
#ifndef _01594C_ATTRACT_H
#define _01594C_ATTRACT_H

#include "version.h"

void AttractStart_8c0159ac();

#if NAOMI_CHANGE_DEMO_BUS_CAMERA
/* NAOMI's own; 1 gives the demo the bus camera. */
extern int var_8c1d9094;
#endif

#endif /* _01594C_ATTRACT_H */
