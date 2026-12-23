#pragma once

#include "types.h"
#include "file_command_handlers.h"
#include "file_and_archive_types.h"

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

u32 FSi_ExecuteSyncCommand(FSFile *file);
void FSi_ExecuteAsyncCommand(FSFile *file);

#ifdef __cplusplus
}
#endif
