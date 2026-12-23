#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 MbtowcSingleByte(u16 *dest, const u8 *source, u32 limit);
u8 *MemChrBackward(const u8 *source, s32 value, u32 total);
void *memchr(const void *source, s32 value, u32 total);
void *memset(void *dest, s32 value, u32 total);
void *memcpy(void *dest, const void *source, u32 total);
void MemsetBody(u8 *dest, s32 value, u32 total);
void WriteHookNop(void);

#ifdef __cplusplus
}
#endif
