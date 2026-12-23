#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void LoadTexToBank(s32 bankMask, const void *src, u32 offset, u32 size);

#ifdef __cplusplus
}
#endif
