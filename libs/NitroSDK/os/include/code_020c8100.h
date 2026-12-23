#pragma once

#include "types.h"
#include "interrupt_control_7.h"
#include "code_020c6950.h"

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
