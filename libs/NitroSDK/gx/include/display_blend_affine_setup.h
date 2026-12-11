#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void G2x_SetBlendBrightnessExt_(vu16 *reg, u32 plane1, u32 plane2, u32 ev1, u32 ev2, s32 brightness);

#ifdef __cplusplus
}
#endif
