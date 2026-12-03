/* MenuState, the one state block every menu screen takes turns owning, and
 * its resource groups. Apart from 015ab8_title.h so NAOMI's 028ce4_title.h
 * can declare var_menuState_8c1bc7a8 without the rest of DC's title. */
#ifndef _MENU_STATE_H_
#define _MENU_STATE_H_

#include <shinobi.h>
#include "014b8c_backup.h"
#include "version.h"

struct ResourceGroupInfo {
    char* parts;
    char* dat;
    char* pvm;
    Uint32 tex_count;
}
typedef ResourceGroupInfo;

struct ResourceGroup {
    NJS_TEXLIST *tlist_0x00;
    NJS_TEXANIM *tanim_0x04;
    void *contents_0x08;
}
typedef ResourceGroup;

struct MenuState {
    ResourceGroup resourceGroupA_0x00;
    ResourceGroup resourceGroupB_0x0c;
    /* Every screen puts its own state machine here (TITLE_STATE for the
     * title). */
    Sint32 state_0x18;
    Sint32 subState_0x1c;
    union {
        struct {
            float busX_0x20;
            float flagY_0x24;
        } title;
        struct {
            NJS_POINT2 cursor_0x20;
            NJS_POINT2 cursorTarget_0x28;
        } vmSelect;
        struct {
            NJS_POINT2 cursor_0x20;
            NJS_POINT2 cursorTarget_0x28;
        } cursor;
    } pos;
    NJS_POINT2 cursorVelocity_0x30;
    Sint32 selected_0x38;
    /* Shared menu cursor: 0x3c steps on left/right, 0x40 on up/down; each
     * screen picks what the axes index. A screen on its way out parks the
     * pair on the course-menu button it wants selected next. */
    Sint32 cursorCol_0x3c;
    Sint32 cursorRow_0x40;
    Sint32 scrollTopRow_0x44;
    Sint32 cursorVisible_0x48;
    Sint32 field_0x4c;  /* nothing in the tree reads or writes it */
    Sint32 courseId_0x50;
    /* Per-screen scratch with no shared meaning. */
    Sint32 field_0x54;
    Sint32 field_0x58;
    Sint32 field_0x5c;
    Sint32 instructorSprite_0x60;
    /* 0x68 is the frame tick everywhere; 0x64 is a per-screen step or page
     * index, and the title's PRESS START timeout. */
    Sint32 counter_0x64;
    Sint32 timer_0x68;
    Sint32 selectedVmuSlot_0x6c;  /* except in 01d7fc, which caches a VMU status here */
    Sint32 returnAction_0x70;
    Sint32 returnActionArg_0x74;
#if NAOMI_CHANGE_MENU_STATE_WORD_0X78
    /* NAOMI's own; bupInfo_0x78 is at 0x7c. */
    Uint32 naomiField_0x78;
#endif
    BACKUPINFO* bupInfo_0x78;
}
typedef MenuState;

#endif /* _MENU_STATE_H_ */
