#pragma once

#include "types.h"
#include "microphone_sampling_2.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 ReadMicSample(s32 a, void *b);
s32 StartMicSample(s32 a, void *b, void (*c)(u32, u32), u32 d);

#ifdef __cplusplus
}
#endif
