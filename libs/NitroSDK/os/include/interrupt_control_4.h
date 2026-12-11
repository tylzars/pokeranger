#pragma once

#include "types.h"

typedef u32 OSIrqMask;

typedef struct OSIrqCallbackInfo {
    /* 00 */ void (*mFunc)(u32);
    /* 04 */ u32 mEnable;
    /* 08 */ u32 mArg;
} OSIrqCallbackInfo;

extern void (*data_027c0000[22])(void);

#ifdef __cplusplus
extern "C" {
#endif

void OSi_IrqCallback(int index);

#ifdef __cplusplus
}
#endif
