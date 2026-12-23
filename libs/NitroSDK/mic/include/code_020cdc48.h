#pragma once

#include "types.h"
#include "code_020c6950.h"
#include "microphone_sampling_2.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 SendMicCommand(u32 samplingType);
void MicCommonCallback(u32 tag, u32 data, u32 err);
s32 ReadMicSample(s32 samplingType, void *dstBuf);
s32 StartMicSample(s32 samplingType, void *dstBuf, void (*callback)(u32, u32), u32 callbackArg);
void MIC_Init(void);

#ifdef __cplusplus
}
#endif

extern MICWork micWork;
