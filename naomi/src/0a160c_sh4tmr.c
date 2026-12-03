/* @library */
/* 8c0a160c: Shinobi's SH4TMR_.C (SG_SYTMR), the low-level timer library. */
#include <shinobi.h>
#include <sg_int.h>
#include "includes.h"
#include "0a160c_sh4tmr.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define COUNT_CLOCK_P4 8
#define COUNT_CLOCK_P16 32
#define COUNT_CLOCK_P64 128
#define COUNT_CLOCK_P256 512
#define COUNT_CLOCK_P1024 2048

/* TMU */
#define REG_TOCR (*(volatile char *)0xffd80000)
#define REG_TSTR (*(volatile char *)0xffd80004)
#define REG_TCOR0 (*(volatile long *)0xffd80008)
#define REG_TCNT0 (*(volatile long *)0xffd8000c)
#define REG_TCR0 (*(volatile short *)0xffd80010)
#define REG_TCOR1 (*(volatile long *)0xffd80014)
#define REG_TCNT1 (*(volatile long *)0xffd80018)
#define REG_TCR1 (*(volatile short *)0xffd8001c)
#define REG_TCOR2 (*(volatile long *)0xffd80020)
#define REG_TCNT2 (*(volatile long *)0xffd80024)
#define REG_TCR2 (*(volatile short *)0xffd80028)

/* TSTR */
#define TSTR_0 (1 << 0)
#define TSTR_1 (1 << 1)
#define TSTR_2 (1 << 2)
/* TCR */
#define UNIE (1 << 5)
#define UNF (1 << 8)

/* INTC */
#define REG_INTC_IPRA (*(volatile short *)0xffd00004)
#define IPRA_TMU1 (0x0f00)
#define IPRA_TMU2 (0x00f0)

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC void (*syTmrUser_handler1)(void *);
STATIC void *syTmrUser_param1;
STATIC void (*syTmrUser_handler2)(void *);
STATIC void *syTmrUser_param2;

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const sygTmrBuild = "\nsyTmr Ver 1.04 Build:Apr 26 1999 14:43:51\n";

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void syTmrInt1Handler(void);
STATIC void syTmrInt2Handler(void);

/* ====================
 * Functions
 * ====================
 */

void syTmrInit(void) {
    REG_TOCR = 0;
    REG_TSTR &= ~TSTR_0;
    REG_TCR0 = 0 | SYD_TMR_CLOCK_P64;
    REG_TCOR0 = 0xffffffffL;
    REG_TCNT0 = 0xffffffffL;
    REG_TSTR |= TSTR_0;
}

/* TMU0 counts down from 0xffffffff */
Uint32 syTmrGetCount(void) {
    return 0xffffffffUL - (unsigned long)REG_TCNT0;
}

Uint32 syTmrDiffCount(unsigned long count1, unsigned long count2) {
    return count2 - count1;
}

/* 1.28 us a count */
Uint32 syTmrCountToMicro(unsigned long count) {
    return count / 100 * COUNT_CLOCK_P64 + count % 100 * COUNT_CLOCK_P64 / 100;
}

Uint32 syTmrMicroToCount(unsigned long micro) {
    return micro / COUNT_CLOCK_P64 * 100 + micro % COUNT_CLOCK_P64 * 100 / COUNT_CLOCK_P64;
}

Sint32 syTmrInt1Set(unsigned long count, void (*callback)(void *), void *param) {
    return syTmrInt1SetEx(count, callback, param, SYD_TMR_CLOCK_P64);
}

/* Without a callback, waits out the count instead */
Sint32 syTmrInt1SetEx(unsigned long count, void (*callback)(void *), void *param, SY_TMR_CLOCK clock) {
    if (REG_TSTR & TSTR_1) {
        return SYD_TMR_ERR_EXIST;
    }

    REG_TOCR = 0;
    REG_TSTR &= ~TSTR_1;
    REG_TCR1 = clock;
    if ((void (*)(void *))NULL != callback) {
        USER_VECT(SYD_INT_EVENT_TUNI1) = (long)syTmrInt1Handler;
        syTmrUser_handler1 = callback;
        syTmrUser_param1 = param;
        REG_TCR1 |= UNIE;
        REG_INTC_IPRA = (REG_INTC_IPRA & 0xf0ff) | IPRA_TMU1;
        REG_TCR1 &= ~UNF;
    }
    REG_TCOR1 = count;
    REG_TCNT1 = count;
    REG_TSTR |= TSTR_1;

    if ((void (*)(void *))NULL == callback) {
        while (!(REG_TCR1 & UNF));
        REG_TSTR &= ~TSTR_1;
        REG_TCR1 &= ~UNF;
    }

    return SYD_TMR_ERR_OK;
}

void syTmrInt1Cancel(void) {
    REG_TSTR &= ~TSTR_1;
    REG_TCR1 &= ~UNIE;
}

STATIC void syTmrInt1Handler(void) {
    REG_TSTR &= ~TSTR_1;
    REG_TCR1 &= ~UNIE;
    REG_TCR1 &= ~UNF;
    (*syTmrUser_handler1)(syTmrUser_param1);
}

STATIC void syTmrInt2Handler(void) {
    REG_TSTR &= ~TSTR_2;
    REG_TCR2 &= ~UNIE;
    REG_TCR2 &= ~UNF;
    (*syTmrUser_handler2)(syTmrUser_param2);
}

void syTmrGenStart(void) {
    REG_TOCR = 0;
    REG_TSTR |= TSTR_2;
}

void syTmrGenStop(void) {
    REG_TSTR &= ~TSTR_2;
}

/* Without a callback, runs TMU2 once and waits it out */
void syTmrGenSetInt(void (*callback)(void *), void *param) {
    unsigned char save_reg;

    save_reg = REG_TSTR;
    REG_TSTR &= ~TSTR_2;

    if ((void (*)(void *))NULL != callback) {
        USER_VECT(SYD_INT_EVENT_TUNI2) = (long)syTmrInt2Handler;
        syTmrUser_handler2 = callback;
        syTmrUser_param2 = param;
        REG_TCR2 |= UNIE;
        REG_INTC_IPRA = (REG_INTC_IPRA & 0xff0f) | IPRA_TMU2;
        REG_TCR2 &= ~UNF;
    }

    REG_TSTR = save_reg;

    if ((void (*)(void *))NULL == callback) {
        REG_TOCR = 0;
        REG_TSTR |= TSTR_2;

        while (!(REG_TCR2 & UNF));

        REG_TSTR &= ~TSTR_2;
        REG_TCR2 &= ~UNF;
    }
}

void syTmrGenCancelInt(void) {
    unsigned char save_reg;

    save_reg = REG_TSTR;
    REG_TSTR &= ~TSTR_2;
    REG_TCR2 &= ~UNIE;
    REG_TSTR = save_reg;
}

void syTmrGenSetClock(SY_TMR_CLOCK clock) {
    unsigned char save_reg;

    if ((clock != SYD_TMR_CLOCK_P4) &&
        (clock != SYD_TMR_CLOCK_P16) &&
        (clock != SYD_TMR_CLOCK_P64) &&
        (clock != SYD_TMR_CLOCK_P256) &&
        (clock != SYD_TMR_CLOCK_P1024)) {
        clock = SYD_TMR_CLOCK_P64;
    }

    save_reg = REG_TSTR;
    REG_TSTR &= ~TSTR_2;
    REG_TCR2 = (REG_TCR2 & 0x0fff8) | clock;
    REG_TSTR = save_reg;
}

void syTmrGenSetCount(Uint32 count) {
    unsigned char save_reg;

    save_reg = REG_TSTR;
    REG_TSTR &= ~TSTR_2;
    REG_TCOR2 = 0xffffffffL;
    REG_TCNT2 = 0L - count;
    REG_TSTR = save_reg;
}

Uint32 syTmrGenGetCount(void) {
    return 0xffffffffUL - (unsigned long)REG_TCNT2;
}

Uint32 syTmrGenCountToMicro(Uint32 count, SY_TMR_CLOCK clock) {
    Uint32 CLOCK;

    switch (clock) {
    case SYD_TMR_CLOCK_P4: CLOCK = COUNT_CLOCK_P4; break;
    case SYD_TMR_CLOCK_P16: CLOCK = COUNT_CLOCK_P16; break;
    case SYD_TMR_CLOCK_P256: CLOCK = COUNT_CLOCK_P256; break;
    case SYD_TMR_CLOCK_P1024: CLOCK = COUNT_CLOCK_P1024; break;
    default: CLOCK = COUNT_CLOCK_P64; break;
    }
    return count / 100 * CLOCK + count % 100 * CLOCK / 100;
}

Uint32 syTmrGenMicroToCount(Uint32 micro, SY_TMR_CLOCK clock) {
    Uint32 CLOCK;

    switch (clock) {
    case SYD_TMR_CLOCK_P4: CLOCK = COUNT_CLOCK_P4; break;
    case SYD_TMR_CLOCK_P16: CLOCK = COUNT_CLOCK_P16; break;
    case SYD_TMR_CLOCK_P256: CLOCK = COUNT_CLOCK_P256; break;
    case SYD_TMR_CLOCK_P1024: CLOCK = COUNT_CLOCK_P1024; break;
    default: CLOCK = COUNT_CLOCK_P64; break;
    }
    return micro / CLOCK * 100 + micro % CLOCK * 100 / CLOCK;
}

Uint32 syTmrGenDiffCount(unsigned long count1, unsigned long count2) {
    return syTmrDiffCount(count1, count2);
}
