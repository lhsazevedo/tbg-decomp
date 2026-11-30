/* @library */
/* 8c049b60: libjamma's nlacred.c. */
#include <shinobi.h>
#include "includes.h"
#include "0475c4.h"
#include "049b60_coin.h"
#include "049d8c_jvs.h"
#include "04b554.h"

/* ====================
 * Non-initialized Globals
 * ====================
 */

/* frames left of each counter's pulse: on above 6, then off */
STATIC int meterCount[4];
STATIC int nlaCoinSwitch1;
STATIC int nlaCoinSwitch2;
STATIC int vblankTime;

/* ====================
 * Functions
 * ====================
 */

void nlaJAMMACreditInit(void) {
    int i;

    nlaCoinSwitch1 = 0;
    nlaCoinSwitch2 = 0;
    for (i = 0; i < 4; i++) {
        meterCount[i] = 0;
    }
}

STATIC void nlaOldJAMMACoinCounter(void) {
    Uint32 *requests = nlaGetCoinMeterCount();
    int i;

    nlaOutput6149PortD = 0;
    for (i = 0; i < 4; i++) {
        if (meterCount[i] > 6) {
            nlaOutput6149PortD |= 1 << i;
            meterCount[i]--;
        } else if (meterCount[i] > 0) {
            meterCount[i]--;
            requests[i] = 0;
        } else if (requests[i] != 0) {
            meterCount[i] = 12;
        }
    }
}

void nlaVblankFunction(void) {
    int i;
    Uint32 coins[4];
    Uint32 coins2[4];

    for (i = 0; i < 4; i++) {
        coins[i] = 0;
        coins2[i] = 0;
    }
    if (nlaJAMMANodes == 0) {
        nlaJAMMAOldRead(0, &nlaCoinSwitch1, coins);
    } else if (nlaJAMMANodes == 1) {
        nlaJAMMARead(1, &nlaCoinSwitch1, coins);
    } else if (nlaJAMMANodes == 2) {
        nlaJAMMAReadDouble(2, &nlaCoinSwitch1, coins, 1, &nlaCoinSwitch2, coins2);
        nlaCoinSwitch1 &= 0x10;
        nlaCoinSwitch2 &= 0x10;
        nlaCoinSwitch1 |= nlaCoinSwitch2 << 1;
        coins[1] = coins2[0];
        coins[2] = 0;
        coins[3] = 0;
    } else {
        nlaJAMMAReadNoWait(nlaJAMMAPrimaryNode, &nlaCoinSwitch1, coins);
    }
    if (nlaTestMode == 0) {
        nlaSystemBackupUpdateFlag += nlaCreditServiceRoutine(nlaCoinSwitch1, coins);
        nlaOldJAMMACoinCounter();
    }
}

void nlaUpdateSystemBackup(void) {
    int imask;
    int busy;

    if (nlaTestMode != 0) {
        return;
    }
    if (nlaSystemBackupUpdateFlag != 0) {
        busy = nlaGetROMDMAStatus();
        if (busy == 0) {
            imask = get_imask();
            set_imask(15);
            nlaUpdateCreditData();
            nlaSystemBackupUpdateFlag = 0;
            set_imask(imask);
        }
    }
    vblankTime++;
    if ((vblankTime & 15) == 0) {
        busy = nlaGetROMDMAStatus();
        if (busy == 0) {
            nlaUpdateTotalTime();
        } else {
            vblankTime = 15;
        }
    }
}
