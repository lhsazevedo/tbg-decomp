/* 8c0a75f4: the SDK's Maple driver (kd*, mpdrv_*), still asm (naomi/asm/0a75f4.src). */
#ifndef _0A75F4_H
#define _0A75F4_H

#include <shinobi.h>

typedef struct {
    Uint32 field_0x00;
    Uint32 field_0x04;
    Uint8 *data_0x08;
} KdDevice;

KdDevice *kdGetDevice(int port);
int kdGetStatus(int port, int id);
int mpdrv_setcmd(int port, int cmd, int arg2, int arg3, void *data, int len);
void kdSetHandler(int n, void (*func)(void));

#endif /* _0A75F4_H */
