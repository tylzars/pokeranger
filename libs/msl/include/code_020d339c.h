#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 func_020d339c(u16 *dest, const u8 *source, u32 limit);
u8 *MemChrBackward(const u8 *source, s32 value, u32 total);
u8 *func_020d3400(const u8 *source, s32 value, u32 total);
void *func_020d342c(void *dest, s32 value, u32 total);
void *func_020d3440(void *dest, const void *source, u32 total);
void MemsetBody(u8 *dest, s32 value, u32 total);
void WriteHookNop(void);

#ifdef __cplusplus
}
#endif
