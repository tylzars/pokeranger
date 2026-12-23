#pragma once

#include "types.h"
#include "file_archive_access_7.h"

// An FSFile whose contents may be LZ compressed.
struct CompressibleFile {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u32 mIsCompressed : 1;
};

u32 OpenCompressibleFile(FSFile *file, const char *path, ...);
