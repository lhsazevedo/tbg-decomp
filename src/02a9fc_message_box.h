/* 8c02a9fc */
#ifndef _02A9FC_MESSAGE_BOX_H
#define _02A9FC_MESSAGE_BOX_H

#include <shinobi.h>
#include "version.h"

/* A text DAT (S/W/O_TEXT.DAT) is a NULL-terminated table of these lists.
 * A list ends with an empty text_0x00. */
typedef struct {
    char *text_0x00;
    int voiceId_0x04;
} EventLine;

/* Index into var_routeEvents_8c22851c. */
extern int var_selectedEventEntry_8c228478;
extern int var_messageBoxActive_8c22847c;

void MessageBoxClearAssets_8c02aa28(void);
void MessageBoxRequestAssets_8c02aa36(void);
void MessageBoxStart_8c02ad8c(void);
void MessageBoxFreeAssets_8c02adee(void);
void MessageBoxOpenTextbox_8c02ae3e(int x, int y, float priority, int width, int height, int x2, int y2, int enable_offset);
int MessageBoxSetText_8c02aefc(char *text);
int MessageBoxDrawText_8c02af1c(int limit);
void MessageBoxFreeTextboxes_8c02af32(void);
#ifdef NAOMI_ADD_SCROLLING_MESSAGE_BOX
int MessageBoxScrollWrapped_8c042554(void);
void MessageBoxScrollStart_8c04255a(int width, int dir);
void MessageBoxScroll_8c042592(int dir, int dx, int dy, int width);
#endif

#endif // _02A9FC_MESSAGE_BOX_H
