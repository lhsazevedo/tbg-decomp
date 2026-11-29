/* Bus stops: which segments have one, the passengers waiting at them, and the
 * arrival/departure state machine. */
#ifndef _02C884_STOP_H
#define _02C884_STOP_H

#include "013ae8_route.h" /* CourseSegment */
#include "026710_traffic.h" /* PathRecord */
#include "version.h"

void StopUninstallGroup_8c02ca96(void);

/* Per-run: decides which segments get a stop, primes the first one and
 * resets driver points and the run clock. */
void StopSetup_8c02caba(void);

/* Makes the next stop's segment current and finds the stop after it. */
void StopAdvance_8c02ccc6(void);

#if NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F
/* StopAdvance's headings through atan2f; nothing calls it. */
void FUN_8c044618(void);
#endif

CourseSegment *StopGetSegment_8c02cd6a(int segmentIndex);

/* The first record of the segment's stop line in lineBus_0x08: where the bus
 * pulls up. */
PathRecord *StopGetArea_8c02cd7a(int segmentIndex);

#if NAOMI_CHANGE_RELINE_BUS
/* From CurrentCourse.relineBus_0x50; 99 is the first stop's area. */
PathRecord *StopGetRelineArea_8c0446de(int relinePoint);
#endif

#if NAOMI_CHANGE_ATTRACT_GUIDE
/* NAOMI's attract draws the marker too. */
void drawStopMarker_8c02cd92(int arg0);
#endif

/* Steps RunState.stopPhase_0x20 once per frame. */
void StopUpdateArrival_8c02ce48(void);

extern int var_segmentHasStop_8c2286a4[24];

/* Segment the run starts from: 0, or a debug menu entry's to start partway. */
extern int var_startStopIndex_8c228704;

extern int var_currentSegment_8c228708;

extern int var_prevStopSegment_8c22870c;
extern int var_nextStopSegment_8c228710;

/* Sign-extended from 16 bits. */
extern int var_nextStopHeading_8c228714;

/* The passenger in each bus seat, as their stop-candidate entry; -1 = empty.
 * Indexes init_seatPositions_8c04c3e4. */
extern int var_seats_8c228718[31];

extern int var_waitingPassengerCount_8c228794;

typedef struct {
    /* An entry of CourseSegment.stopCandidates_0x08: {pedestrian type,
     * destination segment} bytes. */
    void *spot_0x00;
    NJS_POINT3 pos_0x04;
    float index_0x10;
} WaitingPassengerSlot;
extern WaitingPassengerSlot var_waitingPassengers_8c228798[16];

/* Shared by every passenger draw; p and tlist are set per draw. */
extern NJS_SPRITE var_passengerSprite_8c2288d8;

/* -1 when not allocated. */
extern void* var_stopTaskGroup_8c2288f8;

#endif // _02C884_STOP_H
