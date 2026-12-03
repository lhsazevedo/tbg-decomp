/* @library */
/* 8c073374: Shinobi's PDMAIN_.C (SG_PAD), the controller library "Kunai", Ver 1.50 as leaked. */
#include <shinobi.h>
#include <kaede.h>
#include <sg_pad.h>
#include <sg_pdkbd.h>
#include "073374_pdmain.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

/* ====================
 * Non-initialized Globals
 * ====================
 */

Uint32 pdgEnableSupport;
Uint32 pdgKaedeInitFlag;
Uint32 pdgGunMode;
PDS_PERIPHERAL pdgPeripheral[24];
Sint32 pdgPerError[24];
Sint32 pdgLogic;
Uint8 pdgThOn;
Uint8 pdgThOff;
STATIC Uint8 old_l[24];
STATIC Uint8 old_r[24];

/* ====================
 * Initialized Globals
 * ====================
 */

const char pdgBuild[] = "\npd Ver 1.50 Build:Jun 17 1999 10:27:56\n";

const Uint32 pdgGunHandlerNo = 10;
const Uint32 pdgAutoServer = 1;

STATIC const char _pd_devname_null[] = "(no device)";

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC void _pd_peripheral_set_null(PDS_PERIPHERAL *per);

/* ====================
 * Functions
 * ====================
 */

void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf)
{
    Sint32 i;

    pdgLogic = logic;
    pdgKaedeInitFlag = FALSE;
    pdgEnableSupport = TRUE;
    pdgGunMode = FALSE;

    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));

    if ((sendbuf != NULL) && (recvbuf != NULL)) {
        pdgKaedeInitFlag = TRUE;
        kdInitSystem(recvbuf, sendbuf);
    }

    for (i = 0; i < 24; i++) {
        pdgPeripheral[i].info = (PDS_PERIPHERALINFO *)kdGetDeviceInfo(i);
        _pd_peripheral_set_null(&pdgPeripheral[i]);
        pdgPerError[i] = PDD_ERR_OK;
        old_l[i] = 0;
        old_r[i] = 0;
    }

    pdgThOn = 0xc0;
    pdgThOff = 0xa0;
}

void pdInitPeripheralEx(Sint32 logic, Sint32 *permap, void **recvbuf, void *sendbuf, Sint32 num)
{
    Sint32 i;

    pdgLogic = logic;
    pdgKaedeInitFlag = FALSE;
    pdgEnableSupport = TRUE;
    pdgGunMode = FALSE;

    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));

    if ((sendbuf != NULL) && (recvbuf != NULL)) {
        pdgKaedeInitFlag = TRUE;
        kdInitSystemEx(permap, recvbuf, sendbuf, num);
    }

    for (i = 0; i < 24; i++) {
        pdgPeripheral[i].info = (PDS_PERIPHERALINFO *)kdGetDeviceInfo(i);
        _pd_peripheral_set_null(&pdgPeripheral[i]);
        pdgPerError[i] = PDD_ERR_OK;
        old_l[i] = 0;
        old_r[i] = 0;
    }
    pdgThOn = 0xc0;
    pdgThOff = 0xa0;
}

STATIC void _pd_peripheral_set_null(PDS_PERIPHERAL *per)
{
    per->id = 0;
    per->support = 0;

    if (pdgLogic == PDD_PLOGIC_ACTIVE) {
        per->on = 0;
        per->off = -1;
        per->press = 0;
        per->release = 0;
    } else {
        per->on = -1;
        per->off = 0;
        per->press = -1;
        per->release = -1;
    }

    per->x1 = per->y1 = per->x2 = per->y2 = per->l = per->r = 0;
    per->extend = NULL;
    per->name = (char *)_pd_devname_null;
}

STATIC void _pd_peripheral_set_data(PDS_PERIPHERAL *per, const KDS_DEVICE *dm, Sint32 num)
{
    Uint8 *data;
    Uint32 button;

    data = (Uint8 *)dm->recvdata;
    data += 8;

    button = 0xffff0000 | data[0] | (data[1] << 8);

    /* Hysteresis on the analog triggers' digital bits */
    if (data[3] >= pdgThOn) {
        button &= ~PDD_DGT_TL;
        old_l[num] = 1;
    } else if (data[3] <= pdgThOff) {
        button |= PDD_DGT_TL;
        old_l[num] = 0;
    } else {
        if (old_l[num]) {
            button &= ~PDD_DGT_TL;
        }
    }
    if (data[2] >= pdgThOn) {
        button &= ~PDD_DGT_TR;
        old_r[num] = 1;
    } else if (data[2] <= pdgThOff) {
        button |= PDD_DGT_TR;
        old_r[num] = 0;
    } else {
        if (old_r[num]) {
            button &= ~PDD_DGT_TR;
        }
    }

    if (pdgLogic == PDD_PLOGIC_ACTIVE) {
        button ^= 0xffffffff;
    }

    per->on = button;

    per->r  = (per->support & PDD_DEV_SUPPORT_AR)  ? data[2] : 0;
    per->l  = (per->support & PDD_DEV_SUPPORT_AL)  ? data[3] : 0;
    per->x1 = (per->support & PDD_DEV_SUPPORT_AX1) ? (data[4] - 0x80) : 0;
    per->y1 = (per->support & PDD_DEV_SUPPORT_AY1) ? (data[5] - 0x80) : 0;
    per->x2 = (per->support & PDD_DEV_SUPPORT_AX2) ? (data[6] - 0x80) : 0;
    per->y2 = (per->support & PDD_DEV_SUPPORT_AY2) ? (data[7] - 0x80) : 0;
}

STATIC Uint32 convert_support(Uint32 old)
{
    Uint32 data;

    data = (old >> 10) & 0x003fff00;

    /* old format udlr */
    if (old & 0x00020000) {
        data |= PDD_DEV_SUPPORT_KU | PDD_DEV_SUPPORT_KD |
                PDD_DEV_SUPPORT_KL | PDD_DEV_SUPPORT_KR;
    }
    /* old format sabc */
    if (old & 0x00010000) {
        data |= PDD_DEV_SUPPORT_ST | PDD_DEV_SUPPORT_TA |
                PDD_DEV_SUPPORT_TB | PDD_DEV_SUPPORT_TC;
    }

    return data;
}

STATIC void _pd_peripheral_set_id(PDS_PERIPHERAL *per, const KDS_DEVICEINFO *info)
{
    KDS_CONTROLLERINFO ctl;

    if (info->function & KDD_FUNC_CONTROLLER) {
        if (kdDevGetControllerInfo(&ctl, info) < 0) {
            per->support = 0;
            per->id      = 0;
            return;
        }
    }

    if (kdGetDriverMode(KDD_MODE_DEVENDIAN) == KDD_DEVENDIAN_BIG) {
        per->support = convert_support(ctl.button);
    } else {
        per->support = ctl.button;
    }
    per->id      = per->support;
    per->name    = (char *)info->product_name;
    return;
}

STATIC Sint32 _pd_peripheral_error(PDS_PERIPHERAL *per, const KDS_DEVICEINFO *info, const KDS_DEVICE *dev)
{
    switch (dev->response) {
        case KDD_RES_TRANSMITAGAIN:
            return PDD_ERR_RETRY;
        case KDD_RES_NORESPONSE:
        case KDD_RES_DATATRANSFER:
        case KDD_RES_DEVICESTATUS:
        case KDD_RES_DEVICEALLSTATUS:
        case 0x00:
            return PDD_ERR_OK;
        default:
            return PDD_ERR_GENERIC;
    }
}

void pdExecPeripheralServer(void)
{
    if (pdgAutoServer) pdExecPeripheralServerUser();
}

void pdExecPeripheralServerUser(void)
{
    Sint32 i, j, xor;
    const KDS_DEVICE *dm;
    const KDS_DEVICEINFO *info;
    PDS_PERIPHERAL *per;

    for (i = 0, j = 0; i < 24; i++, per++) {
        dm = kdGetDevice(i);
        info = kdGetDeviceInfo(i);
        per = &pdgPeripheral[i];

        per->info = (PDS_PERIPHERALINFO *)info;
        per->old = per->on;

        pdgPerError[i] = _pd_peripheral_error(per, info, dm);

        if ((i % 6) == 0) {
            if ((info->function & (KDD_FUNC_CONTROLLER | KDD_FUNC_ARGUN))
                    && !dm->connect
                    && dm->response == KDD_RES_DATATRANSFER) {
                _pd_peripheral_set_id(per, info);
                _pd_peripheral_set_data(per, dm, i);
            } else {
                _pd_peripheral_set_null(per);
            }
            per->off = per->on ^ 0xffffffff;

            if (pdgLogic == PDD_PLOGIC_ACTIVE) {
                xor          = per->on ^ per->old;
                per->press   = xor & per->on;
                per->release = xor & per->off;
            } else {
                xor          = per->on ^ per->old;
                xor         ^= 0xffffffff;
                per->press   = xor | per->on;
                per->release = xor | per->off;
            }
            j++;
        } else {
            per->name = (char *)info->product_name;
        }
    }
}

const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port)
{
    return &pdgPeripheral[port];
}

void pdExitPeripheral(void)
{
    Sint32 i;

    if (pdgKaedeInitFlag) {
        kdExitSystem();
    }

    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));

    for (i = 0; i < 24; i++) {
        _pd_peripheral_set_null(&pdgPeripheral[i]);
        pdgPerError[i] = PDD_ERR_OK;
    }
}

Sint32 pdGetPeripheralError(Uint32 per)
{
    return pdgPerError[per];
}

const PDS_PERIPHERALINFO *pdGetPeripheralInfo(Uint32 port)
{
    return (PDS_PERIPHERALINFO *)kdGetDeviceInfo(port);
}

void pdSetMode(Sint32 mode)
{
    kdSetDriverMode(KDD_MODE_DEVENDIAN, mode);
}

Sint32 pdGetMode(void)
{
    return kdGetDriverMode(KDD_MODE_DEVENDIAN);
}

void pdSetOptimize(Uint32 count)
{
    kdSetDriverMode(KDD_MODE_OPTIMIZE, count);
}

Uint32 pdGetOptimize(void)
{
    return kdGetDriverMode(KDD_MODE_OPTIMIZE);
}

void pdSetThreshold(Uint8 on, Uint8 off)
{
    pdgThOn = on;
    pdgThOff = off;
}

void pdGunEnter(Uint32 num)
{
    if (num == 0) return;

    kdSetDriverMode(KDD_MODE_GUNMODE, num);
    kdSetDriverMode(KDD_MODE_AUTOFLASH, 0xffffffff);

    pdgGunMode = num;
}

void pdGunLeave(void)
{
    kdSetDriverMode(KDD_MODE_GUNMODE, 0);
    kdSetDriverMode(KDD_MODE_AUTOFLASH, 0);
    kdSetHandler(pdgGunHandlerNo, NULL);

    pdgGunMode = 0;
}

Sint32 pdGunCheck(void)
{
    return kdGetDriverMode(KDD_MODE_GUNMODE);
}

void pdGunGetPosition(Sint32 *x, Sint32 *y)
{
    kdGetGunPosition(x, y);
}

void pdGunSetFlashColor(Uint32 color)
{
    kdSetDriverMode(KDD_MODE_AUTOFLASH, color);
}

Uint32 pdGunGetFlashColor(void)
{
    return kdGetDriverMode(KDD_MODE_AUTOFLASH);
}

Sint32 pdGunGetLatchedPort(void)
{
    Sint32 ret;
    static const Sint32 portno[] = {
        PDD_PORT_A0,
        PDD_PORT_B0,
        PDD_PORT_C0,
        PDD_PORT_D0,
    };
    ret = kdGetGunLatchedPort();
    if (ret > 0) ret = portno[ret];
    return ret;
}

void pdGunSetTrigger(Uint32 port)
{
    switch (port) {
        case PDD_PORT_A0:
            kdSetGunTrigger(0);
            break;
        case PDD_PORT_B0:
            kdSetGunTrigger(1);
            break;
        case PDD_PORT_C0:
            kdSetGunTrigger(2);
            break;
        case PDD_PORT_D0:
            kdSetGunTrigger(3);
            break;
        default:
            break;
    }
}

void pdGunSetCallback(Sint32 (*func)(void))
{
    kdSetGunCallback(func);
}
