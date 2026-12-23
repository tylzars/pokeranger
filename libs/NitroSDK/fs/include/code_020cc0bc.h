#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 ReadDummyCallback(FSArchive *arc, void *dst, u32 src, u32 len);

#ifdef __cplusplus
}
#endif
