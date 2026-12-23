#pragma once

#include "types.h"
#include "file_and_archive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void NotifyArchiveAsyncEnd(FSArchive *arc, s32 result);
void SetArchiveProc(FSArchive *arc, FS_ARCHIVE_PROC_FUNC proc, u32 flags);
u32 ResumeArchive(FSArchive *arc);
u32 SuspendArchive(FSArchive *arc);
u32 LoadArchiveTables(FSArchive *arc, u32 mem, u32 size);
u32 LoadArchive(FSArchive *arc, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, FS_ARCHIVE_READ_FUNC read,
                FS_ARCHIVE_WRITE_FUNC write);
u32 RegisterArchiveName(FSArchive *arc, const u8 *name, s32 nameLen);

#ifdef __cplusplus
}
#endif

extern FileCommandData gCurrentDirectory;
extern FSArchive *arc_list;
