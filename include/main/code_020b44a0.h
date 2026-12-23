#pragma once

#include "types.h"
#include "decompression_context_and_init.h"
#include "main/code_020b45b8.h"

extern "C" {
void DC_FlushRange(const void *a, u32 b);
s32 MI_ReadUncompLZ8(MIUncompContextLZ *a, void *b, s32 c);
}

BOOL ReadFileData(CompressibleFile *file, void *buffer, s32 maxSize, ...);
u32 GetFileDataSize(CompressibleFile *file);

extern s32 gCompressionHeader;
