#pragma once

#include "types.h"
#include "memory_init_and_decompression_context.h"
#include "File/compressible_file_open.h"

extern "C" {
void DC_FlushRange(const void *startAddr, u32 nBytes);
s32 MI_ReadUncompLZ8(MIUncompContextLZ *context, void *input, s32 inputSize);
}

BOOL ReadFileData(CompressibleFile *file, void *buffer, s32 maxSize, ...);
u32 GetFileDataSize(CompressibleFile *file);

extern u32 gCompressionHeader;

static inline u32 GetFileBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline u32 GetFileTotalSize(CompressibleFile *file, s32 count) {
    return GetFileDataSize(file) * count;
}
