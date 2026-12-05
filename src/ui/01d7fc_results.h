/* 8c01d7fc */
#ifndef _RESULTS_H
#define _RESULTS_H

#include "version.h"

void ResultsShowPassedRun_8c01e0b4(void);
void ResultsShowFailedRun_8c01e24e(void);

#ifdef NAOMI_ADD_ARCADE_RUN_END_SCREEN
/* NAOMI's own: a sprite held for 60 frames, then back to the title. No
 * prototype: grading's runPhaseTask passes it a 0 that it ignores. */
void ResultsShowRunEndScreen_8c034580();
#endif

#endif // _RESULTS_H
