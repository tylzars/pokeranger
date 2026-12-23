#pragma once

#include "types.h"
#include "file_archive_access_7.h"

// An FSFile whose contents may be LZ compressed.
struct CompressibleFile : FSFile {
    /* 44 */ u32 mIsCompressed : 1;
};

u32 OpenCompressibleFile(CompressibleFile *file, const char *path, ...);
