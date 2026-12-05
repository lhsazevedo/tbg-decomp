/* 8c049b60: libjamma's nlacred.c (NAOMI SDK): the coin chutes and counters. */
#ifndef _049B60_COIN_H
#define _049B60_COIN_H

#include "version.h"

#ifdef NAOMI_RUN_ARCADE_IO
void nlaJAMMACreditInit(void);
/* GameMain's first and last I/O calls each frame. */
void nlaVblankFunction(void);
void nlaUpdateSystemBackup(void);
#endif

#endif /* _049B60_COIN_H */
