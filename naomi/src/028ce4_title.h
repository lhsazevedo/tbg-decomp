/* 8c028ce4: NAOMI's arcade front end, which replaces DC's title (015ab8):
 * export warning, free play, name entry, course map and select, practice,
 * the title and menu screens, and the rankings. */
#ifndef _028CE4_TITLE_H
#define _028CE4_TITLE_H

#include <shinobi.h>
#include "menu_state.h"

/* ====================
 * Variables
 * ====================
 */

/* The start switch went down on the attract demo's loading screen. */
extern int var_loadingStarted_8c1d90a4;
/* Also in 015ab8_title.h; here for its place in B, which SHC lays out by
 * first declaration. */
extern MenuState var_menuState_8c1bc7a8;
/* Start took a game, at the title or in the attract; TitleStart_8c015fd6
 * clears it. */
extern Uint32 var_gameStarted_8c1d9128;

/* ====================
 * Functions
 * ====================
 */

/* Every course starts over from its first object layout. */
void TitleResetCourseVariants_8c02a2ce(void);
/* kind: 0 before a run, 1 after one that ended partway (results' run-end
 * screen), 2 after an arcade run's last stop (grading). */
void TitleShowStopMap_8c02ad5c(int kind);
/* After the cabinet's motor setup; the course chosen goes on to its stop map. */
void TitleShowCourseSelect_8c02b7ba(void);
/* The cart's file 15, a texture for TitleDrawPrompt_8c02b8d4. */
void TitleLoadPromptTexture_8c02b8a4(void);
/* INSERT COIN or PRESS START, blinking, with the start lamp. layout: 0-2, by
 * screen. */
void TitleDrawPrompt_8c02b8d4(int layout);
/* layout: 0-1, by screen. */
void TitleDrawCredits_8c02baec(int layout);
/* The prompt and credits, or FreePlay. */
void TitleDrawCoinStatus_8c02bcdc(int layout);
/* Also in 015ab8_title.h. direct: skip the warning and logos, straight into
 * the title. */
void TitleStart_8c015fd6(Bool direct);

#endif /* _028CE4_TITLE_H */
