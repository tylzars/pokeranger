#pragma once

#include "types.h"
#include "file_command_handlers.h"
#include "file_archive_access_3.h"
#include "sound_archive_load.h"

typedef enum ArchiveCommand {
    ARCHIVE_COMMAND_INDEX_MOVE_DIR_CURSOR = 2,
    ARCHIVE_COMMAND_INDEX_LIST_DIR_ENTRY = 3,
    ARCHIVE_COMMAND_INDEX_OPEN_BY_RANGE = 7,
    ARCHIVE_COMMAND_INDEX_START_RUN = 9,
    ARCHIVE_COMMAND_INDEX_STOP_RUN = 10,
    ARCHIVE_COMMAND_INDEX_UNSET = 14
} ArchiveCommand;

#ifdef __cplusplus
extern "C" {
#endif

u32 FS_WaitAsync(FSFile *file);
u32 FS_CloseFile(FSFile *file);
u32 FS_OpenFile(FSFile *file, const u8 *path);

#ifdef __cplusplus
}
#endif
