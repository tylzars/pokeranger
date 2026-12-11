#pragma once

#include "types.h"
#include "code_020c2910.h"
#include "code_020c44b4.h"

#ifdef __cplusplus
extern "C" {
#endif

void GX_LoadClearImageDepth(const void *src, u32 size);
void GX_LoadClearImageColor(const void *src, u32 size);
void GX_BeginLoadClearImage(void);

#ifdef __cplusplus
}
#endif
