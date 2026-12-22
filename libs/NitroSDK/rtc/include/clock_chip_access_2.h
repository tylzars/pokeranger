#pragma once

#include "types.h"
#include "clock_chip_access.h"

#ifdef __cplusplus
extern "C" {
#endif

void RtcGetResultCallback(RTCResult result, void *arg);
u32 RtcBCD2HEX(u32 bcd);

#ifdef __cplusplus
}
#endif
