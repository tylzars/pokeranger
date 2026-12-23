#pragma once

#include "types.h"
#include "file_and_archive_types.h"
#include "file_command_handlers.h"

typedef u32 OSIntrMode;

enum {
    ARCHIVE_COMMAND_RESULT_SUCCESS = 0,
    ARCHIVE_COMMAND_RESULT_FAILED = 1,
    ARCHIVE_COMMAND_RESULT_PENDING = 2,
    ARCHIVE_COMMAND_RESULT_CANCELED = 3,
    ARCHIVE_COMMAND_RESULT_UNSUPPORTED = 4,
    ARCHIVE_COMMAND_RESULT_RUNNING_IN_BACKGROUND = 6,
    ARCHIVE_COMMAND_RESULT_USE_DEFAULT = 7,
    ARCHIVE_COMMAND_RESULT_NOT_HANDLED = 8,
};

#define ARCHIVE_SYNC_COMMAND_BITS_MASK 0x1fc

#ifdef __cplusplus
extern "C" {
#endif

void NotifyArchiveAsyncEnd(FSArchive *arc, FSResult result);
void SetArchiveProc(FSArchive *arc, FS_ARCHIVE_PROC_FUNC proc, u32 flags);
u32 ResumeArchive(FSArchive *arc);
u32 SuspendArchive(FSArchive *arc);
u32 LoadArchiveTables(FSArchive *arc, u32 mem, u32 size);
u32 LoadArchive(FSArchive *arc, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, FS_ARCHIVE_READ_FUNC read,
                FS_ARCHIVE_WRITE_FUNC write);
u32 RegisterArchiveName(FSArchive *arc, const u8 *name, s32 nameLen);
FSArchive *FS_FindArchive(const u8 *name, s32 nameLen);
void InitArchive(FSArchive *arc);
u32 SendArchiveCommand(FSFile *file, u32 command);
BOOL FSi_ExecuteSyncCommand(FSFile *file);
void FSi_ExecuteAsyncCommand(FSFile *file);
FSFile *NextCommand(FSArchive *arc);
s32 FSi_ReadMemoryCore(FSArchive *arc, void *dst, u32 src, u32 len);
s32 WriteMemCallback(FSArchive *arc, const void *src, u32 dst, u32 len);
s32 ReadMemCallback(FSArchive *arc, void *dst, u32 src, u32 len);
u32 FSi_GetPackedName(const u8 *name, s32 nameLen);

#ifdef __cplusplus
}
#endif

extern FileCommandData gCurrentDirectory;
extern FSArchive *arc_list;
