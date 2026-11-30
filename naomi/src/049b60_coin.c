/* @unit Coin */
/* 8c049b60: NAOMI-only. */
#include <shinobi.h>
#include "includes.h"
#include "0475c4.h"
#include "049b60_coin.h"
#include "049d8c_jvs.h"
#include "04b1ac.h"

/* ====================
 * Non-initialized Globals
 * ====================
 */

/* frames left of each counter's pulse: on above 6, then off */
STATIC int var_counterPulses_8c2535e4[4];
STATIC int var_coinBits_8c2535f4;
STATIC int var_coinBits2_8c2535f8;
STATIC int var_clockFrame_8c2535fc;

/* ====================
 * Functions
 * ====================
 */

void CoinInit_8c049b60(void) {
    int i;

    var_coinBits_8c2535f4 = 0;
    var_coinBits2_8c2535f8 = 0;
    for (i = 0; i < 4; i++) {
        var_counterPulses_8c2535e4[i] = 0;
    }
}

STATIC void pulseCounters_8c049b7e(void) {
    Uint32 *requests = FUN_8c049ad4();
    int i;

    var_8c25266c = 0;
    for (i = 0; i < 4; i++) {
        if (var_counterPulses_8c2535e4[i] > 6) {
            var_8c25266c |= 1 << i;
            var_counterPulses_8c2535e4[i]--;
        } else if (var_counterPulses_8c2535e4[i] > 0) {
            var_counterPulses_8c2535e4[i]--;
            requests[i] = 0;
        } else if (requests[i] != 0) {
            var_counterPulses_8c2535e4[i] = 12;
        }
    }
}

void CoinUpdate_8c049bf0(void) {
    int i;
    Uint32 coins[4];
    Uint32 coins2[4];

    for (i = 0; i < 4; i++) {
        coins[i] = 0;
        coins2[i] = 0;
    }
    if (var_boardCount_8c253600 == 0) {
        FUN_8c04b554(0, &var_coinBits_8c2535f4, coins);
    } else if (var_boardCount_8c253600 == 1) {
        JvsPollSync_8c04a27a(1, &var_coinBits_8c2535f4, coins);
    } else if (var_boardCount_8c253600 == 2) {
        JvsPollDualSync_8c04a45c(2, &var_coinBits_8c2535f4, coins, 1, &var_coinBits2_8c2535f8, coins2);
        var_coinBits_8c2535f4 &= 0x10;
        var_coinBits2_8c2535f8 &= 0x10;
        var_coinBits_8c2535f4 |= var_coinBits2_8c2535f8 << 1;
        coins[1] = coins2[0];
        coins[2] = 0;
        coins[3] = 0;
    } else {
        JvsPoll_8c04a200(var_pollBoard_8c253604, &var_coinBits_8c2535f4, coins);
    }
    if (var_8c252670 == 0) {
        var_newCoins_8c2620fc += FUN_8c049ada(var_coinBits_8c2535f4, coins);
        pulseCounters_8c049b7e();
    }
}

void CoinSave_8c049cec(void) {
    int imask;
    int busy;

    if (var_8c252670 != 0) {
        return;
    }
    if (var_newCoins_8c2620fc != 0) {
        busy = FUN_8c048222();
        if (busy == 0) {
            imask = get_imask();
            set_imask(15);
            FUN_8c049b22();
            var_newCoins_8c2620fc = 0;
            set_imask(imask);
        }
    }
    var_clockFrame_8c2535fc++;
    if ((var_clockFrame_8c2535fc & 15) == 0) {
        busy = FUN_8c048222();
        if (busy == 0) {
            FUN_8c049afe();
        } else {
            var_clockFrame_8c2535fc = 15;
        }
    }
}
