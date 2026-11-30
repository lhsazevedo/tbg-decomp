/* @library */
/* 8c049d8c: libjamma's nlajamma.c. */
#include <shinobi.h>
#include "includes.h"
#include "0475c4.h"
#include "049d8c_jvs.h"
#include "04b1e4.h"
#include "04b554.h"

/* ====================
 * Non-initialized Globals
 * ====================
 */

int nlaJAMMANodes;
int nlaJAMMAPrimaryNode;
JvsBoard nlaJAMMAInfo[JVS_MAX_BOARDS];
Uint8 nlaJAMMAInput[JVS_MAX_BOARDS][0x200];
int nlaJAMMAAcknowledgeIndex[JVS_MAX_BOARDS][0x100];
int nlaJAMMAErrorAcknowledge;
int nlaJAMMAErrorReport;
int nlaJAMMAAcknowError[JVS_MAX_BOARDS][8];
int nlaJAMMAStatusError[JVS_MAX_BOARDS][8];
int nlaJAMMAAutoCommandBytes[JVS_MAX_BOARDS];
Uint8 nlaJAMMAAutoCommand[JVS_MAX_BOARDS][0x20];
int nlaJAMMAAddCommandBytes[JVS_MAX_BOARDS];
Uint8 nlaJAMMAAddCommand[JVS_MAX_BOARDS][0x20];
Uint8 nlaJAMMARecentAutoCommand[JVS_MAX_BOARDS][0x40];
int nlaJAMMACoinOld[JVS_MAX_BOARDS][4];
int nlaJAMMACoinFlg[JVS_MAX_BOARDS][4];
int nlaSystemBackupUpdateFlag;
int nlaJAMMAAckBytes;
Uint8 addcmd[0x10];

/* ====================
 * Functions
 * ====================
 */

STATIC int nlaJAMMAMakeAcknowledgeIndex(int node, int len, Uint8 *reply, Uint8 *cmds) {
    JvsCursor cursor;
    int cmd;
    int at;
    int ok;

    if (*cmds == 0) {
        return 0;
    }
    cursor.replyLeft_0x00 = len;
    cursor.reply_0x0c = reply;
    cursor.cmd_0x08 = cmds;
    nlaJAMMAAckBytes = len;
    while (cursor.replyLeft_0x00 > 0) {
        cmd = *cursor.cmd_0x08;
        at = cursor.reply_0x0c - reply;
        nlaJAMMAAcknowledgeIndex[node][cmd] = -1;
        ok = nlaJAMMAAckFunctionTable[cmd](&cursor);
        if (ok != 1) {
            nlaJAMMAErrorReport++;
            return 0;
        }
        nlaJAMMAAcknowledgeIndex[node][cmd] = at;
    }
    return 1;
}

void nlaJAMMAKeepCommandTail(int node, int len, Uint8 *cmds) {
    Uint8 *dst = nlaJAMMARecentAutoCommand[node];
    Uint8 *src = nlaJAMMAAutoCommand[node];
    int i;

    for (i = 0; i < nlaJAMMAAutoCommandBytes[node]; i++) {
        *dst++ = *src++;
    }
    src = cmds;
    for (i = 0; i < len; i++) {
        *dst++ = *src++;
    }
}

/* The commands a request carries, for nlaJAMMAMakeAcknowledgeIndex: `cmds`,
   then the poll. */
STATIC void nlaJAMMAKeepCommandHead(int node, int len, Uint8 *cmds) {
    Uint8 *dst = nlaJAMMARecentAutoCommand[node];
    Uint8 *src = cmds;
    int i;

    for (i = 0; i < len; i++) {
        *dst++ = *src++;
    }
    src = nlaJAMMAAutoCommand[node];
    for (i = 0; i < nlaJAMMAAutoCommandBytes[node]; i++) {
        *dst++ = *src++;
    }
}

STATIC int nlaJAMMAAcknowledgeCheckSub(int node, JvsBoard *board, JvsFrame *reply) {
    Uint8 *dst;
    Sint8 *src;
    int i;
    int ok;

    if (reply == NULL) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        nlaJAMMAErrorAcknowledge++;
        return 0;
    }
    if (reply->error_0x03 != 0 || reply->status_0x08 != 1 || reply->size_0x04 == 0) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        nlaJAMMAErrorAcknowledge++;
        if (reply->error_0x03 != 0) {
            nlaJAMMAAcknowError[node][reply->error_0x03]++;
        }
        if (reply->status_0x08 != 1) {
            nlaJAMMAStatusError[node][reply->status_0x08]++;
        }
        return 0;
    }
    if (node != reply->node_0x02) {
        return 0;
    }
    src = reply->payload_0x09;
    dst = nlaJAMMAInput[node];
    for (i = 0; i < reply->size_0x04; i++) {
        *dst++ = *src++;
    }
    ok = nlaJAMMAMakeAcknowledgeIndex(node, reply->length_0x07 - 2, nlaJAMMAInput[node], nlaJAMMARecentAutoCommand[node]);
    if (ok != 1) {
        board->parseError_0x8c = 1;
        return 0;
    }
    return 1;
}

STATIC int nlaJAMMAAcknowledgeCheckSub2(int node, JvsBoard *board, JvsFrame *reply) {
    if (reply == NULL) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        nlaJAMMAErrorAcknowledge++;
        return 0;
    }
    if (reply->error_0x03 != 0 || reply->status_0x08 != 1 || reply->size_0x04 == 0) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        nlaJAMMAErrorAcknowledge++;
        if (reply->error_0x03 != 0) {
            nlaJAMMAAcknowError[node][reply->error_0x03]++;
        }
        if (reply->status_0x08 != 1) {
            nlaJAMMAStatusError[node][reply->status_0x08]++;
        }
        return 0;
    }
    if (node != reply->node_0x02) {
        return 0;
    }
    return 1;
}

STATIC int nlaJAMMACheckCoinCount(int node, JvsBoard *board, Uint32 *coins) {
    int off = nlaJAMMAAcknowledgeIndex[node][0x21];
    Uint8 *p = &nlaJAMMAInput[node][off];
    int len;
    int slots;
    int i;
    int count;
    int condition;

    if (off == -1 || *p != 1) {
        return 0;
    }
    slots = board->coinSlots_0x97;
    if (slots > 4) {
        slots = 4;
    }
    p++;
    for (i = 0; i < slots; i++) {
        count = (p[0] << 8) | p[1];
        p += 2;
        condition = count & 0xc000;
        if (condition != 0) {
            board->coinCondition_0x90 |= condition;
            continue;
        }
        if (count == 0) {
            nlaJAMMACoinFlg[node][i] = 0;
        } else if (count > 0x1000) {
            /* queue a decrement (0x30) of the whole count */
            if (nlaJAMMACoinFlg[node][i] == 0) {
                coins[i] = count - nlaJAMMACoinOld[node][i];
                nlaJAMMACoinOld[node][i] = 0;
            }
            len = nlaJAMMAAddCommandBytes[node];
            nlaJAMMAAddCommand[node][len] = 0x30;
            nlaJAMMAAddCommand[node][len + 1] = i + 1;
            nlaJAMMAAddCommand[node][len + 2] = count >> 8;
            nlaJAMMAAddCommand[node][len + 3] = count;
            nlaJAMMAAddCommandBytes[node] += 4;
            nlaJAMMACoinFlg[node][i] = 1;
        } else if (nlaJAMMACoinOld[node][i] != count) {
            coins[i] = count - nlaJAMMACoinOld[node][i];
            nlaJAMMACoinOld[node][i] = count;
        }
    }
    return 1;
}

/* Sets bit 4 + n for each of the first 4 players' service switches. */
STATIC void nlaJAMMACheckServiceButton(int node, JvsBoard *board, int *bits) {
    int off = nlaJAMMAAcknowledgeIndex[node][0x20];
    Sint8 *p = (Sint8 *) &nlaJAMMAInput[node][off];
    int players;
    int bytes;
    int i;

    if (off != -1) {
        if (*p == 1) {
            *bits = 0;
            bytes = board->switchInfo_0x94[2];
            players = board->switchInfo_0x94[0];
            if (players > 4) {
                players = 4;
            }
            /* past the status and the system byte */
            p += 2;
            for (i = 0; i < players; i++) {
                if ((*p & 0x40) != 0) {
                    if (i < 4) {
                        *bits |= 0x10 << i;
                    }
                }
                p += bytes;
            }
        }
    }
}

/* Reads the reply to the last poll, then sends the next. */
void nlaJAMMAReadNoWait(int node, int *bits, Uint32 *coins) {
    JvsFrame *reply = nlaJAMMAAcknowledge(0);
    JvsBoard *board = &nlaJAMMAInfo[node];
    int ok;

    ok = nlaJAMMAAcknowledgeCheckSub(node, board, reply);
    if (!ok) {
        nlaJAMMAKeepCommandHead(node, nlaJAMMAAddCommandBytes[node], nlaJAMMAAddCommand[node]);
        nlaJAMMAAutoCommandHeadRequest(0, node, nlaJAMMAAddCommandBytes[node], nlaJAMMAAddCommand[node]);
        nlaJAMMAAddCommandBytes[node] = 0;
        return;
    }
    nlaJAMMACheckCoinCount(node, board, coins);
    nlaJAMMACheckServiceButton(node, board, bits);
    nlaJAMMAKeepCommandHead(node, nlaJAMMAAddCommandBytes[node], nlaJAMMAAddCommand[node]);
    nlaJAMMAAutoCommandHeadRequest(0, node, nlaJAMMAAddCommandBytes[node], nlaJAMMAAddCommand[node]);
    nlaJAMMAAddCommandBytes[node] = 0;
}

void nlaJAMMARead(int node, int *bits, Uint32 *coins) {
    JvsFrame *reply;
    JvsBoard *board;
    int ok;

    nlaJAMMAKeepCommandHead(node, nlaJAMMAAddCommandBytes[node], nlaJAMMAAddCommand[node]);
    reply = nlaJAMMAAcknowledge2(0, node, nlaJAMMAAddCommandBytes[node], nlaJAMMAAddCommand[node]);
    nlaJAMMAAddCommandBytes[node] = 0;
    board = &nlaJAMMAInfo[node];
    ok = nlaJAMMAAcknowledgeCheckSub(node, board, reply);
    if (ok) {
        nlaJAMMACheckCoinCount(node, board, coins);
        nlaJAMMACheckServiceButton(node, board, bits);
    }
}

STATIC int nlaJAMMAMakeDoubleCommand(int node, int node2) {
    Uint8 *p = addcmd;
    int i;

    nlaJAMMAKeepCommandHead(node, nlaJAMMAAddCommandBytes[node], nlaJAMMAAddCommand[node]);
    *p++ = node;
    *p++ = nlaJAMMAAddCommandBytes[node];
    for (i = 0; i < nlaJAMMAAddCommandBytes[node]; i++) {
        *p++ = nlaJAMMAAddCommand[node][i];
    }
    nlaJAMMAKeepCommandHead(node2, nlaJAMMAAddCommandBytes[node2], nlaJAMMAAddCommand[node2]);
    *p++ = node2;
    *p++ = nlaJAMMAAddCommandBytes[node2];
    for (i = 0; i < nlaJAMMAAddCommandBytes[node2]; i++) {
        *p++ = nlaJAMMAAddCommand[node2][i];
    }
    return p - addcmd;
}

void nlaJAMMAReadDoubleNoWait(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2) {
    JvsFrame *reply = nlaJAMMAAcknowledge(0);
    JvsBoard *board = &nlaJAMMAInfo[node];
    int ok;

    ok = nlaJAMMAAcknowledgeCheckSub(node, board, reply);
    if (ok) {
        nlaJAMMACheckCoinCount(node, board, coins);
        nlaJAMMACheckServiceButton(node, board, bits);
        /* the second board's frame follows */
        reply = (JvsFrame *) ((Sint8 *) reply + reply->size_0x04 + 3);
        board = &nlaJAMMAInfo[node2];
        ok = nlaJAMMAAcknowledgeCheckSub(node2, board, reply);
        if (ok) {
            nlaJAMMACheckCoinCount(node2, board, coins2);
            nlaJAMMACheckServiceButton(node2, board, bits2);
        }
    }
    nlaJAMMAMakeDoubleCommand(node, node2);
    nlaJAMMAAddCommandBytes[node] = 0;
    nlaJAMMAAddCommandBytes[node2] = 0;
}

void nlaJAMMAReadDouble(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2) {
    int len = nlaJAMMAMakeDoubleCommand(node, node2);
    JvsFrame *reply = nlaJAMMAAcknowledge2Double(0, 2, len, addcmd);
    JvsBoard *board;
    int ok;

    nlaJAMMAAddCommandBytes[node] = 0;
    nlaJAMMAAddCommandBytes[node2] = 0;
    board = &nlaJAMMAInfo[node];
    ok = nlaJAMMAAcknowledgeCheckSub(node, board, reply);
    if (ok) {
        nlaJAMMACheckCoinCount(node, board, coins);
        nlaJAMMACheckServiceButton(node, board, bits);
        /* the second board's frame follows */
        reply = (JvsFrame *) ((Sint8 *) reply + reply->size_0x04 + 3);
        board = &nlaJAMMAInfo[node2];
        ok = nlaJAMMAAcknowledgeCheckSub(node2, board, reply);
        if (ok) {
            nlaJAMMACheckCoinCount(node2, board, coins2);
            nlaJAMMACheckServiceButton(node2, board, bits2);
        }
    }
}

void nlaJAMMASetPrimaryNode(int node) {
    nlaJAMMAPrimaryNode = node;
}

STATIC void jammaAccessWait(void) {
    njWaitVSync();
    njWaitVSync();
}

/* Resets the bus and broadcasts addresses until the sense line (0x8e) says
   every board has one. Returns the boards addressed, 0 for none, -1 or -2
   on a bad reply. */
STATIC int nlaJAMMASearchNodes(void) {
    Sint8 cmd[2];
    JvsFrame *reply;
    int i;
    int node;

    jammaAccessWait();
    nlaJAMMAResetRequest();
    jammaAccessWait();
    nlaJAMMAResetRequest();
    for (i = 0; i < 120; i++) {
        njWaitVSync();
    }
    for (node = 1; node <= 31; node++) {
        cmd[0] = (Sint8) 0xf1;
        cmd[1] = node;
        jammaAccessWait();
        nlaJAMMARequest(0, 0xff, 2, cmd);
        jammaAccessWait();
        nlaJAMMAAcknowledgeRequest(0);
        jammaAccessWait();
        reply = nlaJAMMAAcknowledge(0);
        if (reply == NULL) {
            return -2;
        }
        if (reply->error_0x03 != 0 || reply->status_0x08 != 1 || reply->size_0x04 == 0) {
            return -1;
        }
        if (reply->sense_0x01 == (Sint8) 0x8e) {
            break;
        }
    }
    if (node == 32) {
        return 0;
    }
    return node;
}

/* Reads the board's ID (0x10), revisions (0x11-0x13) and features (0x14),
   from which it builds the board's poll commands. */
STATIC int nlaJAMMAFunctionCheck(int node) {
    JvsFrame *reply;
    Uint8 cmd[16];
    JvsBoard *board = &nlaJAMMAInfo[node];
    Sint8 *src;
    Uint8 *poll;
    int i;
    int ok;
    int code;
    int a;
    int b;
    int c;

    cmd[0] = 0x10;
    jammaAccessWait();
    nlaJAMMARequest(0, node, 1, cmd);
    jammaAccessWait();
    nlaJAMMAAcknowledgeRequest(0);
    jammaAccessWait();
    reply = nlaJAMMAAcknowledge(0);
    ok = nlaJAMMAAcknowledgeCheckSub2(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        for (i = 0; i < reply->length_0x07 - 3; i++) {
            nlaJAMMAInfo[node].name_0x04[i] = *src++;
        }
    }
    cmd[0] = 0x11;
    jammaAccessWait();
    nlaJAMMARequest(0, node, 1, cmd);
    jammaAccessWait();
    nlaJAMMAAcknowledgeRequest(0);
    jammaAccessWait();
    reply = nlaJAMMAAcknowledge(0);
    ok = nlaJAMMAAcknowledgeCheckSub2(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        nlaJAMMAInfo[node].cmdRev_0x84 = *src;
    }
    cmd[0] = 0x12;
    jammaAccessWait();
    nlaJAMMARequest(0, node, 1, cmd);
    jammaAccessWait();
    nlaJAMMAAcknowledgeRequest(0);
    jammaAccessWait();
    reply = nlaJAMMAAcknowledge(0);
    ok = nlaJAMMAAcknowledgeCheckSub2(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        nlaJAMMAInfo[node].jvsRev_0x85 = *src;
    }
    cmd[0] = 0x13;
    jammaAccessWait();
    nlaJAMMARequest(0, node, 1, cmd);
    jammaAccessWait();
    nlaJAMMAAcknowledgeRequest(0);
    jammaAccessWait();
    reply = nlaJAMMAAcknowledge(0);
    ok = nlaJAMMAAcknowledgeCheckSub2(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        nlaJAMMAInfo[node].commRev_0x86 = *src;
    }
    cmd[0] = 0x14;
    jammaAccessWait();
    nlaJAMMARequest(0, node, 1, cmd);
    jammaAccessWait();
    nlaJAMMAAcknowledgeRequest(0);
    jammaAccessWait();
    reply = nlaJAMMAAcknowledge(0);
    ok = nlaJAMMAAcknowledgeCheckSub2(node, board, reply);
    if (!ok) {
        return ok;
    }

    poll = nlaJAMMAAutoCommand[node];
    for (i = 0; i < 0x20; i++) {
        *poll++ = 0;
    }
    poll = nlaJAMMAAutoCommand[node];
    src = &reply->payload_0x09[1];
    while (*src != 0) {
        code = *src++;
        a = *src++;
        b = *src++;
        c = *src++;
        switch (code) {
        case 0:
            break;
        case 1:
            nlaJAMMAInfo[node].switchInfo_0x94[0] = a;
            nlaJAMMAInfo[node].switchInfo_0x94[1] = b;
            if (b == 0) {
                b = 0;
            } else {
                b = (b - 1) / 8 + 1;
            }
            nlaJAMMAInfo[node].switchInfo_0x94[2] = b;
            if (a != 0) {
                *poll++ = 0x20;
                *poll++ = a;
                *poll++ = b;
            } else {
                *poll++ = 0x20;
                *poll++ = 0;
                *poll++ = 0;
            }
            break;
        case 2:
            nlaJAMMAInfo[node].coinSlots_0x97 = a;
            if (a != 0) {
                *poll++ = 0x21;
                *poll++ = a;
            }
            break;
        case 3:
            nlaJAMMAInfo[node].analogs_0x98 = a;
            if (a != 0) {
                *poll++ = 0x22;
                *poll++ = a;
            }
            break;
        case 4:
            nlaJAMMAInfo[node].rotaries_0x99 = a;
            if (a != 0) {
                *poll++ = 0x23;
                *poll++ = a;
            }
            break;
        case 5:
            nlaJAMMAInfo[node].keycode_0x9a = 1;
            *poll++ = 0x24;
            break;
        case 6:
            nlaJAMMAInfo[node].screenX_0x9b = a;
            nlaJAMMAInfo[node].screenY_0x9c = b;
            nlaJAMMAInfo[node].screenChannels_0x9d = c;
            if (a != 0 && b != 0 && c != 0) {
                *poll++ = 0x25;
                *poll++ = 1;
            }
            break;
        case 0x10:
            nlaJAMMAInfo[node].cardSlots_0x9e = a;
            break;
        case 0x11:
            nlaJAMMAInfo[node].hoppers_0x9f = a;
            if (a != 0) {
                *poll++ = 0x2e;
                *poll++ = a;
            }
            break;
        case 0x12:
            nlaJAMMAInfo[node].outputs_0xa0 = a;
            break;
        case 0x14:
            nlaJAMMAInfo[node].displayColumns_0xa2 = a;
            nlaJAMMAInfo[node].displayLines_0xa3 = b;
            break;
        case 0x15:
            nlaJAMMAInfo[node].backup_0xa4 = 1;
            break;
        default:
            break;
        }
    }
    nlaJAMMAAutoCommandBytes[node] = poll - nlaJAMMAAutoCommand[node];
    return 1;
}

void nlaJAMMAInit(void) {
    Uint8 *p;
    /* the SDK source declares it, unused */
    char unused[256];
    int n;
    int i;
    int j;
    int boards;
    int bits;
    Uint32 coins[4];
    int ok;

    nlaSystemBackupUpdateFlag = 0;
    nlaJAMMAErrorAcknowledge = 0;
    nlaJAMMAErrorReport = 0;
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        for (j = 0; j < 8; j++) {
            nlaJAMMAAcknowError[i][j] = 0;
            nlaJAMMAStatusError[i][j] = 0;
        }
    }
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        for (j = 0; j < 4; j++) {
            nlaJAMMACoinOld[i][j] = 0;
            nlaJAMMACoinFlg[i][j] = -1;
        }
    }
    nlaJAMMAPrimaryNode = 0;
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        n = sizeof(JvsBoard);
        p = (Uint8 *) &nlaJAMMAInfo[i];
        while (n--) {
            *p++ = 0;
        }
        nlaJAMMAInfo[i].node_0x00 = i;
        nlaJAMMAAutoCommandBytes[i] = 0;
        nlaJAMMAAddCommandBytes[i] = 0;
        for (j = 0; j < 0x100; j++) {
            nlaJAMMAAcknowledgeIndex[i][j] = -1;
        }
    }
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        n = 0x200;
        p = &nlaJAMMAInput[i][0];
        while (n--) {
            *p++ = 0;
        }
    }

    /* up to 3 times while it succeeds */
    for (i = 0; i < 3; i++) {
        boards = nlaJAMMASearchNodes();
        if (boards < 1) {
            break;
        }
    }
    if (boards < 1) {
        nlaJAMMANodes = 0;
    } else {
        nlaJAMMANodes = boards;
    }
    for (i = 1; i <= boards; i++) {
        for (j = 0; j < 10; j++) {
            ok = nlaJAMMAFunctionCheck(i);
            if (ok == 1) {
                break;
            }
        }
    }
    for (i = 1; i <= boards; i++) {
        if (nlaJAMMAAutoCommandBytes[i] != 0) {
            jammaAccessWait();
            nlaJAMMAAutoCommandEntry(i, nlaJAMMAAutoCommandBytes[i], nlaJAMMAAutoCommand[i]);
            jammaAccessWait();
            nlaJAMMAKeepCommandHead(i, 0, NULL);
            nlaJAMMAAutoCommandHeadRequest(0, i, 0, NULL);
        }
    }
    if (boards < 1) {
        nlaInitOldJAMMA();
        jammaAccessWait();
        nlaJAMMAOldRead(0, &bits, coins);
    } else {
        jammaAccessWait();
        nlaJAMMARead(1, &bits, coins);
        jammaAccessWait();
        nlaJAMMARead(1, &bits, coins);
        jammaAccessWait();
    }
}
