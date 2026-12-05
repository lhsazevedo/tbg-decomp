/* 8c0475c4: libam's nlam (NAOMI SDK). */
#ifndef _0475C4_H
#define _0475C4_H

#include <shinobi.h>

extern Uint8 nlaInput6149[16];

/* NLA_SYSTEM_FLAG (nlam.h): the country, the advertise sound (cabinet's
   volumes), the monitor type, the display mode and the game ID. */
typedef struct {
    int field_0x00;
    int field_0x04;
    int field_0x08;
    int field_0x0c;
    Uint8 gameId_0x10[4];
} SystemSettings;

/* NLA_CREDIT_INFO (nlam.h), the coin library's credit state. */
typedef struct {
    Uint32 credit_0x00;
    /* coins toward the next credit, of baseRate_0x08 */
    Uint32 remain_0x04;
    Uint32 baseRate_0x08;
    /* 0 none, 1 some, 2 enough to start */
    int status_0x0c;
} CreditData;

typedef struct {
    CreditData player_0x00[4];
    int coinFlag_0x40; /* 1: free play */
    int chuteType_0x44;
    Uint32 chute_0x48;
    Uint32 sequence_0x4c[8];
} CreditInfo;

void nlaGetSerialID(char *mainId, char *romId);
int nlaGetTestModeCount(void);
void nlaJumpTestMode(void);
void nlaReadROM(Uint32 src, Uint16 *dst, Uint32 size);
/* Loads the MIE's firmware over Maple. */
void FUN_8c0487f8(void);
SystemSettings *nlaGetSystemFlag(void);
Uint32 nlaGetTotalTime(void);
void nlaInitSystem(void);
int nlaOldJAMMAAccess(void);
int nlaInitUserBackup(int size, void *sdram);
void nlaUpdateUserBackup(void);
int nlaCheckUserBackupArea(void);
void nlaGetCreditData(CreditInfo *info);
int nlaGetCreditSound(void);
int nlaCheckCreditEnough(int pl, int sequence);

#endif /* _0475C4_H */
