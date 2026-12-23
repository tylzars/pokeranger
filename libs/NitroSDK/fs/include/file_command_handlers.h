#pragma once

#include "types.h"
#include "file_and_archive_types.h"

// Bits of FSFile.mStat.
enum {
    FILE_STATUS_BIT_BUSY = 0x1,
    FILE_STATUS_BIT_CANCEL = 0x2,
    FILE_STATUS_BIT_SYNC = 0x4,
    FILE_STATUS_BIT_ASYNC = 0x8,
    FILE_STATUS_BIT_IS_FILE = 0x10,
    FILE_STATUS_BIT_IS_DIRECTORY = 0x20,
    FILE_STATUS_BIT_STARTED = 0x40,
    FILE_STATUS_BIT_COMMAND_MASK = FILE_STATUS_BIT_BUSY | FILE_STATUS_BIT_CANCEL | FILE_STATUS_BIT_SYNC |
                                   FILE_STATUS_BIT_ASYNC | FILE_STATUS_BIT_STARTED,
};

#ifdef __cplusplus
extern "C" {
#endif

void FSi_ReleaseCommand(FSFile *file, s32 result);

#ifdef __cplusplus
}
#endif
