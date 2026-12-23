#pragma once

#include "types.h"
#include "archive_register_load_and_command_queue.h"
#include "console_type_detection.h"
#include "rom_archive_init_and_callbacks.h"
#include "file_and_archive_types.h"

typedef struct OverlayDigest {
    /* 00 */ u8 mHash[0x14];
} OverlayDigest;

// The info of one overlay: its id, RAM address and sizes, static initializers, file id, compressed size with its flags,
// the table selector and the file offset and length.
typedef struct FSOverlayInfo {
    /* 00 */ u32 mId;
    /* 04 */ u8 *mRamAddress;
    /* 08 */ s32 mRamSize;
    /* 0c */ s32 mBssSize;
    /* 10 */ void (**mSinitInit)(void);
    /* 14 */ void (**mSinitInitEnd)(void);
    /* 18 */ s32 mFileId;
    /* 1c */ union {
        struct {
            u32 mCompressed : 24;
        } f;
        u8 bytes[4];
    } mCompressedSizeAndFlags;
    /* 20 */ u32 mTarget;
    /* 24 */ u32 mFileOffset;
    /* 28 */ u32 mFileLength;
} FSOverlayInfo;

#define ARCHIVE_SYNC_COMMANDS_MASK 0x1fc
#define ARCHIVE_NAME_SINGLE_CHAR_MAX 0xff
#define ARCHIVE_NAME_DOUBLE_CHAR_MAX 0xff00
#define FILE_DIR_ID_MASK 0xfff
#define DIR_ID_LOW12_MASK 0xfff

#ifdef __cplusplus
extern "C" {
#endif

u32 FS_UnloadOverlay(u32 selector, u32 index);
u32 FS_LoadOverlay(u32 selector, u32 index);
u32 FS_UnloadOverlayImage(FSOverlayInfo *info);
void FS_EndOverlay(FSOverlayInfo *info);
void FS_StartOverlay(FSOverlayInfo *info);
u32 FSi_CompareDigest(const OverlayDigest *expected, const u8 *data, u32 size);
u32 LoadOverlayInfo(FSOverlayInfo *info, u32 selector, u32 index);
u32 LoadOverlayInfoCore(FSOverlayInfo *info, u32 selector, u32 index, FSArchive *arc, u32 ovt9Offset, u32 ovt9Length,
                        u32 ovt7Offset, u32 ovt7Length);
void FS_GetOverlayFileID(FSFileID *fileID, FSOverlayInfo *info);
void FS_ClearOverlayImage(FSOverlayInfo *info);
s32 FSi_GetOverlayBinarySize(FSOverlayInfo *info);
u32 LoadOverlayImage(FSOverlayInfo *info);

#ifdef __cplusplus
}
#endif
