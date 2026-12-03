/* 8c0a76b0: Shinobi's Kdapi_.c (KAEDE), the Maple driver's kd* API. */
#ifndef _0A76B0_KDAPI_H
#define _0A76B0_KDAPI_H

#include <shinobi.h>
#include <kaede.h>

extern const Sint32 kdgGunModeTimeout;

Sint32 kdDevGetVibrationInfo(KDS_VIBRATIONINFO *sinfo, const KDS_DEVICEINFO *info);

#endif /* _0A76B0_KDAPI_H */
