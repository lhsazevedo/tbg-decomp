/* @library */
/* 8c0474b0: the NAOMI SDK's nlasec. */
#include <sg_xpt.h>
#include "0474b0_cart.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* The cartridge ROM port: the offset's high half (flags in bits 15-12), its
   low half, and the data at it. */
#define CART_OFFSET_HIGH (*(volatile Uint32 *) 0xa05f7000)
#define CART_OFFSET_LOW (*(volatile Uint32 *) 0xa05f7004)
#define CART_DATA (*(volatile Uint32 *) 0xa05f7008)

/* ====================
 * Non-initialized Globals
 * ====================
 */

STATIC Uint32 nlaPFSBBank;

/* ====================
 * Functions
 * ====================
 */

void nlaPFSBAccessBank(int on) {
    if (on == 0) {
        nlaPFSBBank = 0;
    } else {
        nlaPFSBBank = 0x1000;
    }
}

int nlaPFSBDecodeRequest(Uint32 addr, Sint16 *src, Uint32 size) {
    Uint32 i;

    if (size > 0x10000) {
        return 0;
    }
    CART_OFFSET_LOW = (Uint16) (addr + 0x20000);
    CART_OFFSET_HIGH = (Uint16) (((addr + 0x20000) >> 16) | nlaPFSBBank | 0xc000);
    for (i = 0; i < size / 2; i++) {
        CART_DATA = *src++;
    }
    return 1;
}

void nlaPFSBDecodeRead(Uint32 addr, Uint8 *dst, Uint32 size, Uint32 key) {
    Uint32 i;
    Uint32 data;
    int word;
    Uint32 n;
    CART_OFFSET_LOW = 0xfff8;
    CART_OFFSET_HIGH = (Uint16) (nlaPFSBBank | 0x4001);
    CART_DATA = (addr & 0x1ffff) >> 1;
    CART_OFFSET_LOW = 0xfffa;
    CART_OFFSET_HIGH = (Uint16) (nlaPFSBBank | 0x4001);
    CART_DATA = (addr & 0xffff0000) >> 17;
    CART_OFFSET_LOW = 0xfffc;
    CART_OFFSET_HIGH = (Uint16) (nlaPFSBBank | 0x4001);
    CART_DATA = (Uint16) key;
    CART_OFFSET_LOW = 0xfffe;
    CART_OFFSET_HIGH = (Uint16) (nlaPFSBBank | 0x4001);
    for (i = 0, n = size / 2; i < n; i++) {
        data = CART_DATA;
        *dst++ = (word = (Uint16) data) >> 8;
        *dst++ = word;
    }
}
