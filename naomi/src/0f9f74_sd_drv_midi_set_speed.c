/* @library */
/* 8c0f9f74: sg_sd's sd_drv_midi_set_speed_ (2.02.01, in no leak): written from the ROM. */
#include <shinobi.h>
#include "0f9f74_sd_drv_midi_set_speed.h"
#include "1133e0.h"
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

SDE_ERR sdDrvMidiSetSpeed(SDS_PORT *port, Sint16 speed)
{
    static SDS_HOST_CMD hostCmd;
    SDE_ERR err;
    Sint32 prm;

    if (sdgWrkPtr == NULL) {
        err = SDE_ERR_NO_INIT;
        goto end;
    }
    if (port == NULL) {
        err = SDE_ERR_HANDLE_NULL;
        goto end;
    }
    prm = speed + 0x8000;
    hostCmd.cmd = 7;
    hostCmd.prm[0] = port->portNo;
    hostCmd.prm[2] = prm;
    hostCmd.prm[3] = prm >> 8;
    err = sdHostCmdSet(&hostCmd);
    /* a goto to the next line: the ROM keeps its test */
    if (err != SDE_ERR_NOTHING) {
        goto end;
    }
end:
    if (err != SDE_ERR_NOTHING) {
        sdSysErrTrap(sdDrvMidiSetSpeed, err);
    }
    return err;
}
