/* 8c0475c4: libam's nlam (NAOMI SDK). */
#ifndef _0475C4_H
#define _0475C4_H

#include <shinobi.h>
#include "version.h"

/* B, in address order (the unit's B layout follows it) */
/* the 6149 I/O chip's input ports */
extern Uint8 nlaInput6149[16];
extern Uint8 nlaOutput6149PortD;
extern Uint8 nlaOutput6149PortE;
extern Uint8 nlaOutput6149PortF;
extern Uint8 nlaOutput6149DirC;
extern int nlaTestMode;

#if NAOMI_CHANGE_ATTRACT_GUIDE
int nlaCheckCreditEnough(int arg0, int arg1);
#endif

/* A word of the system's; GameInit seeds the random numbers with it. */
int FUN_8c048f4c(void);

/* coin's */
int nlaGetROMDMAStatus(void);
Uint32 *nlaGetCoinMeterCount(void);
int nlaCreditServiceRoutine(Uint32 bits, Uint32 *coins);
void nlaUpdateTotalTime(void);
void nlaUpdateCreditData(void);

/* jvs's: the JVS link (port, node, length, data) */
void nlaJAMMAResetRequest(void);
void nlaJAMMARequest(int port, int node, int len, void *data);
void nlaJAMMAAcknowledgeRequest(int port);
void *nlaJAMMAAcknowledge(int port);
void *nlaJAMMAAcknowledge2(int port, int node, int len, void *data);
void *nlaJAMMAAcknowledge2Double(int port, int count, int len, void *data);
void nlaJAMMAAutoCommandEntry(int node, int len, void *data);
void nlaJAMMAAutoCommandHeadRequest(int port, int node, int len, void *data);

/* cabinet's */
int nlaGetTestModeCount(void);
void nlaJumpTestMode(void);
void nlaGetSerialID(char *mainId, char *romId);
void nlaReadROM(Uint32 src, Uint16 *dst, Uint32 size);
/* Loads the MIE's firmware over Maple. */
void FUN_8c0487f8(void);

/* the boot ROM's services, through the table nlaLoadBootService sets */
void nlaLoadBootService(void);
void nlaLoadBootServiceDebug(Uint32 *src);
void nlaInitCreditData(void);
int nlaCredirServiceModeChange(void);
int nlaCreditProcess(int a, int b, int c, int d, int e, int f);
void nlaSetTestModeCount(int count);
void nlaJumpGameMode(void);
void nlaJumpGameTestMode(void);
Uint32 nlaGetBootFuncitonAddress(int i);
void nlaJumpMultiGame(void);
void nlaLoadProgramMultiSlave(void);

/* the cartridge ROM */
void nlaROMWaitInit(int speed);
int nlaROMTypeSet(int type, int bank);
void nlaReadROMDMA(Uint32 src, void *dst, Uint32 size, int flag);
int nlaCheckWaitROMDMA(void);
Uint32 nlaGetROMCRC(Uint32 src, Uint32 size, char *buf, Uint32 bufSize);

float nlaVersionInfo(void);
/* The system's settings; field_0x04 is a sound mode (cabinet's volumes). */
typedef struct {
    int field_0x00;
    int field_0x04;
} SystemSettings;

SystemSettings *FUN_8c048f02(void);
void nlaOldJAMMAAccess(void);
void nlaInitSystem(void);
int nlaInitUserBackup(int size, void *dst);
void nlaUpdateUserBackup(void);
void FUN_8c049870(void);
/* NLA_CREDIT_INFO (nlam.h), the coin library's credit state. The SDK types
   the counts unsigned; the game compares them signed. */
typedef struct {
    int credit_0x00;
    /* coins toward the next credit, of baseRate_0x08 */
    int remain_0x04;
    int baseRate_0x08;
    /* 0 none, 1 some, 2 enough to start */
    int status_0x0c;
} CreditData;

typedef struct {
    CreditData player_0x00[4];
    int coinFlag_0x40; /* 1: free play */
    int chuteType_0x44;
    int chute_0x48;
    int sequence_0x4c[8];
} CreditInfo;

void nlaGetCreditData(CreditInfo *info);
int nlaGetCreditSound(void);

#endif /* _0475C4_H */
