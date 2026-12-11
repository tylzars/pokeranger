#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL RtcSendPxiCommand(u32 command);
BOOL RTCi_WriteRawStatus2Async(void);
BOOL RTCi_ReadRawTimeAsync(void);

#ifdef __cplusplus
}
#endif
