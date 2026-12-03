/* 8c10ad48: sg_sd's sd_pstm_get_vol_. */
#ifndef _10AD48_SD_PSTM_GET_VOL_H
#define _10AD48_SD_PSTM_GET_VOL_H

#include "sg_sd_private.h"

SDE_ERR sdPstmGetVol(SDPSTM handle, const Sint8 target_slot, Sint8 *vol);

#endif /* _10AD48_SD_PSTM_GET_VOL_H */
