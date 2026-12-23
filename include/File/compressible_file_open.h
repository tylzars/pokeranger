#pragma once

#include "types.h"
#include "file_open_read_and_seek.h"

// An FSFile whose contents may be LZ compressed.
struct CompressibleFile : FSFile {
    /* 44 */ u32 mIsCompressed : 1;
};

static inline BOOL IsFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

BOOL OpenCompressibleFile(CompressibleFile *file, const char *path, ...);
