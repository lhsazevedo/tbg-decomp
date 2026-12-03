/* @library */
/* 8c0a088c: Shinobi's syChain_.c (SG_CHAIN), the interrupt chain library. */
#include <shinobi.h>
#include "0a088c_syChain.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define SYD_CHAIN_MAX_EVENT (0x0C00 >> 4)
#define SYD_CHAIN_MAX_ID 256

/* Holly's interrupt status and IML mask registers */
#define SB_INTBASE ((Uint32 *)0xA05F6900)

#define SB_ISTNRM (SB_INTBASE + 0)
#define SB_ISTEXT (SB_INTBASE + 1)
#define SB_ISTERR (SB_INTBASE + 2)

#define SB_IML2NRM (SB_INTBASE + 4)
#define SB_IML2EXT (SB_INTBASE + 5)
#define SB_IML2ERR (SB_INTBASE + 6)

#define SB_IML4NRM (SB_INTBASE + 8)
#define SB_IML4EXT (SB_INTBASE + 9)
#define SB_IML4ERR (SB_INTBASE + 10)

#define SB_IML6NRM (SB_INTBASE + 12)
#define SB_IML6EXT (SB_INTBASE + 13)
#define SB_IML6ERR (SB_INTBASE + 14)

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    Sint8 m_MajorVer;
    Sint8 m_MinorVer;
    Sint8 m_DebugVer;
    Sint8 rsv;
} SYS_VERSION;

/* ====================
 * Non-initialized Globals
 * ====================
 */

SYS_CHAIN_ISR sygChainIsrPool[SYD_CHAIN_MAX_ID];
SYS_CHAIN_ISR *sygChainKeyTbl[SYD_CHAIN_MAX_EVENT];

/* ====================
 * Initialized Globals
 * ====================
 */

const char * const sygChainBuild = "\nsyChain Ver 1.50 Build:May 31 1999 16:35:21\n";

const SYS_VERSION sygChainVer = {1, 5, 0, 0};

/* ====================
 * Forward Declarations
 * ====================
 */

extern void syIntBrkRteRte(void);

STATIC Void syChainMasterHandler(SY_INT_EVENT event);
STATIC Void syChainMasterHandlerPVR_V(PVOID pCallbackArguments);
STATIC Void syChainMasterHandlerPVR_H(PVOID pCallbackArguments);
STATIC Void syChainClx1Handler(SY_INT_EVENT event);

/* ====================
 * Functions
 * ====================
 */

Void syChainInit(Void) {
    Uint32 i;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);
    for (i = 0; i < SYD_CHAIN_MAX_ID; i++) {
        sygChainIsrPool[i].priority = 0;
    }
    for (i = 0; i < SYD_CHAIN_MAX_EVENT; i++) {
        sygChainKeyTbl[i] = (Void *)0;
    }
    set_imask(orgmask);
}

/* A smaller priority runs first. Bit 31 of an entry's priority marks it in use. */
SYCHAIN syChainAddHandler(SY_CHAIN_EVENT event, Void (*usrIsr)(Void *), Uint32 priority, Void *arg) {
    SYS_CHAIN_ISR *ptr, *oldptr;
    SYCHAIN ret;
    Uint32 i;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);
    for (ptr = sygChainKeyTbl[event >> 4], oldptr = ptr;
         (ptr != 0) && (ptr->priority < (priority | 0x80000000));
         oldptr = ptr, ptr = ptr->next) {
    }
    for (i = 1; i < SYD_CHAIN_MAX_ID; i++) {
        if ((sygChainIsrPool[i].priority & 0x80000000) == 0) {
            break;
        }
    }
    if (i < SYD_CHAIN_MAX_ID) {
        if ((ptr == 0) && (oldptr == 0)) {
            /* the event's first handler */
            if (event < SYD_CHAIN_EVENT_IML6_NRM) {
                USER_VECT(event) = (Uint32)syChainMasterHandler;
            } else if (event == SYD_CHAIN_EVENT_IML6_VBLANK) {
                kmSetVSyncCallback(syChainMasterHandlerPVR_V, NULL);
            } else if (event == SYD_CHAIN_EVENT_IML6_HBLANK) {
                kmSetHSyncCallback(syChainMasterHandlerPVR_H, NULL);
            } else {
                USER_VECT(SYD_INT_EVENT_IRL4) = (Uint32)syChainClx1Handler;
            }
            sygChainKeyTbl[event >> 4] = &sygChainIsrPool[i];
            sygChainIsrPool[i].next = 0;
            sygChainIsrPool[i].usrIsr = usrIsr;
            sygChainIsrPool[i].arg = arg;
            sygChainIsrPool[i].priority = priority | 0x80000000;
            if ((event >> 8) == (SYD_CHAIN_EVENT_IML4_NRM >> 8)) {
                *SB_IML4NRM |= (1 << (((event & 0x00FF) >> 5) + 12));
            } else if ((event >> 8) == (SYD_CHAIN_EVENT_IML4_EXT >> 8)) {
                *SB_IML4EXT |= (1 << ((event & 0x00FF) >> 5));
            }
        } else if (ptr == sygChainKeyTbl[event >> 4]) {
            sygChainIsrPool[i].next = ptr;
            sygChainKeyTbl[event >> 4] = &sygChainIsrPool[i];
            sygChainIsrPool[i].usrIsr = usrIsr;
            sygChainIsrPool[i].arg = arg;
            sygChainIsrPool[i].priority = priority | 0x80000000;
        } else {
            oldptr->next = &sygChainIsrPool[i];
            sygChainIsrPool[i].next = ptr;
            sygChainIsrPool[i].usrIsr = usrIsr;
            sygChainIsrPool[i].arg = arg;
            sygChainIsrPool[i].priority = priority | 0x80000000;
        }
        ret = i;
    } else {
        ret = 0;
    }
    set_imask(orgmask);
    return ret;
}

STATIC Void syChainMasterHandler(SY_INT_EVENT event) {
    SYS_CHAIN_ISR *ptr;

    for (ptr = sygChainKeyTbl[event >> 4]; ptr != 0; ptr = ptr->next) {
        ptr->usrIsr(ptr->arg);
    }
}

STATIC Void syChainMasterHandlerPVR_V(PVOID pCallbackArguments) {
    SYS_CHAIN_ISR *ptr;
    SY_CHAIN_EVENT event;

    set_imask(6);
    event = SYD_CHAIN_EVENT_IML6_VBLANK;

    for (ptr = sygChainKeyTbl[event >> 4]; ptr != 0; ptr = ptr->next) {
        ptr->usrIsr(ptr->arg);
    }
}

STATIC Void syChainMasterHandlerPVR_H(PVOID pCallbackArguments) {
    SYS_CHAIN_ISR *ptr;
    SY_CHAIN_EVENT event;

    set_imask(6);
    event = SYD_CHAIN_EVENT_IML6_HBLANK;

    for (ptr = sygChainKeyTbl[event >> 4]; ptr != 0; ptr = ptr->next) {
        ptr->usrIsr(ptr->arg);
    }
}

/* Holly's IRL4 (IML4) handler: runs the chain of each pending NRM event, else of each EXT one */
STATIC Void syChainClx1Handler(SY_INT_EVENT event) {
    Uint32 ist;
    Uint32 i;

    switch (event >> 4) {
    case 0x32: /* IML6 */
        break;
    case 0x36: /* IML4 */
        set_imask(4);
        ist = (*SB_ISTNRM & *SB_IML4NRM) >> 12;
        if (ist != 0) {
            for (i = 0; (1 << i) != 0x80; i++) {
                if (ist & (1 << i)) {
                    syChainMasterHandler(SYD_CHAIN_EVENT_IML4_NRM + (i << 5));
                }
            }
        } else {
            ist = *SB_ISTEXT & *SB_IML4EXT;
            for (i = 0; (1 << i) != 0x10; i++) {
                if (ist & (1 << i)) {
                    syChainMasterHandler(SYD_CHAIN_EVENT_IML4_EXT + (i << 5));
                }
            }
        }
        break;
    case 0x3A: /* IML2, Kamui's */
        break;
    }
}

/* An event left without handlers goes back to Kamui, or to syIntBrkRteRte */
Void syChainDeleteHandler(SYCHAIN chainId) {
    Uint32 i;
    Uint16 orgmask;

    orgmask = get_imask();
    set_imask(15);
    for (i = 1; i < SYD_CHAIN_MAX_ID; i++) {
        if ((sygChainIsrPool[i].next == &sygChainIsrPool[chainId])
            && (sygChainIsrPool[i].priority & 0x80000000)) {
            break;
        }
    }

    if (i != SYD_CHAIN_MAX_ID) {
        sygChainIsrPool[i].next = sygChainIsrPool[chainId].next;
        sygChainIsrPool[chainId].priority = 0;
    } else {
        for (i = 1; i < SYD_CHAIN_MAX_EVENT; i++) {
            if (sygChainKeyTbl[i] == &sygChainIsrPool[chainId]) {
                sygChainKeyTbl[i] = sygChainIsrPool[chainId].next;
                sygChainIsrPool[chainId].priority = 0;
                if (sygChainKeyTbl[i] == 0) {
                    if (i == (SYD_CHAIN_EVENT_IML6_VBLANK >> 4)) {
                        kmSetVSyncCallback(NULL, NULL);
                    } else if (i == (SYD_CHAIN_EVENT_IML6_HBLANK >> 4)) {
                        kmSetHSyncCallback(NULL, NULL);
                    } else {
                        SY_CHAIN_EVENT event;
                        event = (i << 4);
                        if ((event >> 8) == (SYD_CHAIN_EVENT_IML4_NRM >> 8)) {
                            *SB_IML4NRM &= ~(1 << (((event & 0x00FF) >> 5) + 12));
                        } else if ((event >> 8) == (SYD_CHAIN_EVENT_IML4_EXT >> 8)) {
                            *SB_IML4EXT &= ~(1 << ((event & 0x00FF) >> 5));
                        }
                        USER_VECT(i << 4) = (Uint32)&syIntBrkRteRte;
                    }
                }
                break;
            }
        }
        if (i == SYD_CHAIN_MAX_EVENT) {
            /* Sega's dbErrMsg("chainDeleteHandler: No such handler ID"): empty in release, but the test still shapes the code */
        }
    }
    set_imask(orgmask);
}
