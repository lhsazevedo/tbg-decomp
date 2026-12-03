/* 8c0a088c: Shinobi's syChain_.c (SG_CHAIN). */
#ifndef _0A088C_SYCHAIN_H
#define _0A088C_SYCHAIN_H

#include <shinobi.h>
/* Kamui's vertex unions are named only under _STRICT_UNION_, as Sega built it */
#define _STRICT_UNION_
#include <kamui2.h>
#include <sg_Int.h>
#include <sg_chain.h>

Void syChainMasterHandler(SY_INT_EVENT event);
Void syChainMasterHandlerPVR_V(PVOID pCallbackArguments);
Void syChainMasterHandlerPVR_H(PVOID pCallbackArguments);
Void syChainClx1Handler(SY_INT_EVENT event);

#endif /* _0A088C_SYCHAIN_H */
