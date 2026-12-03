/* 8c015ab8: the title screen -- logo sequence, no-VMU warning, PRESS START --
 * and var_menuState_8c1bc7a8 (menu_state.h). */
#ifndef _TITLE_H_
#define _TITLE_H_

#include <shinobi.h>
#include "014a9c_tasks.h"
#include "menu_state.h"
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

extern MenuState var_menuState_8c1bc7a8;
extern ResourceGroupInfo init_titleResourceGroup_8c044254;
extern ResourceGroupInfo init_mainMenuResourceGroup_8c044264;
extern ResourceGroupInfo init_practice01ResourceGroup_8c044274;
extern ResourceGroupInfo init_practice02ResourceGroup_8c044284;

/* direct: skip the logo sequence and fade straight into the title. */
void TitleStart_8c015fd6(Bool direct);

#endif /* _TITLE_H_ */
