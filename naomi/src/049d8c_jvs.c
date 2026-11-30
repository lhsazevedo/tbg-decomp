/* @unit Jvs */
/* 8c049d8c: NAOMI-only. */
#include <shinobi.h>
#include "includes.h"
#include "0475c4.h"
#include "049d8c_jvs.h"
#include "04b1ac.h"

/* ====================
 * Non-initialized Globals
 * ====================
 */

int var_boardCount_8c253600;
int var_pollBoard_8c253604;
JvsBoard var_boards_8c253608[JVS_MAX_BOARDS];
Uint8 var_replies_8c254adc[JVS_MAX_BOARDS][0x200];
int var_replyOffsets_8c2588dc[JVS_MAX_BOARDS][0x100];
int var_badReplies_8c2604dc;
int var_parseErrors_8c2604e0;
int var_statusErrors_8c2604e4[JVS_MAX_BOARDS][8];
int var_reportErrors_8c2608c4[JVS_MAX_BOARDS][8];
int var_pollCmdsLen_8c260ca4[JVS_MAX_BOARDS];
Uint8 var_pollCmds_8c260d20[JVS_MAX_BOARDS][0x20];
int var_queuedLen_8c261100[JVS_MAX_BOARDS];
Uint8 var_queued_8c26117c[JVS_MAX_BOARDS][0x20];
Uint8 var_sentCmds_8c26155c[JVS_MAX_BOARDS][0x40];
int var_coinCounts_8c261d1c[JVS_MAX_BOARDS][4];
int var_coinResetting_8c261f0c[JVS_MAX_BOARDS][4];
int var_newCoins_8c2620fc;
int var_replyLen_8c262100;
Uint8 var_dualRequest_8c262104[0x10];

/* ====================
 * Initialized Globals
 * ====================
 */

/* by command */
STATIC int (*init_replyHandlers_8c0701b8[0x100])(JvsCursor *) = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    FUN_8c04b2e8, FUN_8c04b2b4, FUN_8c04b2b4, FUN_8c04b2b4, FUN_8c04b2e8, FUN_8c04b200, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    FUN_8c04b388, FUN_8c04b40c, FUN_8c04b40c, FUN_8c04b40c, FUN_8c04b2b4, FUN_8c04b462, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, FUN_8c04b4a8, NULL,
    FUN_8c04b4ee, FUN_8c04b4ee, FUN_8c04b268, FUN_8c04b51a, FUN_8c04b268, FUN_8c04b4ee, FUN_8c04b4ee, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, FUN_8c04b54a, FUN_8c04b54e, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    FUN_8c04b1e4, FUN_8c04b248, FUN_8c04b238, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

/* ====================
 * Functions
 * ====================
 */

STATIC int parseReplies_8c049d8c(int node, int len, Uint8 *reply, Uint8 *cmds) {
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
    var_replyLen_8c262100 = len;
    while (cursor.replyLeft_0x00 > 0) {
        cmd = *cursor.cmd_0x08;
        at = cursor.reply_0x0c - reply;
        var_replyOffsets_8c2588dc[node][cmd] = -1;
        ok = init_replyHandlers_8c0701b8[cmd](&cursor);
        if (ok != 1) {
            var_parseErrors_8c2604e0++;
            return 0;
        }
        var_replyOffsets_8c2588dc[node][cmd] = at;
    }
    return 1;
}

void JvsRecordSentPollFirst_8c049e02(int node, int len, Uint8 *cmds) {
    Uint8 *dst = var_sentCmds_8c26155c[node];
    Uint8 *src = var_pollCmds_8c260d20[node];
    int i;

    for (i = 0; i < var_pollCmdsLen_8c260ca4[node]; i++) {
        *dst++ = *src++;
    }
    src = cmds;
    for (i = 0; i < len; i++) {
        *dst++ = *src++;
    }
}

/* The commands a request carries, for parseReplies: `cmds`, then the poll. */
STATIC void recordSent_8c049e52(int node, int len, Uint8 *cmds) {
    Uint8 *dst = var_sentCmds_8c26155c[node];
    Uint8 *src = cmds;
    int i;

    for (i = 0; i < len; i++) {
        *dst++ = *src++;
    }
    src = var_pollCmds_8c260d20[node];
    for (i = 0; i < var_pollCmdsLen_8c260ca4[node]; i++) {
        *dst++ = *src++;
    }
}

STATIC int acceptReply_8c049eb8(int node, JvsBoard *board, JvsFrame *reply) {
    Uint8 *dst;
    Sint8 *src;
    int i;
    int ok;

    if (reply == NULL) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        var_badReplies_8c2604dc++;
        return 0;
    }
    if (reply->error_0x03 != 0 || reply->status_0x08 != 1 || reply->size_0x04 == 0) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        var_badReplies_8c2604dc++;
        if (reply->error_0x03 != 0) {
            var_statusErrors_8c2604e4[node][reply->error_0x03]++;
        }
        if (reply->status_0x08 != 1) {
            var_reportErrors_8c2608c4[node][reply->status_0x08]++;
        }
        return 0;
    }
    if (node != reply->node_0x02) {
        return 0;
    }
    src = reply->payload_0x09;
    dst = var_replies_8c254adc[node];
    for (i = 0; i < reply->size_0x04; i++) {
        *dst++ = *src++;
    }
    ok = parseReplies_8c049d8c(node, reply->length_0x07 - 2, var_replies_8c254adc[node], var_sentCmds_8c26155c[node]);
    if (ok != 1) {
        board->parseError_0x8c = 1;
        return 0;
    }
    return 1;
}

STATIC int checkReply_8c049f98(int node, JvsBoard *board, JvsFrame *reply) {
    if (reply == NULL) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        var_badReplies_8c2604dc++;
        return 0;
    }
    if (reply->error_0x03 != 0 || reply->status_0x08 != 1 || reply->size_0x04 == 0) {
        board->replyError_0x88 = 1;
        board->parseError_0x8c = 1;
        var_badReplies_8c2604dc++;
        if (reply->error_0x03 != 0) {
            var_statusErrors_8c2604e4[node][reply->error_0x03]++;
        }
        if (reply->status_0x08 != 1) {
            var_reportErrors_8c2608c4[node][reply->status_0x08]++;
        }
        return 0;
    }
    if (node != reply->node_0x02) {
        return 0;
    }
    return 1;
}

STATIC int readCoins_8c04a034(int node, JvsBoard *board, Uint32 *coins) {
    int off = var_replyOffsets_8c2588dc[node][0x21];
    Uint8 *p = &var_replies_8c254adc[node][off];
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
            var_coinResetting_8c261f0c[node][i] = 0;
        } else if (count > 0x1000) {
            /* queue a decrement (0x30) of the whole count */
            if (var_coinResetting_8c261f0c[node][i] == 0) {
                coins[i] = count - var_coinCounts_8c261d1c[node][i];
                var_coinCounts_8c261d1c[node][i] = 0;
            }
            len = var_queuedLen_8c261100[node];
            var_queued_8c26117c[node][len] = 0x30;
            var_queued_8c26117c[node][len + 1] = i + 1;
            var_queued_8c26117c[node][len + 2] = count >> 8;
            var_queued_8c26117c[node][len + 3] = count;
            var_queuedLen_8c261100[node] += 4;
            var_coinResetting_8c261f0c[node][i] = 1;
        } else if (var_coinCounts_8c261d1c[node][i] != count) {
            coins[i] = count - var_coinCounts_8c261d1c[node][i];
            var_coinCounts_8c261d1c[node][i] = count;
        }
    }
    return 1;
}

/* Sets bit 4 + n for each of the first 4 players' service switches. */
STATIC void readServiceBits_8c04a188(int node, JvsBoard *board, int *bits) {
    int off = var_replyOffsets_8c2588dc[node][0x20];
    Sint8 *p = (Sint8 *) &var_replies_8c254adc[node][off];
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
void JvsPoll_8c04a200(int node, int *bits, Uint32 *coins) {
    JvsFrame *reply = FUN_8c0490f6(0);
    JvsBoard *board = &var_boards_8c253608[node];
    int ok;

    ok = acceptReply_8c049eb8(node, board, reply);
    if (!ok) {
        recordSent_8c049e52(node, var_queuedLen_8c261100[node], var_queued_8c26117c[node]);
        FUN_8c049326(0, node, var_queuedLen_8c261100[node], var_queued_8c26117c[node]);
        var_queuedLen_8c261100[node] = 0;
        return;
    }
    readCoins_8c04a034(node, board, coins);
    readServiceBits_8c04a188(node, board, bits);
    recordSent_8c049e52(node, var_queuedLen_8c261100[node], var_queued_8c26117c[node]);
    FUN_8c049326(0, node, var_queuedLen_8c261100[node], var_queued_8c26117c[node]);
    var_queuedLen_8c261100[node] = 0;
}

void JvsPollSync_8c04a27a(int node, int *bits, Uint32 *coins) {
    JvsFrame *reply;
    JvsBoard *board;
    int ok;

    recordSent_8c049e52(node, var_queuedLen_8c261100[node], var_queued_8c26117c[node]);
    reply = FUN_8c049128(0, node, var_queuedLen_8c261100[node], var_queued_8c26117c[node]);
    var_queuedLen_8c261100[node] = 0;
    board = &var_boards_8c253608[node];
    ok = acceptReply_8c049eb8(node, board, reply);
    if (ok) {
        readCoins_8c04a034(node, board, coins);
        readServiceBits_8c04a188(node, board, bits);
    }
}

STATIC int buildDualRequest_8c04a2ee(int node, int node2) {
    Uint8 *p = var_dualRequest_8c262104;
    int i;

    recordSent_8c049e52(node, var_queuedLen_8c261100[node], var_queued_8c26117c[node]);
    *p++ = node;
    *p++ = var_queuedLen_8c261100[node];
    for (i = 0; i < var_queuedLen_8c261100[node]; i++) {
        *p++ = var_queued_8c26117c[node][i];
    }
    recordSent_8c049e52(node2, var_queuedLen_8c261100[node2], var_queued_8c26117c[node2]);
    *p++ = node2;
    *p++ = var_queuedLen_8c261100[node2];
    for (i = 0; i < var_queuedLen_8c261100[node2]; i++) {
        *p++ = var_queued_8c26117c[node2][i];
    }
    return p - var_dualRequest_8c262104;
}

void JvsPollDual_8c04a3b0(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2) {
    JvsFrame *reply = FUN_8c0490f6(0);
    JvsBoard *board = &var_boards_8c253608[node];
    int ok;

    ok = acceptReply_8c049eb8(node, board, reply);
    if (ok) {
        readCoins_8c04a034(node, board, coins);
        readServiceBits_8c04a188(node, board, bits);
        /* the second board's frame follows */
        reply = (JvsFrame *) ((Sint8 *) reply + reply->size_0x04 + 3);
        board = &var_boards_8c253608[node2];
        ok = acceptReply_8c049eb8(node2, board, reply);
        if (ok) {
            readCoins_8c04a034(node2, board, coins2);
            readServiceBits_8c04a188(node2, board, bits2);
        }
    }
    buildDualRequest_8c04a2ee(node, node2);
    var_queuedLen_8c261100[node] = 0;
    var_queuedLen_8c261100[node2] = 0;
}

void JvsPollDualSync_8c04a45c(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2) {
    int len = buildDualRequest_8c04a2ee(node, node2);
    JvsFrame *reply = FUN_8c0491e6(0, 2, len, var_dualRequest_8c262104);
    JvsBoard *board;
    int ok;

    var_queuedLen_8c261100[node] = 0;
    var_queuedLen_8c261100[node2] = 0;
    board = &var_boards_8c253608[node];
    ok = acceptReply_8c049eb8(node, board, reply);
    if (ok) {
        readCoins_8c04a034(node, board, coins);
        readServiceBits_8c04a188(node, board, bits);
        /* the second board's frame follows */
        reply = (JvsFrame *) ((Sint8 *) reply + reply->size_0x04 + 3);
        board = &var_boards_8c253608[node2];
        ok = acceptReply_8c049eb8(node2, board, reply);
        if (ok) {
            readCoins_8c04a034(node2, board, coins2);
            readServiceBits_8c04a188(node2, board, bits2);
        }
    }
}

void JvsSetPollBoard_8c04a504(int node) {
    var_pollBoard_8c253604 = node;
}

STATIC void waitTwoVSyncs_8c04a50a(void) {
    njWaitVSync();
    njWaitVSync();
}

/* Resets the bus and broadcasts addresses until the sense line (0x8e) says
   every board has one. Returns the boards addressed, 0 for none, -1 or -2
   on a bad reply. */
STATIC int assignAddresses_8c04a534(void) {
    Sint8 cmd[2];
    JvsFrame *reply;
    int i;
    int node;

    waitTwoVSyncs_8c04a50a();
    FUN_8c048fb8();
    waitTwoVSyncs_8c04a50a();
    FUN_8c048fb8();
    for (i = 0; i < 120; i++) {
        njWaitVSync();
    }
    for (node = 1; node <= 31; node++) {
        cmd[0] = (Sint8) 0xf1;
        cmd[1] = node;
        waitTwoVSyncs_8c04a50a();
        FUN_8c049032(0, 0xff, 2, cmd);
        waitTwoVSyncs_8c04a50a();
        FUN_8c0490c0(0);
        waitTwoVSyncs_8c04a50a();
        reply = FUN_8c0490f6(0);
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
STATIC int identifyBoard_8c04a608(int node) {
    JvsFrame *reply;
    Uint8 cmd[16];
    JvsBoard *board = &var_boards_8c253608[node];
    Sint8 *src;
    Uint8 *poll;
    int i;
    int ok;
    int code;
    int a;
    int b;
    int c;

    cmd[0] = 0x10;
    waitTwoVSyncs_8c04a50a();
    FUN_8c049032(0, node, 1, cmd);
    waitTwoVSyncs_8c04a50a();
    FUN_8c0490c0(0);
    waitTwoVSyncs_8c04a50a();
    reply = FUN_8c0490f6(0);
    ok = checkReply_8c049f98(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        for (i = 0; i < reply->length_0x07 - 3; i++) {
            var_boards_8c253608[node].name_0x04[i] = *src++;
        }
    }
    cmd[0] = 0x11;
    waitTwoVSyncs_8c04a50a();
    FUN_8c049032(0, node, 1, cmd);
    waitTwoVSyncs_8c04a50a();
    FUN_8c0490c0(0);
    waitTwoVSyncs_8c04a50a();
    reply = FUN_8c0490f6(0);
    ok = checkReply_8c049f98(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        var_boards_8c253608[node].cmdRev_0x84 = *src;
    }
    cmd[0] = 0x12;
    waitTwoVSyncs_8c04a50a();
    FUN_8c049032(0, node, 1, cmd);
    waitTwoVSyncs_8c04a50a();
    FUN_8c0490c0(0);
    waitTwoVSyncs_8c04a50a();
    reply = FUN_8c0490f6(0);
    ok = checkReply_8c049f98(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        var_boards_8c253608[node].jvsRev_0x85 = *src;
    }
    cmd[0] = 0x13;
    waitTwoVSyncs_8c04a50a();
    FUN_8c049032(0, node, 1, cmd);
    waitTwoVSyncs_8c04a50a();
    FUN_8c0490c0(0);
    waitTwoVSyncs_8c04a50a();
    reply = FUN_8c0490f6(0);
    ok = checkReply_8c049f98(node, board, reply);
    if (!ok) {
        return ok;
    } else {
        src = &reply->payload_0x09[1];
        var_boards_8c253608[node].commRev_0x86 = *src;
    }
    cmd[0] = 0x14;
    waitTwoVSyncs_8c04a50a();
    FUN_8c049032(0, node, 1, cmd);
    waitTwoVSyncs_8c04a50a();
    FUN_8c0490c0(0);
    waitTwoVSyncs_8c04a50a();
    reply = FUN_8c0490f6(0);
    ok = checkReply_8c049f98(node, board, reply);
    if (!ok) {
        return ok;
    }

    poll = var_pollCmds_8c260d20[node];
    for (i = 0; i < 0x20; i++) {
        *poll++ = 0;
    }
    poll = var_pollCmds_8c260d20[node];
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
            var_boards_8c253608[node].switchInfo_0x94[0] = a;
            var_boards_8c253608[node].switchInfo_0x94[1] = b;
            if (b == 0) {
                b = 0;
            } else {
                b = (b - 1) / 8 + 1;
            }
            var_boards_8c253608[node].switchInfo_0x94[2] = b;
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
            var_boards_8c253608[node].coinSlots_0x97 = a;
            if (a != 0) {
                *poll++ = 0x21;
                *poll++ = a;
            }
            break;
        case 3:
            var_boards_8c253608[node].analogs_0x98 = a;
            if (a != 0) {
                *poll++ = 0x22;
                *poll++ = a;
            }
            break;
        case 4:
            var_boards_8c253608[node].rotaries_0x99 = a;
            if (a != 0) {
                *poll++ = 0x23;
                *poll++ = a;
            }
            break;
        case 5:
            var_boards_8c253608[node].keycode_0x9a = 1;
            *poll++ = 0x24;
            break;
        case 6:
            var_boards_8c253608[node].screenX_0x9b = a;
            var_boards_8c253608[node].screenY_0x9c = b;
            var_boards_8c253608[node].screenChannels_0x9d = c;
            if (a != 0 && b != 0 && c != 0) {
                *poll++ = 0x25;
                *poll++ = 1;
            }
            break;
        case 0x10:
            var_boards_8c253608[node].cardSlots_0x9e = a;
            break;
        case 0x11:
            var_boards_8c253608[node].hoppers_0x9f = a;
            if (a != 0) {
                *poll++ = 0x2e;
                *poll++ = a;
            }
            break;
        case 0x12:
            var_boards_8c253608[node].outputs_0xa0 = a;
            break;
        case 0x14:
            var_boards_8c253608[node].displayColumns_0xa2 = a;
            var_boards_8c253608[node].displayLines_0xa3 = b;
            break;
        case 0x15:
            var_boards_8c253608[node].backup_0xa4 = 1;
            break;
        default:
            break;
        }
    }
    var_pollCmdsLen_8c260ca4[node] = poll - var_pollCmds_8c260d20[node];
    return 1;
}

void JvsInit_8c04a960(void) {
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

    var_newCoins_8c2620fc = 0;
    var_badReplies_8c2604dc = 0;
    var_parseErrors_8c2604e0 = 0;
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        for (j = 0; j < 8; j++) {
            var_statusErrors_8c2604e4[i][j] = 0;
            var_reportErrors_8c2608c4[i][j] = 0;
        }
    }
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        for (j = 0; j < 4; j++) {
            var_coinCounts_8c261d1c[i][j] = 0;
            var_coinResetting_8c261f0c[i][j] = -1;
        }
    }
    var_pollBoard_8c253604 = 0;
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        n = sizeof(JvsBoard);
        p = (Uint8 *) &var_boards_8c253608[i];
        while (n--) {
            *p++ = 0;
        }
        var_boards_8c253608[i].node_0x00 = i;
        var_pollCmdsLen_8c260ca4[i] = 0;
        var_queuedLen_8c261100[i] = 0;
        for (j = 0; j < 0x100; j++) {
            var_replyOffsets_8c2588dc[i][j] = -1;
        }
    }
    for (i = 0; i < JVS_MAX_BOARDS; i++) {
        n = 0x200;
        p = &var_replies_8c254adc[i][0];
        while (n--) {
            *p++ = 0;
        }
    }

    /* up to 3 times while it succeeds */
    for (i = 0; i < 3; i++) {
        boards = assignAddresses_8c04a534();
        if (boards < 1) {
            break;
        }
    }
    if (boards < 1) {
        var_boardCount_8c253600 = 0;
    } else {
        var_boardCount_8c253600 = boards;
    }
    for (i = 1; i <= boards; i++) {
        for (j = 0; j < 10; j++) {
            ok = identifyBoard_8c04a608(i);
            if (ok == 1) {
                break;
            }
        }
    }
    for (i = 1; i <= boards; i++) {
        if (var_pollCmdsLen_8c260ca4[i] != 0) {
            waitTwoVSyncs_8c04a50a();
            FUN_8c0492be(i, var_pollCmdsLen_8c260ca4[i], var_pollCmds_8c260d20[i]);
            waitTwoVSyncs_8c04a50a();
            recordSent_8c049e52(i, 0, NULL);
            FUN_8c049326(0, i, 0, NULL);
        }
    }
    if (boards < 1) {
        FUN_8c04b798();
        waitTwoVSyncs_8c04a50a();
        FUN_8c04b554(0, &bits, coins);
    } else {
        waitTwoVSyncs_8c04a50a();
        JvsPollSync_8c04a27a(1, &bits, coins);
        waitTwoVSyncs_8c04a50a();
        JvsPollSync_8c04a27a(1, &bits, coins);
        waitTwoVSyncs_8c04a50a();
    }
}
