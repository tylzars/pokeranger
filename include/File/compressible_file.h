#pragma once

#include "types.h"
#include "file_open_read_and_seek.h"
#include "memory_init_and_decompression_context.h"

// An FSFile whose contents may be LZ compressed.
struct CompressibleFile : FSFile {
    /* 44 */ u32 mIsCompressed : 1;
};

static inline BOOL IsFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

BOOL OpenCompressibleFile(CompressibleFile *file, const char *path, ...);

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

CompressibleFile *InitAndOpenFile(CompressibleFile *file, const char *path, ...);
