#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OpenFileFast(FSFile *file, FSFileID fileId);
u32 OpenFileDirect(FSFile *file, FSArchive *arc, u32 start, u32 end, u32 fileId);
u32 ConvertPathToFileID(FSFileID *fileId, const u8 *path);
s32 ReadFileCore(FSFile *file, void *dst, s32 len, u32 isAsync);
u32 FindPath(FSFile *file, const u8 *path, void *result, void *dir);

#ifdef __cplusplus
}
#endif
