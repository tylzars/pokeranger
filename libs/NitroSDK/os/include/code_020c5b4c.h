#pragma once

#include "registers.h"
#include "types.h"
#include "interrupt_control_4.h"

#ifdef __cplusplus
extern "C" {
#endif

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);

#ifdef __cplusplus
}
#endif
