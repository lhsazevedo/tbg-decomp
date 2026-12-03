/* @library */
/* 8c0c45e4: Shinobi's MPAPI_.C (KAEDE), the Maple driver's API. */
#include <shinobi.h>
#include <stdarg.h>
#include <stdio.h>
#include "includes.h"
#include "0c45e4_mpapi.h"
#include "0c4fa4.h"
#include "10d0ac.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define DEVPERPORT 6

#define MP_DEV_A0 0
#define MP_DEV_B0 6
#define MP_DEV_C0 12
#define MP_DEV_D0 18

#define MP_FUNC_CONTROLLER 0x00000001

#define MP_CMD_DEVICEREQUEST 0x01
#define MP_CMD_ALLSTATUSREQUEST 0x02
#define MP_CMD_DEVICERESET 0x03
#define MP_CMD_DEVICEKILL 0x04
#define MP_CMD_GETCONDITION 0x09
#define MP_CMD_GETMEDIAINFO 0x0a
#define MP_CMD_BLOCKREAD 0x0b
#define MP_CMD_BLOCKWRITE 0x0c
#define MP_CMD_GETLASTERROR 0x0d

#define MP_STATETRANS_SENT 0x00000000
#define MP_STATETRANS_RECEIVED 0x00000001

/* Maple's registers, from _mp->Regs (0xa05f6c00) */
#define REG_DMACTA _mp->Regs[0x04 / 4]
#define REG_DMATRG _mp->Regs[0x10 / 4]
#define REG_DMAEN _mp->Regs[0x14 / 4]
#define REG_DMAST _mp->Regs[0x18 / 4]
#define REG_SYSCTL _mp->Regs[0x80 / 4]
#define REG_RAMPRT _mp->Regs[0x8c / 4]

#define ADRMASK 0x0000001f
#define ALIGN_32BYTE(adr)                  \
    if (((long)(adr)) & ADRMASK) {         \
        ((long)(adr)) += (ADRMASK + 1);    \
        ((long)(adr)) &= ~ADRMASK;         \
    }

#define GETSMP()                                                \
    if (!tas(&*_mp_SemaphoreAddress)) {                         \
        mpdrv_dpf("***FATAL ERROR:Cannot get semaphore!\n");    \
        return -2;                                              \
    }
#define RELSMP() *_mp_SemaphoreAddress = 0

/* ====================
 * Initialized Globals
 * ====================
 */

void (*_mpdrv_dbg_out)(const char *str) = NULL;

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC long frame_make(void);
STATIC const MPDEVICE *mpdrv_get_device(long device);

/* ====================
 * Functions
 * ====================
 */

long mpdrv_init(void *cmdbuf, long cmdsize, void *readbuf, long readsize) {
    long port;

    _mp = &_mp_Context;
    _mp->SendDataTop = cmdbuf;
    _mp->RecvDataTop = readbuf;
    ALIGN_32BYTE(_mp->SendDataTop);
    ALIGN_32BYTE(_mp->RecvDataTop);
    (long)_mp->SendDataTop |= 0xa0000000;
    (long)_mp->RecvDataTop |= 0xa0000000;

    mpdrv_init_globals();

    for (port = 0; port < 4; port++) {
        if (_mp->DevEnable[_mp_RootDeviceNo[port]]) {
            mpdrv_set_dreq_ns(_mp_RootDeviceNo[port]);
        }
    }
    mpdrv_set_end_ns();
    _mp->DriverState = MP_STATETRANS_RECEIVED;

    /* NAOMI's value; Sega's source and mpdrv_exit have 0x6155404f */
    REG_RAMPRT = 0x615540ff;
    REG_DMATRG = 0x00000000;
    REG_SYSCTL = _mp->TimeOut | _mp->Speed;
    REG_DMAEN = 0x00000001;
    return 0;
}

/* Each device in devmap gets its own pair of receive buffers (0x400 bytes apart) */
long mpdrv_init_ex(long *devmap, void **recvbuf, void *sendbuf, long num) {
    long i, dev, port;
    char *buf;

    _mp = &_mp_Context;
    _mp->SendDataTop = sendbuf;
    _mp->RecvDataTop = (long *)recvbuf;
    ALIGN_32BYTE(_mp->SendDataTop);
    ALIGN_32BYTE(_mp->RecvDataTop);
    (long)_mp->SendDataTop |= 0xa0000000;
    (long)_mp->RecvDataTop |= 0xa0000000;

    mpdrv_init_globals();

    for (i = 0; i < MP_DEV_MAX; i++) {
        _mp->RecvAddr[0][i] = NULL;
        _mp->RecvAddr[1][i] = NULL;
    }
    for (i = 0; i < num; i++) {
        buf = (char *)recvbuf[i];
        ALIGN_32BYTE(buf);
        (long)buf |= 0xa0000000;
        dev = devmap[i];
        _mp->RecvAddr[0][dev] = (long *)buf;
        _mp->RecvAddr[1][dev] = (long *)(buf + 0x400);
    }

    _mp->SendAddr[0] = _mp->SendDataTop;
    _mp->SendAddr[1] = (long *)((char *)_mp->SendDataTop + 0x400 * num);
    _mp->SendData = _mp->SendAddr[0];

    for (i = 0; i < MP_DEV_MAX; i++) {
        _mp->DevEnable[i] = 0;
    }
    /* 'r' a port's root device, 'e' an expansion device */
    for (i = 0; i < num; i++) {
        dev = devmap[i];
        switch (dev) {
        case MP_DEV_A0:
        case MP_DEV_B0:
        case MP_DEV_C0:
        case MP_DEV_D0:
            _mp->DevEnable[dev] = 'r';
            break;
        default:
            _mp->DevEnable[dev] = 'e';
            break;
        }
    }

    for (port = 0; port < 4; port++) {
        if (_mp->DevEnable[_mp_RootDeviceNo[port]]) {
            mpdrv_set_dreq_ns(_mp_RootDeviceNo[port]);
        }
    }
    mpdrv_set_end_ns();
    _mp->DriverState = MP_STATETRANS_RECEIVED;

    REG_RAMPRT = 0x615540ff;
    REG_DMATRG = 0x00000000;
    REG_SYSCTL = _mp->TimeOut | _mp->Speed;
    REG_DMAEN = 0x00000001;
    return 0;
}

/* Queues each enabled device's next driver command, unless the application issued one */
STATIC long frame_make(void) {
    long i;
    MPDEVICE *dm;
    MPDEVICEINFO *info;

    dm = _mp->DeviceMgrTable;
    info = _mp->DeviceInfo;

    if (_mp->OptimizeNopCount > 0) {
        mpdrv_insertnop(_mp->OptimizeNopCount);
    }

    for (i = 0; i < MP_DEV_MAX; i++, dm++, info++) {
        if (!_mp->DevEnable[i]) continue;
        /* NAOMI's: none for device A0 */
        if (i == 0) continue;
        if (dm->usercmd == 0) {
            switch (dm->nextcmd) {
            case MP_CMD_DEVICEREQUEST:
                mpdrv_set_dreq_ns(i);
                break;
            case MP_CMD_ALLSTATUSREQUEST:
                mpdrv_set_allstatreq_ns(i);
                break;
            case MP_CMD_DEVICERESET:
                mpdrv_set_dreset_ns(i);
                break;
            case MP_CMD_DEVICEKILL:
                mpdrv_set_dkill_ns(i);
                break;
            case MP_CMD_GETCONDITION: {
                long func;
                func = info->function;
                if (func & MP_FUNC_CONTROLLER) {
                    func = MP_FUNC_CONTROLLER;
                }
                mpdrv_set_getcond_ns(i, func);
            } break;
            case MP_CMD_GETMEDIAINFO:
                break;
            case MP_CMD_BLOCKREAD:
                break;
            case MP_CMD_BLOCKWRITE:
                break;
            case MP_CMD_GETLASTERROR:
                break;
            case 0x00:
            case 0xff:
                break;
            default:
                break;
            }
        }
    }

    mpdrv_set_end_ns();
    return 0;
}

/* Starts a frame's DMA: -3 if the last one was not received, -1 if its DMA still runs */
long mpdrv_frame_send(void) {
    long i;
    MPDEVICE *dm;

    if (_mp->DriverState != MP_STATETRANS_RECEIVED) {
        return -3;
    }
    if (REG_DMAST & 1) {
        return -1;
    }
    GETSMP();

    /* A gun mode times out after kdgGunModeTimeout us, else after 1 ms */
    if (_mp->GunModeFlag != _mp->GunModeRequest) {
        _mp->GunModeFlag = _mp->GunModeRequest;
        if (_mp->GunModeRequest != 0) {
            _mp->TimeOut = (kdgGunModeTimeout * 1000 / 20) << 16;
            REG_DMAEN = 0x00000000;
            REG_SYSCTL = _mp->TimeOut | _mp->Speed;
            REG_DMAEN = 0x00000001;
        } else {
            _mp->TimeOut = (1000 * 1000 / 20) << 16;
            REG_DMAEN = 0x00000000;
            REG_SYSCTL = _mp->TimeOut | _mp->Speed;
            REG_DMAEN = 0x00000001;
        }
    }

    frame_make();
    _mp->LastSendAddr = _mp->SendAddr[_mp->CurrentSendBuffer];
    REG_DMACTA = (long)mpdrv_v2p(_mp->SendAddr[_mp->CurrentSendBuffer]);
    REG_DMAST = 0x00000001;

    _mp->LastCommandSize = 0;
    _mp->CurrentSendBuffer ^= 1;
    _mp->SendData = _mp->SendAddr[_mp->CurrentSendBuffer];
    _mp->CurrentRecvBuffer ^= 1;
    _mp->TotalCommandLength = 0;

    dm = _mp->DeviceMgrTable;
    for (i = 0; i < MP_DEV_MAX; i++, dm++) {
        if (_mp->DevEnable[i]) {
            dm->execcmd = dm->usercmd;
            dm->usercmd = 0;
            dm->execute_seqno = dm->accept_seqno;
            dm->accept_seqno = 0;
        }
    }
    _mp->DriverState = MP_STATETRANS_SENT;
    RELSMP();
    return 0;
}

/* Holds the semaphore until mpdrv_frame_recv_post */
long mpdrv_frame_recv_pre(void) {
    long port, dev;

    if (_mp->DriverState != MP_STATETRANS_SENT) {
        return -3;
    }
    if (REG_DMAST & 1) {
        return -1;
    }
    GETSMP();
    return 0;
}

long mpdrv_frame_recv_post(void) {
    _mp->DriverState = MP_STATETRANS_RECEIVED;
    RELSMP();
    return 0;
}

long mpdrv_frame_recv_main(void) {
    long port, dev;
    long ret;

    for (port = 0; port < 4; port++) {
        if (!_mp->DevEnable[_mp_RootDeviceNo[port]]) continue;
        mpdrv_check_port(port);
        for (dev = 0; dev < DEVPERPORT; dev++) {
            if (_mp->DevEnable[port * DEVPERPORT + dev]) {
                mpdrv_make_devicedata(port * DEVPERPORT + dev, port);
            }
        }
    }
    return 0;
}

/* Waits up to 100 ms for the DMA, stops Maple, then waits up to 17 ms more */
long mpdrv_exit(void) {
    Uint32 count;

    count = syTmrGetCount();
    while (REG_DMAST & 1) {
        /* Sega's has no prototype for syTmrDiffCount: a signed compare */
        if ((long)syTmrDiffCount(count, syTmrGetCount()) > 100 * 1000) break;
    }
    REG_DMAST = 0x00000000;
    REG_DMAEN = 0x00000000;
    REG_DMATRG = 0x00000000;
    REG_RAMPRT = 0x6155404f;
    REG_SYSCTL = 0xc3500000;
    REG_DMACTA = 0x0cff0000;
    count = syTmrGetCount();
    while (REG_DMAST & 1) {
        if ((long)syTmrDiffCount(count, syTmrGetCount()) > 17 * 1000) break;
    }
    return 0;
}

void mpdrv_dpf(char *fmt, ...) {
    if (_mp->Debug) {
        static char buffer[256];
        va_list va;

        va_start(va, fmt);
        vsprintf(buffer, fmt, va);
        va_end(va);
        if (_mpdrv_dbg_out) _mpdrv_dbg_out(buffer);
    }
}

STATIC const MPDEVICE *mpdrv_get_device(long device) {
    return &_mp->DeviceMgrTable[device];
}

const MPDEVICEINFO *mpdrv_get_deviceinfo(long device) {
    return &_mp->DeviceInfo[device];
}

const MPPORT *mpdrv_get_portstatus(long port) {
    return &_mp->PortMgrTable[port];
}

/* 1 once the device has completed command seq */
long mpdrv_stat(long device, long seq) {
    const MPDEVICE *dev;

    dev = mpdrv_get_device(device);
    if (dev->complete_seqno == seq) {
        return 1;
    } else {
        return 0;
    }
}

long mpdrv_ischanged(long device) {
    const MPDEVICE *dev;

    dev = mpdrv_get_device(device);
    return dev->change;
}

void mpdrv_recognize(long device) {
    MPDEVICE *dev;

    dev = (MPDEVICE *)mpdrv_get_device(device);
    dev->recognize = 1;
}

void mpdrv_timeout(long count) {
    _mp->TimeOut = count << 16;
}

long mpdrv_get_timeout(void) {
    return (_mp->TimeOut >> 16) & 0xffff;
}

void mpdrv_swapmode(long type) {
    _mp->DeviceEndian = type & 1;
}

long mpdrv_get_swapmode(void) {
    return _mp->DeviceEndian;
}

void mpdrv_nopcount(long count) {
    _mp->NopCount = count;
}

long mpdrv_get_nopcount(void) {
    return _mp->NopCount;
}

void mpdrv_speed(long speed) {
    _mp->Speed = speed;
}

long mpdrv_get_speed(void) {
    return _mp->Speed;
}

void mpdrv_get_version(long *major, long *minor) {
    if (major) *major = _mp_MajorVersion;
    if (minor) *minor = _mp_MinorVersion;
}

void mpdrv_debugmode(long mode) {
    _mp->Debug = mode;
}

long mpdrv_get_debugmode(void) {
    return _mp->Debug;
}

void mpdrv_dreqcount(long count) {
    _mp->ExDevReqCount = count;
}

long mpdrv_get_dreqcount(void) {
    return _mp->ExDevReqCount;
}

void mpdrv_optimize(long count) {
    _mp->OptimizeMode = count;
    _mp->OptimizeNopCount = count;
}

long mpdrv_get_optimize(void) {
    return _mp->OptimizeNopCount;
}

void *mpdrv_get_lastsendaddr(void) {
    return (void *)_mp->LastSendAddr;
}

void mpdrv_rootplay(long count) {
    _mp->RootDevPlayCount = count;
}

long mpdrv_get_rootplay(void) {
    return _mp->RootDevPlayCount;
}

void mpdrv_gunmode(long mode) {
    _mp->GunModeRequest = mode;
}

long mpdrv_get_gunmode(void) {
    return _mp->GunModeFlag;
}

void mpdrv_autoflash(long color) {
    _mp->GunModeFlashColor = color;
}

long mpdrv_get_autoflash(void) {
    return _mp->GunModeFlashColor;
}
