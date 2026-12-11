#pragma once

#include "types.h"
#include "interrupt_control_4.h"

extern void (*data_027c0004[22])(void);

#ifdef __cplusplus
extern "C" {
#endif

void OS_SetIrqFunction(u32 intrBit, void (*function)(u32));

#ifdef __cplusplus
}
#endif
