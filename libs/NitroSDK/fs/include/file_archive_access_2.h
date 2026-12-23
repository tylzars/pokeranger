#pragma once

#include "types.h"
#include "file_and_archive_types.h"

typedef u32 OSIntrMode;

#ifdef __cplusplus
extern "C" {
#endif

FSArchive *FS_FindArchive(const u8 *name, s32 nameLen);

#ifdef __cplusplus
}
#endif
