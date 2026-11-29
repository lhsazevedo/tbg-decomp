/* 8c0474b0: NAOMI-only, the cartridge's protection chip through the ROM
   port (0xa05f7000). */
#ifndef _0474B0_CART_H
#define _0474B0_CART_H

#include <shinobi.h>

/* Nothing calls it. */
void CartSetOffsetFlag_8c0474b0(int on);
/* At most 0x10000 bytes, else 0. */
int CartWriteRam_8c0474c4(Uint32 addr, Sint16 *src, Uint32 size);
void CartReadDecrypted_8c047508(Uint32 addr, Uint8 *dst, Uint32 size, Uint32 key);

#endif /* _0474B0_CART_H */
