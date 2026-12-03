/* @library */
/* 8c0a6344: Shinobi's PDVIB_.C (SG_PDVIB), the vibration pack library, as NAOMI's Ver 1.02 build: the leak's Ver 2.01 without its frequency floor. */
#include <shinobi.h>
#include <sg_pdvib.h>
#include <kaede.h>
#include "0a6344_pdvib.h"
#include "0a76b0_kdapi.h"
#include "includes.h"

/* ====================
 * Compiler Definitions
 * ====================
 */

/* Sega's -section=p=PSG,c=CSG,d=DSG,b=BSG */
#pragma section SG

#define _CNT (1 << 0)
#define _INH (1 << 7)
#define _EXH (1 << 3)

/* ====================
 * Type Declarations
 * ====================
 */

typedef struct {
    Uint32 flag;
    PDS_VIBUNITINFO *buf;
    Uint32 param;
    PD_VIBCALLBACK func;
    PD_VIBENUMUNITCALLBACK enumfunc;
    /* the unit being enumerated */
    Uint32 unit;
    PDS_VIBINFO vibinfo;
} PDVIB;

/* ====================
 * Non-initialized Globals
 * ====================
 */

PDVIB pdgVib[24];

/* ====================
 * Initialized Globals
 * ====================
 */

const char pdgVibBuild[] = "\npdVib Ver 1.02 Build:Apr 26 1999 16:55:32\n";

STATIC const Uint8 rootdev[] = {
    KDD_DEV_A0, KDD_DEV_A0, KDD_DEV_A0, KDD_DEV_A0, KDD_DEV_A0, KDD_DEV_A0,
    KDD_DEV_B0, KDD_DEV_B0, KDD_DEV_B0, KDD_DEV_B0, KDD_DEV_B0, KDD_DEV_B0,
    KDD_DEV_C0, KDD_DEV_C0, KDD_DEV_C0, KDD_DEV_C0, KDD_DEV_C0, KDD_DEV_C0,
    KDD_DEV_D0, KDD_DEV_D0, KDD_DEV_D0, KDD_DEV_D0, KDD_DEV_D0, KDD_DEV_D0,
};

STATIC const Uint8 dirtbl[] = {
    PDD_VIB_DIRECTION_FLIP,   PDD_VIB_DIRECTION_NORMAL,
    PDD_VIB_DIRECTION_LEFT,   PDD_VIB_DIRECTION_RIGHT,
    PDD_VIB_DIRECTION_NORMAL, PDD_VIB_DIRECTION_FLIP,
    PDD_VIB_DIRECTION_RIGHT,  PDD_VIB_DIRECTION_LEFT,
    PDD_VIB_DIRECTION_RIGHT,  PDD_VIB_DIRECTION_LEFT,
    PDD_VIB_DIRECTION_FLIP,   PDD_VIB_DIRECTION_NORMAL,
    PDD_VIB_DIRECTION_LEFT,   PDD_VIB_DIRECTION_RIGHT,
    PDD_VIB_DIRECTION_NORMAL, PDD_VIB_DIRECTION_FLIP,
};

/* ====================
 * Forward Declarations
 * ====================
 */

STATIC Sint32 pdVibSetUnitInfo(Sint32 port, Sint32 seqno, KDS_DEVICE *dev,
                               KDS_DEVICEINFO *info, PDS_VIBUNITINFO *ui, Uint32 *unit);
STATIC void pdVibEnumUnitCallback(Sint32 port, Sint32 seqno,
                                  KDS_DEVICE *dev, KDS_DEVICEINFO *info);

/* ====================
 * Functions
 * ====================
 */

Sint32 pdVibIsReady(Uint32 port)
{
    const KDS_DEVICEINFO *info;

    info = kdGetDeviceInfo(port);

    return (info->function & KDD_FUNC_VIBRATION) ? TRUE : FALSE;
}

Sint32 pdVibSetStopTime(Uint32 port, Uint8 *unit, Uint8 *time, Uint32 num)
{
    Sint32 i, ret;
    Uint32 data[5];
    Uint8 *p;
    Uint32 size;
    Uint16 asr;

    if (!pdVibIsReady(port)) {
        return PDD_VIBERR_NO_VIBRATOR;
    }

    data[0] = data[1] = data[2] = data[3] = data[4] = 0;
    p = (Uint8 *)data;

    asr = 0;
    for (i = 0; i < num; i++) {
        asr |= (1 << *unit++);
    }
    *p++ = (asr >> 8) & 0xff;
    *p++ = asr & 0xff;
    for (i = 0; i < num; i++) {
        *p++ = *time++;
    }

    size = num + 2;
    size = (size + 3) >> 2;
    ret = kdSetBlockWrite(port, KDD_FUNC_VIBRATION, 0, 0, 0, data, size);

    if (ret < 0) return PDD_VIBERR_BUSY;

    return PDD_VIBERR_OK;
}

Sint32 pdVibStart(Uint32 port, const PDS_VIBPARAM *param, Uint32 numunits)
{
    Sint32 i, ret;
    Uint32 vibdata[16];
    Uint8 *p;
    Uint8 flag;
    Uint8 pow;
    Sint8 power;

    if (!pdVibIsReady(port)) {
        return PDD_VIBERR_NO_VIBRATOR;
    }

    p = (Uint8 *)vibdata;

    for (i = 0; i < numunits; i++, param++) {
        flag = param->flag;
        *p++ = (param->unit << 4) | (flag & _CNT);

        power = param->power;
        if (!(flag & (_INH | _EXH))) {
            if (power == 1) {
                power = 2;
            }
            if (power == -1) {
                power = -2;
            }
        }

        if (power > 0) {
            pow = (power << 4) & 0x70;
        } else if (power < 0) {
            pow = (-power) & 7;
        } else {
            pow = 0;
        }
        pow |= (flag & (_INH | _EXH));

        *p++ = pow;
        *p++ = param->freq;
        *p++ = (flag & (_INH | _EXH)) ? param->inc : 0;
    }

    ret = kdSetSetCondition(port, KDD_FUNC_VIBRATION, vibdata, numunits);

    if (ret < 0) return PDD_VIBERR_BUSY;

    return PDD_VIBERR_OK;
}

Sint32 pdVibGetInfo(Uint32 port, PDS_VIBINFO *info)
{
    KDS_VIBRATIONINFO vib;
    KDS_DEVICEINFO *devinfo;
    Sint32 ret;

    devinfo = kdGetDeviceInfo(port);

    ret = kdDevGetVibrationInfo(&vib, devinfo);

    if (ret < 0) return PDD_VIBERR_NO_VIBRATOR;

    info->units = vib.vn;
    info->se_units = vib.se;

    return PDD_VIBERR_OK;
}

STATIC Sint32 pdVibSetUnitInfo(Sint32 port, Sint32 seqno, KDS_DEVICE *dev,
                               KDS_DEVICEINFO *info, PDS_VIBUNITINFO *ui, Uint32 *unit)
{
    Sint32 stat;
    PDVIB *vib;
    Uint8 *data;
    Uint8 vs1;

    vib = &pdgVib[port];

    if (!(info->function & KDD_FUNC_VIBRATION)) {
        stat = PDD_VIBERR_NO_VIBRATOR;
        goto end;
    }

    if (dev->response != KDD_RES_DATATRANSFER) {
        stat = PDD_VIBERR_NO_VIBRATOR;
        goto end;
    }

    data = (Uint8 *)dev->recvdata;
    data += 8;

    if (unit) *unit = (data[0] >> 4) & 15;

    vs1 = data[1];
    ui->position    = (data[0] >> 2) & 3;          /* VP  */
    ui->axis        = data[0] & 3;                 /* VD  */
    ui->pow_enable  = (vs1 & 0x80) ? TRUE : FALSE; /* PF  */
    ui->cont_enable = (vs1 & 0x40) ? TRUE : FALSE; /* CV  */
    ui->dir_enable  = (vs1 & 0x20) ? TRUE : FALSE; /* PD  */
    ui->wave_enable = (vs1 & 0x10) ? TRUE : FALSE; /* OWF */

    switch (vs1 & 15) {
        case 0x0:
            ui->min_freq = data[2];
            ui->max_freq = data[3];
            break;
        case 0x1:
            ui->min_freq = data[2];
            ui->max_freq = data[2];
            break;
        case 0xf:
            ui->min_freq = 0;
            ui->max_freq = 0;
            break;
        default:
            ui->min_freq = 0xffff; /* error */
            ui->max_freq = 0xffff; /* error */
            break;
    }

    stat = PDD_VIBERR_OK;
end:

    return stat;
}

/* Uncalled: no pdVibGetUnitInfo installs it. */
void pdVibGetUnitInfoCallback(Sint32 port, Sint32 seqno,
                              KDS_DEVICE *dev, KDS_DEVICEINFO *info)
{
    PDVIB *vib;
    Sint32 ret;

    vib = &pdgVib[port];

    if (vib->func) {
        ret = pdVibSetUnitInfo(port, seqno, dev, info, vib->buf, NULL);
        vib->func(ret, vib->param);
    }
}

STATIC void pdVibEnumUnitCallback(Sint32 port, Sint32 seqno,
                                  KDS_DEVICE *dev, KDS_DEVICEINFO *info)
{
    PDS_VIBUNITINFO unitinfo;
    PDVIB *vib;
    Sint32 ret;
    Uint32 unit;

    vib = &pdgVib[port];

    vib->flag = 0;

    if (vib->enumfunc) {
        ret = pdVibSetUnitInfo(port, seqno, dev, info, &unitinfo, &unit);
        vib->enumfunc(unit, ret, &unitinfo, vib->param);
    }

    if (ret == PDD_VIBERR_OK) {
        if (vib->vibinfo.units > vib->unit) {
            vib->unit++;
            ret = kdSetGetMediaInfoEx(port, KDD_FUNC_VIBRATION, vib->unit,
                                      pdVibEnumUnitCallback);
        }
    }
}

Sint32 pdVibEnumerateUnit(Uint32 port, PD_VIBENUMUNITCALLBACK func, Uint32 param)
{
    Sint32 ret;
    PDVIB *vib;

    vib = &pdgVib[port];

    if (vib->flag) {
        ret = PDD_VIBERR_BUSY;
        goto end;
    }

    vib->flag = 1;
    vib->buf = NULL;
    vib->param = param;
    vib->func = NULL;
    vib->enumfunc = func;
    vib->unit = 1;

    ret = pdVibGetInfo(port, &vib->vibinfo);
    if (ret < 0) goto end;

    ret = kdSetGetMediaInfoEx(port, KDD_FUNC_VIBRATION, 1,
                              pdVibEnumUnitCallback);

    if (ret < 0) {
        vib->flag = 0;
        ret = PDD_VIBERR_BUSY;
    } else {
        ret = PDD_VIBERR_OK;
    }

end:

    return ret;
}

Sint32 pdVibGetDirection(Uint32 port)
{
    const KDS_DEVICEINFO *root;
    const KDS_DEVICEINFO *ext;
    Sint32 no;

    root = kdGetDeviceInfo(rootdev[port]);
    ext  = kdGetDeviceInfo(port);

    switch (port) {
        case KDD_DEV_A2:
        case KDD_DEV_B2:
        case KDD_DEV_C2:
        case KDD_DEV_D2:
            no = 1;
            break;
        default:
            no = 0;
            break;
    }

    return dirtbl[root->connector_dir[no] * 4 + ext->connector_dir[0]];
}
