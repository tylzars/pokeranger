#pragma once

#include "types.h"
#include "decompression_context_and_init.h"
#include "sound_archive_load.h"

struct FsFileCopy {
    /* 00 */ u32 mWords[0x11];
};

extern "C" {
void DC_FlushRange(const void *a, u32 b);
s32 MI_ReadUncompLZ8(MIUncompContextLZ *a, void *b, s32 c);
}

BOOL ReadFileData(FSFile *file, void *buffer, s32 maxSize, ...);
u32 GetFileDataSize(FSFile *file);

extern s32 gCompressionHeader;
