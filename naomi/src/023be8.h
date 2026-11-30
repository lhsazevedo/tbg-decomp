/* 8c023be8: a NAOMI-only unit (the arcade I/O: switches, axes, lamps,
   vibration, the motor board), decompiled in naomi/src/023be8.c; still asm in naomi/asm/023be8.src. */
#ifndef _023BE8_H
#define _023BE8_H

#include <shinobi.h>
#include "version.h"

#if NAOMI_CHANGE_GAME_VIB_PLAYER
/* NAOMI's own vibration pattern player: start a pattern, step it each frame,
   reset it. */
void FUN_8c0242f4(int pattern);
void FUN_8c024332(void);
void FUN_8c0243a2(void);
#endif

#if NAOMI_CHANGE_DATA_EMPTY_IN_GAME
extern char const_dataEmpty_8c04ef04[];
#endif

#if NAOMI_CHANGE_FORTY_FIVE_IN_GAME
extern char const_fortyFive_8c04ef10[];
#endif

#if NAOMI_CHANGE_MOTOR_STATUS
/* NAOMI's own motor board link: game's state machine, input's status checks. */
typedef struct {
    int field_0x00;
    int phase_0x04;
    Uint8 status_0x08;
    Uint8 field_0x09;
    Sint8 retries_0x0a;
} MotorLink;

extern Uint16 var_8c173d4e[4];
extern Uint16 var_8c173d56[4];
extern Uint8 var_8c174162;
extern MotorLink var_8c1742d8;

/* An operator setting byte; below 3 GameMain steps the motor link. */
Sint8 FUN_8c0249b2(void);
/* Runs the motor link's current phase. */
void FUN_8c023d34(void);
#endif

#if NAOMI_CHANGE_ARCADE_VIEW_BUTTON || NAOMI_CHANGE_ARCADE_BUS_CONTROLS || NAOMI_CHANGE_HUD_OVERLAY
/* NAOMI's own switch query: `mask` of the held (0) or pressed (1) switches. */
int FUN_8c024c7e(int edge, int mask);
#endif

#if NAOMI_CHANGE_ARCADE_BUS_CONTROLS
/* A cabinet axis's raw readings at rest and fully pressed. */
typedef struct {
    Uint8 max_0x00;
    Uint8 min_0x01;
    Uint8 field_0x02;
    Uint8 field_0x03;
} AxisRange;

/* NAOMI's own analog axes: 0 steering, 1 accelerator, 2 brake. */
AxisRange FUN_8c0249e4(int axis);
/* Past the axis's rest reading, rescaled. */
int FUN_8c024c26(int axis);
/* The steering axis, centred. */
int FUN_8c024c14(void);
#endif

#if NAOMI_CHANGE_ATTRACT_GUIDE
void FUN_8c02426a(void);
void FUN_8c024294(Uint32 arg);
void FUN_8c024514(void);
void FUN_8c024976(void);
#endif

#if NAOMI_CHANGE_HUD_OVERLAY
/* NAOMI's own cabinet lamps: mode 0 turns `bits` on, 1 keeps only `bits`. */
void FUN_8c024560(int bits, int mode);
#endif

#if NAOMI_CHANGE_HUD_OVERLAY || NAOMI_CHANGE_LOST_POINTS_TALLY || NAOMI_CHANGE_LATE_DRAIN || NAOMI_CHANGE_RELINE_BUS
/* Subtracts delta from a tally of its own (var_8c174350). */
void FUN_8c0246ea(int delta);
#endif

#if NAOMI_CHANGE_HUD_OVERLAY || NAOMI_CHANGE_LATE_DRAIN
/* The points a late drain takes. */
Sint16 FUN_8c0249ac(void);
#endif

#if NAOMI_CHANGE_ARCADE_COURSES
/* NAOMI's own operator settings (var_8c1742d0), returned by copy. */
typedef struct {
    /* index into CourseConfig.schedules_0x68 */
    int schedule_0x00;
    Sint8 field_0x04[4];
} OperatorSettings;

OperatorSettings FUN_8c0249be(void);
#endif

#if NAOMI_CHANGE_SEGMENT_REFUND_SETTING
/* The driver points a segment boundary refunds (OperatorSettings' byte 4). */
int FUN_8c0249b8(void);
#endif

#if NAOMI_CHANGE_ARCADE_MAC_FILES
/* Unpacks the entries registered with it (the course's mac files). */
void FUN_8c024012(void);
#endif

#if NAOMI_CHANGE_ARCADE_IO
/* NAOMI's own JVS I/O. GameInit starts it and, last, brings it up (board
   check, status clear, motor link reset); GameMain reads the switches (TEST
   leaves for the test mode), checks the board every 1800 frames and sends
   the outputs. */
void FUN_8c024e8e(void);
void FUN_8c024e4c(void);
void FUN_8c024dd4(void);
void FUN_8c023d52(void);
void FUN_8c0245a0(void);
#endif

#if NAOMI_CHANGE_COIN_CREDITS
/* Copies the credit state into var_8c1d8d20 and, unless free play, chimes on
   a coin or a service credit. */
void FUN_8c024ba0(void);
#endif

#endif /* _023BE8_H */
