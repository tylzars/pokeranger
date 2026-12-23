#pragma once

#include "types.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "console_type_detection.h"

#ifdef __cplusplus
extern "C" {
#endif

void StopDmaSendPxiThenWaitForReset(u32 resetParameter);
void SendPxiWordUntilResultZero(u32 command);
void OSi_CommonCallback(u32 tag, u32 data);
void OS_InitReset(void);
void OS_GetMacAddress(void *macAddress);

#ifdef __cplusplus
}
#endif

extern vu16 OSi_IsResetOccurred;
