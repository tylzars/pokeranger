#pragma once

#include "types.h"
#include "file_and_archive_types.h"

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

s32 BuildFullPath(FSFile *file);
s32 FindEntryByPath(FSFile *file);
s32 ReadNextDirectoryItem(FSFile *file);
s32 SetFileDirectory(FSFile *file);
s32 WriteAtFilePosition(FSFile *file);
s32 ReadAtFilePosition(FSFile *file);
s32 SetFileDirectoryByNumber(FSFile *file, u32 dirId);
void CopyArchiveTableBytes(SyncReadParam *ctx, void *dst, u32 len);

#ifdef __cplusplus
}
#endif
