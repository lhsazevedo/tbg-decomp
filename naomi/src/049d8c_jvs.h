/* 8c049d8c: libjamma's nlajamma.c (NAOMI SDK), the JVS I/O boards:
   addressing, identification and the switch and coin polls. */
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

extern int nlaJAMMANodes;
extern int nlaJAMMAPrimaryNode;
extern JvsBoard nlaJAMMAInfo[JVS_MAX_BOARDS];
extern Uint8 nlaJAMMAInput[JVS_MAX_BOARDS][0x200];
/* each command's report in nlaJAMMAInput, or -1 */
extern int nlaJAMMAAcknowledgeIndex[JVS_MAX_BOARDS][0x100];
extern int nlaJAMMAErrorAcknowledge;
extern int nlaJAMMAErrorReport;
extern int nlaJAMMAAcknowError[JVS_MAX_BOARDS][8];
extern int nlaJAMMAStatusError[JVS_MAX_BOARDS][8];
extern int nlaJAMMAAutoCommandBytes[JVS_MAX_BOARDS];
extern Uint8 nlaJAMMAAutoCommand[JVS_MAX_BOARDS][0x20];
extern int nlaJAMMAAddCommandBytes[JVS_MAX_BOARDS];
extern Uint8 nlaJAMMAAddCommand[JVS_MAX_BOARDS][0x20];
extern Uint8 nlaJAMMARecentAutoCommand[JVS_MAX_BOARDS][0x40];
extern int nlaJAMMACoinOld[JVS_MAX_BOARDS][4];
extern int nlaJAMMACoinFlg[JVS_MAX_BOARDS][4];
extern int nlaSystemBackupUpdateFlag;
extern int nlaJAMMAAckBytes;
extern Uint8 addcmd[0x10];

void nlaJAMMAKeepCommandTail(int node, int len, Uint8 *cmds);
void nlaJAMMAReadNoWait(int node, int *bits, Uint32 *coins);
void nlaJAMMARead(int node, int *bits, Uint32 *coins);
void nlaJAMMAReadDoubleNoWait(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2);
void nlaJAMMAReadDouble(int node, int *bits, Uint32 *coins, int node2, int *bits2, Uint32 *coins2);
void nlaJAMMASetPrimaryNode(int node);
void nlaJAMMAInit(void);

#endif /* _049D8C_JVS_H */
