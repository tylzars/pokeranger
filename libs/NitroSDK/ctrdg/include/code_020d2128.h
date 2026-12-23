#pragma once

#include "types.h"
#include "code_020d23c4.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 AccessCartridge(u32 address, u32 value, void *dst, u32 mode);
s32 ReadCartridge32(u32 address, void *dst);
s32 CopyCartridge(u32 dmaNo, void *src, void *dst, u32 size, u32 mode);
s32 CopyCartridge16(u32 src, void *dst, u32 size);

#ifdef __cplusplus
}
#endif
