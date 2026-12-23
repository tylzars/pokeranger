#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 WriteDummyCallback(FSArchive *arc, const void *src, u32 dst, u32 len);

#ifdef __cplusplus
}
#endif
