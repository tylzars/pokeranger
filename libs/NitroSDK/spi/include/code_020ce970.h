#pragma once

#include "types.h"
#include "code_020ce710.h"
#include "code_020ce7cc.h"

#define MICROPHONE_BUFFER_ALIGNMENT_MASK 0x1f
#define MICROPHONE_MIN_SAMPLING_RATE 0x400
#define POWER_SWITCH_OFF 0
#define POWER_SWITCH_ON 1

#ifdef __cplusplus
extern "C" {
#endif

void PMi_CommonCallback(u32 tag, u32 data, u32 err);

#ifdef __cplusplus
}
#endif
