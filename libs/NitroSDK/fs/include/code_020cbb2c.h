#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OpenFileFast(FSFile *file, FSFileID id);
u32 OpenFileDirect(FSFile *file, FSArchive *arc, u32 start, u32 end, u32 id);
u32 ConvertPathToFileID(FSFileID *id, const u8 *path);
s32 ReadFileCore(FSFile *file, void *dst, s32 len, u32 sync);
u32 FindPath(FSFile *file, const u8 *path, void *result, void *dir);

#ifdef __cplusplus
}
#endif
