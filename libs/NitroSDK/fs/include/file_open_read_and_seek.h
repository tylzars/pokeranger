#pragma once

#include "types.h"
#include "file_command_handlers.h"
#include "file_and_archive_types.h"
#include "archive_register_load_and_command_queue.h"

typedef enum ArchiveCommand {
    ARCHIVE_COMMAND_INDEX_MOVE_DIR_CURSOR = 2,
    ARCHIVE_COMMAND_INDEX_LIST_DIR_ENTRY = 3,
    ARCHIVE_COMMAND_INDEX_OPEN_BY_RANGE = 7,
    ARCHIVE_COMMAND_INDEX_START_RUN = 9,
    ARCHIVE_COMMAND_INDEX_STOP_RUN = 10,
    ARCHIVE_COMMAND_INDEX_UNSET = 14
} ArchiveCommand;

#define FS_NAME_MAX 0x7f
#define FS_ARCHIVE_REGISTERED 0x001
#define ARCHIVE_FLAG_LOADED 0x002
#define FS_ARCHIVE_STOPPED 0x008
#define ARCHIVE_FLAG_RUNNING 0x010
#define ARCHIVE_FLAG_CANCEL_PENDING 0x020
#define FS_ARCHIVE_STOP_REQUESTED 0x040
#define ARCHIVE_FLAG_UNLOADING 0x080
#define FS_ARCHIVE_ASYNC_BUSY 0x100
#define FS_ARCHIVE_SYNC_BUSY 0x200
#define FILE_STAT_BUSY 0x01
#define FS_FILE_CANCEL_REQUESTED 0x02
#define FILE_STAT_SYNC 0x04
#define FILE_STAT_ASYNC 0x08
#define FILE_STAT_IS_FILE 0x10
#define FILE_STAT_IS_DIRECTORY 0x20
#define FILE_STAT_STARTED 0x40
#define FILE_STAT_COMMAND_MASK                                                                                         \
    (FILE_STAT_BUSY | FS_FILE_CANCEL_REQUESTED | FILE_STAT_SYNC | FILE_STAT_ASYNC | FILE_STAT_STARTED)
#define FS_COMMAND_READ 0
#define FS_COMMAND_WRITE 1
#define ARCHIVE_COMMAND_MOVE_DIR_CURSOR 2
#define ARCHIVE_COMMAND_LIST_DIR_ENTRY 3
#define FS_COMMAND_FIND_PATH 4
#define FS_COMMAND_GET_PATH 5
#define FS_COMMAND_OPEN_BY_ID 6
#define ARCHIVE_COMMAND_OPEN_BY_RANGE 7
#define FS_COMMAND_CLOSE 8
#define ARCHIVE_COMMAND_UNSET 0xe
#define ARCHIVE_COMMAND_START_RUN 9
#define ARCHIVE_COMMAND_STOP_RUN 10
#define ARCHIVE_RESULT_SUCCESS 0
#define ARCHIVE_RESULT_FAILED 1
#define ARCHIVE_RESULT_PENDING 2
#define ARCHIVE_RESULT_CANCELED 3
#define ARCHIVE_RESULT_UNSUPPORTED 4
#define FS_RESULT_ERROR 5
#define ARCHIVE_RESULT_RUNNING_IN_BACKGROUND 6
#define ARCHIVE_RESULT_USE_DEFAULT 7
#define ARCHIVE_RESULT_NOT_HANDLED 8
#define FS_ARCHIVE_HAS(arc, mask) ((((arc)->flag & (mask))) ? TRUE : FALSE)
#define FS_FILE_HAS(file, mask) ((((file)->stat & (mask))) ? TRUE : FALSE)

#ifdef __cplusplus
extern "C" {
#endif

u32 SeekFile(FSFile *file, s32 offset, s32 mode);
s32 ReadFile(FSFile *file, void *buffer, s32 length);
void CancelFile(FSFile *file);
BOOL FS_WaitAsync(FSFile *file);
BOOL FS_CloseFile(FSFile *file);
BOOL FS_OpenFile(FSFile *file, const u8 *path);
u32 OpenFileFast(FSFile *file, FSFileID fileId);
u32 OpenFileDirect(FSFile *file, FSArchive *arc, u32 start, u32 end, u32 fileId);
u32 ConvertPathToFileID(FSFileID *fileId, const u8 *path);
s32 ReadFileCore(FSFile *file, void *dst, s32 len, u32 isAsync);
u32 FindPath(FSFile *file, const u8 *path, void *result, void *dir);
void InitFile(FSFile *file);

#ifdef __cplusplus
}
#endif
