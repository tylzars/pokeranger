#pragma once

#include "registers.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void MI_SetWramBank(u32 bank);
void MIi_CheckDma0SourceAddress(u32 dmaNo, const void *src, u32 size, u32 dir);
void MIi_CheckAnotherAutoDMA(u32 dmaNo, u32 dmaType);
void MI_StopDma(u32 dmaNo);
void MI_WaitDma(u32 dmaNo);
void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg);
void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size);
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void MIi_CpuClear16(u16 data, void *destp, s32 size);
void MIi_CpuCopy16(const void *srcp, void *destp, s32 size);

#ifdef __cplusplus
}
#endif
