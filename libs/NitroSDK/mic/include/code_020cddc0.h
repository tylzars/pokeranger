#pragma once

#include "types.h"
#include "microphone_sampling_2.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 ReadMicSample(s32 samplingType, void *dstBuf);
s32 StartMicSample(s32 samplingType, void *dstBuf, void (*callback)(u32, u32), u32 callbackArg);

#ifdef __cplusplus
}
#endif
