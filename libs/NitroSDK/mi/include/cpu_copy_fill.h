#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void MIi_CpuClearFast(u32 data, void *dstp, u32 size);
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

#ifdef __cplusplus
}
#endif
