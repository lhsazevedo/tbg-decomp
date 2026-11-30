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

/* NLA_SYSTEM_FLAG (nlam.h): the country, the advertise sound (cabinet's
   volumes), the monitor type, the display mode and the game ID. */
typedef struct {
    int field_0x00;
    int field_0x04;
    int field_0x08;
    int field_0x0c;
    Uint8 gameId_0x10[4];
} SystemSettings;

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

/* the boot ROM's services, through the table nlaLoadBootService sets */
void nlaLoadBootService(void);
void nlaLoadBootServiceDebug(Uint32 *src);
void nlaInitCreditData(void *conf, void *work, void *backup, void *status);
int nlaCredirServiceModeChange(int mode);
int nlaCreditProcess(void *conf, void *work, void *status, Uint32 bits, Uint32 *coins, void *backup);
int nlaGetTestModeCount(void);
void nlaSetTestModeCount(int count);
void nlaJumpGameMode(void);
void nlaJumpTestMode(void);
void nlaJumpGameTestMode(void);
Uint32 nlaGetBootFuncitonAddress(int i);
void nlaJumpMultiGame(void);
void nlaLoadProgramMultiSlave(void);
void nlaGetSerialID(char *mainId, char *romId);

/* the cartridge ROM */
void nlaROMWaitInit(int speed);
int nlaGetROMDMAStatus(void);
int nlaROMTypeSet(int type, int bank);
void nlaReadROM(Uint32 src, Uint16 *dst, Uint32 size);
void nlaReadROMDMA(Uint32 src, void *dst, Uint32 size, int flag);
int nlaCheckWaitROMDMA(void);
Uint32 nlaGetROMCRC(Uint32 src, Uint32 size, char *buf, Uint32 bufSize);

/* Loads the MIE's firmware over Maple. */
void FUN_8c0487f8(void);
float nlaVersionInfo(void);

/* the system */
int nlaCreditConfForce(int max, int cabi, int type, int num, int coinrate1, int coinrate2, int bonusadd,
                       int creditrate, int start, int conti);
int nlaSetSystemFlagForce(int country, int soundflag, int monitor, int display);
SystemSettings *nlaGetSystemFlag(void);
int nlaCheckReleaseBootROM(void);
Uint32 nlaGetTotalTime(void);
void nlaInitSystemBoot(int country, int boot);
void nlaInitSystem(void);
void nlaInitSystemNoBoot(void);
void nlaGetBootFlag(void);

/* the JVS link (jvs's) */
void nlaJAMMAResetRequest(void);
int nlaJAMMARequest(int id, int node, int bytes, char *command);
void nlaJAMMAAcknowledgeRequest(int id);
void *nlaJAMMAAcknowledge(int id);
void *nlaJAMMAAcknowledge2(int id, int node, int bytes, char *command);
void *nlaJAMMAAcknowledge2Double(int id, int nodes, int bytes, char *command);
int nlaJAMMAAutoCommandEntry(int node, int bytes, char *command);
int nlaJAMMAAutoCommandHeadRequest(int id, int node, int bytes, char *command);
int nlaOldJAMMAAccess(void);

/* the backups */
void nlaGetBackupData(void *buffer);
void nlaBackupSystemDataClear(void);
void nlaBackupClear(void);
int nlaInitUserBackup(int size, void *sdram);
int nlaInitUserEEPROM(int size, void *sdram);
void nlaUpdateUserBackup(void);
void nlaUpdateUserEEPROM(void);
void nlaUpdateUserBackupPart(Uint32 offset, Uint32 size);
int nlaCheckUserBackupArea(void);
int nlaCheckUserEEPROMArea(void);
void nlaPutLED(Uint8 led);

/* the credits (coin's) */
void *nlaGetCreditConf(void);
void nlaGetCreditData(CreditInfo *info);
void nlaGetCreditDataP(CreditInfo *info);
int nlaGetCreditSound(void);
void nlaChangeCreditSequence(int pl, int sequence);
int nlaCheckCreditEnough(int pl, int sequence);
void nlaInTestMode(void);
void nlaExitTestMode(void);
Uint32 *nlaGetCoinMeterCount(void);
int nlaCreditServiceRoutine(Uint32 bits, Uint32 *coins);
void nlaUpdateTotalTime(void);
void nlaUpdateCreditData(void);

#endif /* _0475C4_H */
