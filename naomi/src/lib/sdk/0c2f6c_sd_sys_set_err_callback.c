/* @library */
/* 8c0c2f6c: sg_sd's sd_sys_set_err_callback_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "0c2f6c_sd_sys_set_err_callback.h"
#include "sg_sd_private.h"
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

/* NAOMI's returns nothing: R0 keeps the field's offset */
SDE_ERR sdSysSetErrCallback(const SD_ERR_CALLBACK_FUNC callback)
{
    sdgWrkPtr->errCallback = callback;
}
