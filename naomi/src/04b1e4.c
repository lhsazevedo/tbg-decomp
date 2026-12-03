/* @library */
/* 8c04b1e4: libjamma's nlajfunc.c. */
#include <shinobi.h>
#include "includes.h"
#include "049d8c_jvs.h"
#include "04b1e4.h"

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC int jammaResetFunc(JvsCursor *info);
STATIC int jammaMainIDFunc(JvsCursor *info);
STATIC int jamma1Req0AckFunc(JvsCursor *info);
STATIC int jamma1ReqReportOnlyAckFunc(JvsCursor *info);
STATIC int jammaAnyReqReportOnlyAckFunc(JvsCursor *info);
STATIC int jamma1Req1DataAckFunc(JvsCursor *info);
STATIC int jammaStringAckFunc(JvsCursor *info);
STATIC int jammaAnyReq1DataAckFunc(JvsCursor *info);
STATIC int jammaPlayerSwitchAckFunc(JvsCursor *info);
STATIC int jammaChannelAckFunc(JvsCursor *info);
STATIC int jammaScreenAckFunc(JvsCursor *info);
STATIC int jammaHopperAckFunc(JvsCursor *info);
STATIC int jammaCoinSlotFunc(JvsCursor *info);
STATIC int jammaAnalogOutFunc(JvsCursor *info);
STATIC int jammaPrinterOutputFunc(JvsCursor *info);
STATIC int jammaPrinterControlFunc(JvsCursor *info);

/* ====================
 * Initialized Globals
 * ====================
 */

int (*nlaJAMMAAckFunctionTable[0x100])(JvsCursor *) = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ jammaStringAckFunc,
    /* 0x11 */ jamma1Req1DataAckFunc,
    /* 0x12 */ jamma1Req1DataAckFunc,
    /* 0x13 */ jamma1Req1DataAckFunc,
    /* 0x14 */ jammaStringAckFunc,
    /* 0x15 */ jammaMainIDFunc,
    /* 0x16 */ 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ jammaPlayerSwitchAckFunc,
    /* 0x21 */ jammaChannelAckFunc,
    /* 0x22 */ jammaChannelAckFunc,
    /* 0x23 */ jammaChannelAckFunc,
    /* 0x24 */ jamma1Req1DataAckFunc,
    /* 0x25 */ jammaScreenAckFunc,
    /* 0x26 */ 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0,
    /* 0x2e */ jammaHopperAckFunc,
    /* 0x2f */ 0,
    /* 0x30 */ jammaCoinSlotFunc,
    /* 0x31 */ jammaCoinSlotFunc,
    /* 0x32 */ jammaAnyReqReportOnlyAckFunc,
    /* 0x33 */ jammaAnalogOutFunc,
    /* 0x34 */ jammaAnyReqReportOnlyAckFunc,
    /* 0x35 */ jammaCoinSlotFunc,
    /* 0x36 */ jammaCoinSlotFunc,
    /* 0x37 */ 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x50 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x58 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x60 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x68 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x70 */ 0, 0, 0, 0,
    /* 0x74 */ jammaPrinterOutputFunc,
    /* 0x75 */ jammaPrinterControlFunc,
    /* 0x76 */ 0, 0,
    /* 0x78 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x80 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x88 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x90 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x98 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xa0 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xa8 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xb0 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xb8 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xc0 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xc8 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xd0 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xd8 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xe0 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xe8 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0xf0 */ jammaResetFunc,
    /* 0xf1 */ jamma1ReqReportOnlyAckFunc,
    /* 0xf2 */ jamma1Req0AckFunc,
    /* 0xf3 */ 0, 0, 0, 0, 0,
    /* 0xf8 */ 0, 0, 0, 0, 0, 0, 0, 0,
};

/* ====================
 * Functions
 * ====================
 */

/* A handler steps past its command (and the command's data) and its report,
   and returns the report; 2 is a parameter error, sent with no data. */

STATIC int jammaResetFunc(JvsCursor *info) {
    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    return 1;
}

STATIC int jammaMainIDFunc(JvsCursor *info) {
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    while (*info->cmd_0x08 != 0) {
        info->cmd_0x08++;
        info->cmdLeft_0x04--;
    }
    return rep;
}

STATIC int jamma1Req0AckFunc(JvsCursor *info) {
    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    return 1;
}

STATIC int jamma1ReqReportOnlyAckFunc(JvsCursor *info) {
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    return rep;
}

STATIC int jammaAnyReqReportOnlyAckFunc(JvsCursor *info) {
    int i, length;
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    length = *info->cmd_0x08;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    for (i = 0; i < length; i++) {
        info->cmd_0x08++;
        info->cmdLeft_0x04--;
    }

    return rep;
}

STATIC int jamma1Req1DataAckFunc(JvsCursor *info) {
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    if (rep != 2) {
        info->reply_0x0c++;
        info->replyLeft_0x00--;
    }

    return rep;
}

STATIC int jammaStringAckFunc(JvsCursor *info) {
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    if (rep != 2) {
        while (*info->reply_0x0c != 0) {
            info->reply_0x0c++;
            info->replyLeft_0x00--;
        }
    }

    return rep;
}

STATIC int jammaAnyReq1DataAckFunc(JvsCursor *info) {
    int i, length;
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    length = *info->cmd_0x08;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    for (i = 0; i < length; i++) {
        info->cmd_0x08++;
        info->cmdLeft_0x04--;
    }

    if (rep != 2) {
        info->reply_0x0c++;
        info->replyLeft_0x00--;
    }

    return rep;
}

/* players, switch bytes each: the system byte, then each player's */
STATIC int jammaPlayerSwitchAckFunc(JvsCursor *info) {
    int plno;
    int swby;
    int i, j;
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    plno = *info->cmd_0x08;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    swby = *info->cmd_0x08;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    if (rep != 2) {
        info->reply_0x0c++;
        info->replyLeft_0x00--;
        for (i = 0; i < plno; i++) {
            for (j = 0; j < swby; j++) {
                info->reply_0x0c++;
            }
        }
        info->replyLeft_0x00 -= plno * swby;
    }

    return rep;
}

/* slots (or channels): two bytes each */
STATIC int jammaChannelAckFunc(JvsCursor *info) {
    int slot;
    int i;
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    slot = *info->cmd_0x08;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    if (rep != 2) {
        for (i = 0; i < slot * 2; i++) {
            info->reply_0x0c++;
        }
        info->replyLeft_0x00 -= slot * 2;
    }

    return rep;
}

/* one X, Y pair whatever the channel count */
STATIC int jammaScreenAckFunc(JvsCursor *info) {
    int channel;
    int i;
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    channel = *info->cmd_0x08;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    if (rep != 2) {
        for (i = 0; i < 4; i++) {
            info->reply_0x0c++;
        }
        info->replyLeft_0x00 -= 4;
    }

    return rep;
}

STATIC int jammaHopperAckFunc(JvsCursor *info) {
    int channel;
    int i;
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;
    channel = *info->cmd_0x08;
    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    if (rep != 2) {
        for (i = 0; i < 4; i++) {
            info->reply_0x0c++;
        }
        info->replyLeft_0x00 -= 4;
    }

    return rep;
}

/* the slot and a 16-bit count */
STATIC int jammaCoinSlotFunc(JvsCursor *info) {
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    info->cmd_0x08 += 3;
    info->cmdLeft_0x04 -= 3;

    return rep;
}

STATIC int jammaAnalogOutFunc(JvsCursor *info) {
    int channel;
    int i;
    int rep;

    rep = *info->reply_0x0c;

    info->reply_0x0c++;
    info->replyLeft_0x00--;

    info->cmd_0x08++;
    info->cmdLeft_0x04--;

    channel = *info->cmd_0x08;
    info->cmd_0x08 += channel * 2;
    info->cmdLeft_0x04 -= channel * 2;

    return 1;
}

STATIC int jammaPrinterOutputFunc(JvsCursor *info) {
    return jammaAnyReq1DataAckFunc(info);
}

STATIC int jammaPrinterControlFunc(JvsCursor *info) {
    return jammaAnyReqReportOnlyAckFunc(info);
}
