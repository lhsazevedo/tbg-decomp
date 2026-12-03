/* @library */
/* 8c0fb420: NAOMI's own (in no SDK), the GD commands' default handler, written from the ROM. */
#include <shinobi.h>
#include "0fb420.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Functions
 * ====================
 */

/* Installed by offset in 04bca4's table for every command RMC does not handle */
void FUN_8c0fb420(Uint32 *prm, GDRMC_WORK *wk)
{
    wk->err1 = 5;
}
