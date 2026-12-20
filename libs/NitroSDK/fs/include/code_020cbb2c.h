#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 func_020cbb2c(FSFile *file, FSFileID id);
u32 func_020cbba8(FSFile *file, FSArchive *arc, u32 start, u32 end, u32 id);
u32 func_020cbc00(FSFileID *id, const u8 *path);
s32 func_020cbc44(FSFile *file, void *dst, s32 len, u32 sync);
u32 func_020cbccc(FSFile *file, const u8 *path, void *result, void *dir);

#ifdef __cplusplus
}
#endif
