/* 8c015ab8: the title screen -- logo sequence, no-VMU warning, PRESS START --
 * and MenuState, the one state block every menu screen takes turns owning. */
#ifndef _TITLE_H_
#define _TITLE_H_

#include <shinobi.h>
#include "014a9c_tasks.h"
#include "014b8c_backup.h"
#include "version.h"

enum TITLE_STATE {
    TITLE_STATE_0X00_INIT,
    TITLE_STATE_0X01_FORTYFIVE_FADE_IN,
    TITLE_STATE_0X02_FORTYFIVE,
    TITLE_STATE_0X03_FORTYFIVE_FADE_OUT,
    TITLE_STATE_0X04_ADX_FADE_IN,
    TITLE_STATE_0X05_ADX,
    TITLE_STATE_0X06_ADX_FADE_OUT,
    TITLE_STATE_0X07_VMU_WARNING_FADE_IN,
    TITLE_STATE_0X08_VMU_WARNING,
    TITLE_STATE_0X09_VMU_WARNING_FADE_OUT,
    TITLE_STATE_0X0A_TITLE_FADE_IN,
    TITLE_STATE_0X0B_BUS_SLIDE,
    TITLE_STATE_0X0C_FLAG_REVEAL,
    TITLE_STATE_0X0D_TITLE_FADE_IN_DIRECT,
    TITLE_STATE_0X0E_PRESS_START,
    TITLE_STATE_0X0F_START_PRESSED,
    TITLE_STATE_0X10_START_PRESSED_FADE_OUT,
    TITLE_STATE_0X11_TIME_OUT
};
typedef enum TITLE_STATE TITLE_STATE;

/* TODO: move ResourceGroup/ResourceGroupInfo to a header of their own. */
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
    Sint32 naomiField_0x78;
#endif
    BACKUPINFO* bupInfo_0x78;
}
typedef MenuState;

extern MenuState var_menuState_8c1bc7a8;
extern ResourceGroupInfo init_titleResourceGroup_8c044254;
extern ResourceGroupInfo init_mainMenuResourceGroup_8c044264;
extern ResourceGroupInfo init_practice01ResourceGroup_8c044274;
extern ResourceGroupInfo init_practice02ResourceGroup_8c044284;

/* direct: skip the logo sequence and fade straight into the title. */
void TitleStart_8c015fd6(Bool direct);

#if NAOMI_CHANGE_ARCADE_RUN_END_SCREEN
/* NAOMI's own; the run-end screen calls it with 1. */
void FUN_8c02ad5c(int arg);
#endif

#if NAOMI_CHANGE_ATTRACT_GUIDE
/* NAOMI's own; the attract's overlay calls it every frame with 1. */
void FUN_8c02bcdc(int arg);
extern int var_8c1d9128;
#endif

#if NAOMI_CHANGE_ARCADE_LOADING_SCREEN
/* NAOMI's own; set by the attract demo's loading screen on the start switch. */
extern int var_8c1d90a4;
/* NAOMI's own; the attract demo's loading screen calls them with 2 and 1. */
void FUN_8c02b8d4(int arg);
void FUN_8c02baec(int arg);
#endif

#if NAOMI_CHANGE_TITLE_ROM_TEXTURE
/* Reads cartridge ROM entry 15 into a 256x256 texture of title's. */
void FUN_8c02b8a4(void);
#endif

#if NAOMI_CHANGE_TITLE_RESOURCE_SETS
/* Marks none of title's resource sets loaded. */
void FUN_8c02a2ce(void);
#endif

#endif /* _TITLE_H_ */
