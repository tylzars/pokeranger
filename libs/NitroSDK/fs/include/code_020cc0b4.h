#pragma once

#include "types.h"
#include "file_and_archive_types.h"

enum {
    ARCHIVE_RESULT_SUCCESS = 0,
    ARCHIVE_RESULT_FAILED = 1,
    ARCHIVE_RESULT_PENDING = 2,
    ARCHIVE_RESULT_CANCELED = 3,
    ARCHIVE_RESULT_UNSUPPORTED = 4,
    ARCHIVE_RESULT_RUNNING_IN_BACKGROUND = 6,
    ARCHIVE_RESULT_USE_DEFAULT = 7,
    ARCHIVE_RESULT_NOT_HANDLED = 8,
};

#ifdef __cplusplus
extern "C" {
#endif

s32 FSi_EmptyArchiveProc(FSFile *file, u32 command);

#ifdef __cplusplus
}
#endif
