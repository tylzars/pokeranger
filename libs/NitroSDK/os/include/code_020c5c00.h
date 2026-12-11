#pragma once

#include "registers.h"
#include "types.h"
#include "interrupt_control_4.h"

#ifdef __cplusplus
extern "C" {
#endif

OSIrqMask OS_SetIrqMask(OSIrqMask intr);
void OSi_EnterTimerCallback(s32 timerNo, void (*callback)(u32), s32 arg);

#ifdef __cplusplus
}
#endif
