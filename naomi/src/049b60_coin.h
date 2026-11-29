/* 8c049b60: NAOMI-only, the coin chutes and counters. */
#ifndef _049B60_COIN_H
#define _049B60_COIN_H

#include "version.h"

#if NAOMI_CHANGE_ARCADE_IO
void CoinInit_8c049b60(void);
/* GameMain's first and last I/O calls each frame. */
void CoinUpdate_8c049bf0(void);
void CoinSave_8c049cec(void);
#endif

#endif /* _049B60_COIN_H */
