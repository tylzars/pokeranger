#pragma once

#include "types.h"

typedef u32 OSIrqMask;

typedef struct OSIrqCallbackInfo {
    /* 00 */ void (*mFunc)(u32);
    /* 04 */ u32 mEnable;
    /* 08 */ u32 mArg;
} OSIrqCallbackInfo;

extern void (*data_027c0000[22])(void);

#define HW_DTCM 0x027e0000
#define IRQ_CHECK_FLAGS (*OFFSET_PTR(u32, &OSi_IrqThreadQueue, 0x3ff8))
#define DTCM_STACKS_END OFFSET_PTR(u8, &OSi_IrqThreadQueue, 0x3f80)

#ifdef __cplusplus
extern "C" {
#endif

void OSi_IrqCallback(int index);
u32 OS_EnableInterrupts(void);

#ifdef __cplusplus
}
#endif

extern OSIrqCallbackInfo OSi_IrqCallbackInfo[8];
