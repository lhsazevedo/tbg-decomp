/* 8c049d8c: NAOMI-only, the JVS I/O boards: addressing, identification and
   the switch and coin polls. */
#ifndef _049D8C_JVS_H
#define _049D8C_JVS_H

#include <shinobi.h>

#define JVS_MAX_BOARDS 31

/* A board's identification and feature check. */
typedef struct {
    int node_0x00;
    char name_0x04[0x80];
    Uint8 cmdRev_0x84;
    Uint8 jvsRev_0x85;
    Uint8 commRev_0x86;
    /* set by a bad reply */
    int replyError_0x88;
    /* set by a bad reply, or one whose reports do not parse */
    int parseError_0x8c;
    /* the coin conditions seen (bits 15-14 of a slot) */
    int coinCondition_0x90;
    /* players, then switches and bytes per player */
    Uint8 switchInfo_0x94[3];
    Uint8 coinSlots_0x97;
    Uint8 analogs_0x98;
    Uint8 rotaries_0x99;
    Uint8 keycode_0x9a;
    Uint8 screenX_0x9b;
    Uint8 screenY_0x9c;
    Uint8 screenChannels_0x9d;
    Uint8 cardSlots_0x9e;
    Uint8 hoppers_0x9f;
    Uint8 outputs_0xa0;
    Uint8 field_0xa1;
    Uint8 displayColumns_0xa2;
    Uint8 displayLines_0xa3;
    Uint8 backup_0xa4;
    Uint8 field_0xa5[7];
} JvsBoard;

/* A reply frame from 0475c4: its header, then the JVS status and each
   command's report and data. */
typedef struct {
    Sint8 field_0x00;
    /* 0x8e once every board has an address */
    Sint8 sense_0x01;
    Sint8 node_0x02;
    Sint8 error_0x03;
    Sint8 size_0x04;
    Sint8 field_0x05;
    Sint8 field_0x06;
    /* the JVS length: status, payload and checksum */
    Sint8 length_0x07;
    Sint8 status_0x08;
    Sint8 payload_0x09[1];
} JvsFrame;

/* Walks a reply's payload with the commands that asked for it; a handler
   consumes one command and its report. */
typedef struct {
    int replyLeft_0x00;
    int cmdLeft_0x04;
    Uint8 *cmd_0x08;
    Uint8 *reply_0x0c;
} JvsCursor;

extern int var_boardCount_8c253600;
extern int var_pollBoard_8c253604;
extern JvsBoard var_boards_8c253608[JVS_MAX_BOARDS];
extern Uint8 var_replies_8c254adc[JVS_MAX_BOARDS][0x200];
/* each command's report in var_replies, or -1 */
extern int var_replyOffsets_8c2588dc[JVS_MAX_BOARDS][0x100];
extern int var_badReplies_8c2604dc;
extern int var_parseErrors_8c2604e0;
extern int var_statusErrors_8c2604e4[JVS_MAX_BOARDS][8];
extern int var_reportErrors_8c2608c4[JVS_MAX_BOARDS][8];
extern int var_pollCmdsLen_8c260ca4[JVS_MAX_BOARDS];
extern Uint8 var_pollCmds_8c260d20[JVS_MAX_BOARDS][0x20];
extern int var_queuedLen_8c261100[JVS_MAX_BOARDS];
extern Uint8 var_queued_8c26117c[JVS_MAX_BOARDS][0x20];
extern Uint8 var_sentCmds_8c26155c[JVS_MAX_BOARDS][0x40];
extern int var_coinCounts_8c261d1c[JVS_MAX_BOARDS][4];
extern int var_coinResetting_8c261f0c[JVS_MAX_BOARDS][4];
extern int var_newCoins_8c2620fc;
extern int var_replyLen_8c262100;
extern Uint8 var_dualRequest_8c262104[0x10];

void JvsRecordSentPollFirst_8c049e02(int node, int len, Uint8 *cmds);
void JvsPoll_8c04a200(int node, int *bits, Uint32 *coins);
void JvsPollSync_8c04a27a(int node, int *bits, Uint32 *coins);
void JvsPollDual_8c04a3b0(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2);
void JvsPollDualSync_8c04a45c(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2);
void JvsSetPollBoard_8c04a504(int node);
void JvsInit_8c04a960(void);

#endif /* _049D8C_JVS_H */
