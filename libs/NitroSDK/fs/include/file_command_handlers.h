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

typedef struct SyncReadParam {
    /* 00 */ FSArchive *mArc;
    /* 04 */ u32 mPos;
} SyncReadParam;

struct FSDirEntry {
    /* 00 */ FileCommandData mUnk_00;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ u8 mUnk_14[0x80];
};

#ifdef __cplusplus
extern "C" {
#endif

void FSi_ReleaseCommand(FSFile *file, FSResult result);
s32 OpenFileFastCommand(FSFile *file);
s32 OpenFileDirectCommand(FSFile *file);
s32 CloseFileCommand(FSFile *file);
s32 BuildFullPath(FSFile *file);
s32 FindEntryByPath(FSFile *file);
s32 ReadNextDirectoryItem(FSFile *file);
s32 SetFileDirectory(FSFile *file);
s32 WriteAtFilePosition(FSFile *file);
s32 ReadAtFilePosition(FSFile *file);
s32 SetFileDirectoryByNumber(FSFile *file, u32 dirId);
void CopyArchiveTableBytes(SyncReadParam *ctx, void *dst, u32 len);
s32 FSi_StrNICmp(const u8 *str1, const u8 *str2, u32 len);

#ifdef __cplusplus
}
#endif
