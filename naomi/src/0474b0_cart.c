/* @unit Cart */
/* 8c0474b0: NAOMI-only. */
#include <shinobi.h>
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

STATIC Uint32 var_offsetFlag_8c252658;

/* ====================
 * Functions
 * ====================
 */

void CartSetOffsetFlag_8c0474b0(int on) {
    if (on == 0) {
        var_offsetFlag_8c252658 = 0;
    } else {
        var_offsetFlag_8c252658 = 0x1000;
    }
}

int CartWriteRam_8c0474c4(Uint32 addr, Sint16 *src, Uint32 size) {
    Uint32 i;

    if (size > 0x10000) {
        return 0;
    }
    CART_OFFSET_LOW = (Uint16) (addr + 0x20000);
    CART_OFFSET_HIGH = (Uint16) (((addr + 0x20000) >> 16) | var_offsetFlag_8c252658 | 0xc000);
    for (i = 0; i < size / 2; i++) {
        CART_DATA = *src++;
    }
    return 1;
}

void CartReadDecrypted_8c047508(Uint32 addr, Uint8 *dst, Uint32 size, Uint32 key) {
    Uint32 i;
    int word;

    CART_OFFSET_LOW = 0xfff8;
    CART_OFFSET_HIGH = (Uint16) (var_offsetFlag_8c252658 | 0x4001);
    CART_DATA = (addr & 0x1ffff) >> 1;
    CART_OFFSET_LOW = 0xfffa;
    CART_OFFSET_HIGH = (Uint16) (var_offsetFlag_8c252658 | 0x4001);
    CART_DATA = (addr & 0xffff0000) >> 17;
    CART_OFFSET_LOW = 0xfffc;
    CART_OFFSET_HIGH = (Uint16) (var_offsetFlag_8c252658 | 0x4001);
    CART_DATA = (Uint16) key;
    CART_OFFSET_LOW = 0xfffe;
    CART_OFFSET_HIGH = (Uint16) (var_offsetFlag_8c252658 | 0x4001);
    for (i = 0; i < size / 2; i++) {
        word = (Uint16) CART_DATA;
        *dst++ = word >> 8;
        *dst++ = word;
    }
}
