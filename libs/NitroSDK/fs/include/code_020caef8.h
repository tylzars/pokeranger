#pragma once

#include "types.h"
#include "sound_archive_load.h"

#ifdef __cplusplus
extern "C" {
#endif

void func_020caef8(FSArchive *arc, s32 result);
void func_020caf78(FSArchive *arc, FS_ARCHIVE_PROC_FUNC proc, u32 flags);
u32 func_020caf98(FSArchive *arc);
u32 func_020cb014(FSArchive *arc);
u32 func_020cb0a4(FSArchive *arc, u32 mem, u32 size);
u32 func_020cb1d0(FSArchive *arc, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, FS_ARCHIVE_READ_FUNC read,
                  FS_ARCHIVE_WRITE_FUNC write);
u32 func_020cb248(FSArchive *arc, const u8 *name, s32 nameLen);

#ifdef __cplusplus
}
#endif

extern Unk020f88cc data_020f88cc;
extern FSArchive *arc_list;
