/* @library */
/* 8c0a75f4: NAOMI's "knG1Smph Ver 1.00" lock (in no leak), written from the ROM. */
#include <shinobi.h>
#include "0a75f4_knG1Smph.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    Sint32 taken;
    /* the last key handed out */
    Sint32 key;
} SMPH;

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC SMPH var_8c341f24;

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const const_8c10d0ac = "\nknG1Smph Ver 1.00 Build:Jun 25 1999 18:34:17\n";

/* ====================
 * Functions
 * ====================
 */

void FUN_8c0a75f4(void)
{
    Uint32 imask;

    imask = get_imask();
    set_imask(15);
    var_8c341f24.taken = 0;
    var_8c341f24.key = 0;
    set_imask(imask);
}

/* Takes the lock: 0 and a new key in *key, or -1 if it is taken. */
Sint32 FUN_8c0a7624(Sint32 *key)
{
    Uint32 imask;
    Sint32 ret;

    imask = get_imask();
    set_imask(15);
    if (var_8c341f24.taken == 0) {
        var_8c341f24.taken = 1;
        *key = ++var_8c341f24.key;
        ret = 0;
    } else {
        ret = -1;
    }
    set_imask(imask);
    return ret;
}

/* Gives the lock back: 0, or -1 if key is not the one it was taken with. */
Sint32 FUN_8c0a7668(Sint32 key)
{
    Uint32 imask;
    Sint32 ret;

    imask = get_imask();
    set_imask(15);
    if (key == var_8c341f24.key) {
        var_8c341f24.taken = 0;
        ret = 0;
    } else {
        ret = -1;
    }
    set_imask(imask);
    return ret;
}

void FUN_8c0a76a4(void)
{
}
