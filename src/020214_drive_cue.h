#ifndef _020214_DRIVE_CUE_H
#define _020214_DRIVE_CUE_H

#include "version.h"

typedef struct {
    int ambientChimeState_0x00;
    int ambientChimeTimer_0x04;
    int stopAnnounceState_0x08;
    int announceRequested_0x0c;
    int stopAnnounceTimer_0x10;
    int segmentChimeLatch_0x14;
    int trafficChimeArmed_0x18;
#if NAOMI_CHANGE_REVERSE_BEEP
    int reverseBeepOn_0x1c;
#endif
} DriveCueState;

extern DriveCueState var_driveCueState_8c2264b8;

void DriveCueInit_8c020528();

#if NAOMI_CHANGE_REVERSE_BEEP
/* bus_input's, on shifting out of and into reverse. */
void DriveCueStopReverseBeep_8c0370c8(void);
void DriveCueStartReverseBeep_8c0370e4(void);
#endif

#endif // _020214_DRIVE_CUE_H
