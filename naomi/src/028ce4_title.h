/* 8c028ce4: NAOMI's arcade front end, which replaces DC's title (015ab8):
 * export warning, free play, name entry, course map and select, practice,
 * the title and menu screens, and the rankings. */
#ifndef _028CE4_TITLE_H
#define _028CE4_TITLE_H

#include <shinobi.h>

/* ====================
 * Functions
 * ====================
 */

/* cabinet's */
void FUN_8c02b7ba(void);
/* Every course starts over from its first object layout. */
void TitleResetCourseVariants_8c02a2ce(void);
/* kind: 0 before a run, 1 after one that ended partway (results' run-end
 * screen), 2 after an arcade run's last stop (grading). */
void TitleShowStopMap_8c02ad5c(int kind);

#endif /* _028CE4_TITLE_H */
