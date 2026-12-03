/* @library */
/* 8c076ea4: NAOMI's "syCblkn Ver 0.01" build of Shinobi's sg_syCbl, NAOMI's rewrite (in no leak): written from the ROM, names Sega's; syCblCheck is the leak's sg_syBrd.c's, in the same file on NAOMI. */
#include <shinobi.h>
#include "076ea4_syCbl.h"
#include "0475c4.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Initialized Globals
 * ====================
 */

const char *sygCblBuild = "\nsyCblkn Ver 0.01 Build:Sep 29 1999 12:05:55\n";

/* ====================
 * Functions
 * ====================
 */

/* The cable from the system settings' display mode: VGA or RGB. */
SYE_CBL_CABLE syCblCheckCable(void)
{
    SystemSettings *flag;
    SYE_CBL_CABLE ret;

    nlaGetBootFlag();
    flag = nlaGetSystemFlag();
    if (flag->field_0x0c == 0)
        ret = SYE_CBL_CABLE_RGB;
    else
        ret = SYE_CBL_CABLE_VGA;
    return ret;
}

SYE_CBL_BROADCAST syCblCheckBroadcast(void)
{
    return SYE_CBL_BROADCAST_NTSC;
}

SYE_CBL syCblCheck(void)
{
    Sint32 index;
    SYE_CBL_CABLE cable;
    SYE_CBL_BROADCAST broadcast;

    cable = syCblCheckCable();
    broadcast = syCblCheckBroadcast();
    if (cable == SYE_CBL_CABLE_VGA) {
        return SYE_CBL_VGA;
    } else {
        switch (broadcast) {
        case SYE_CBL_BROADCAST_PAL:
        case SYE_CBL_BROADCAST_PALN:
            return SYE_CBL_PAL;
            break;
        case SYE_CBL_BROADCAST_PALM:
        case SYE_CBL_BROADCAST_NTSC:
        default:
            return SYE_CBL_NTSC;
            break;
        }
    }
}
