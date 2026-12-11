#pragma once

#include "types.h"
#include "interrupt_control_4.h"

#ifdef __cplusplus
extern "C" {
#endif

void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg);

#ifdef __cplusplus
}
#endif
