#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void MI_CpuFill8(void *dstp, u32 data, u32 size);
void FillWords(u32 data, void *destp, u32 size);

#ifdef __cplusplus
}
#endif
