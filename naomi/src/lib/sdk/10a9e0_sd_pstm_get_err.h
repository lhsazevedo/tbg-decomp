/* 8c10a9e0: sg_sd's sd_pstm_get_err_. */
#ifndef _10A9E0_SD_PSTM_GET_ERR_H
#define _10A9E0_SD_PSTM_GET_ERR_H

#include "sg_sd_private.h"

SDE_ERR sdPstmGetErr(SDPSTM handle, const Sint8 target_slot, Uint32 *pstm_err);

#endif /* _10A9E0_SD_PSTM_GET_ERR_H */
