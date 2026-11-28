/* 8c0129cc */
#ifndef _GAME_H
#define _GAME_H

#include <njdef.h>
#include "014a9c_tasks.h"
#include "version.h"

#define TEX_NUM 3072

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
#endif

#if NAOMI_CHANGE_ARCADE_VIEW_BUTTON || NAOMI_CHANGE_ARCADE_BUS_CONTROLS
/* NAOMI's own switch query: `mask` of the held (0) or pressed (1) switches. */
int FUN_8c024c7e(int edge, int mask);
#endif

extern NJS_TEXMEMLIST var_tex_8c157af8[TEX_NUM];

extern NJS_TEXLIST init_renderTexlist_8c03bf44;

void GameSoftResetTask_8c012f44();
/* Runs at course entry and at every segment boundary. */
void GameEnterDrive_8c01306e(void);
/* Starts a run on the course staged in var_replayMenuCourseSel_8c1bc824
 * (debug menu, demos, replays). */
void GameStartSelectedCourse_8c01328c();
/* Drive mode comes from saved progress. */
void GameStartCourse_8c013310(int courseId);
void GameInit_8c0134ec();
int GameMain_8c01392e(void);
void GameExit_8c0139d4(void);

#endif // _GAME_H
