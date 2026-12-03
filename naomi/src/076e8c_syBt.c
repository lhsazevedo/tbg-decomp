/* @library */
/* 8c076e8c: NAOMI's "syBtKn Ver 1.03" build of Shinobi's SG_SYBT_, NAOMI's rewrite (in no leak): written from the ROM, names Sega's. */
#include <shinobi.h>
#include "076e8c_syBt.h"
#include "04b1ac.h"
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

const char sygBtBuild[] = "\nsyBtKn Ver 1.03 Build:Aug 17 1999 16:13:26\n";

/* ====================
 * Functions
 * ====================
 */

Void syBtExit(Void)
{
    FUN_8c04b1ac();
    nlaJumpTestMode();
}
