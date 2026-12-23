#include "code_020cc5cc.h"
#include "code_020cbe2c.h"
#include "code_020cc7f0.h"
#include "file_archive_access_7.h"
#include "code_020cbf14.h"
#include "code_020cbb2c.h"
#include "code_020cb968.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

u32 LoadOverlayInfoCore(FSOverlayInfo *info, u32 selector, u32 index, FSArchive *arc, u32 ovt9Offset, u32 ovt9Length,
                        u32 ovt7Offset, u32 ovt7Length) {
    u32 file[17];
    FSFileID id;
    u32 off;
    u32 v0;
    u32 v1;

    if (selector == 0) {
        v0 = ovt9Offset;
        v1 = ovt9Length;
    } else {
        v0 = ovt7Offset;
        v1 = ovt7Length;
    }
    off = index << 5;
    if (off >= v1) {
        return 0;
    }
    InitFile((FSFile *) file);
    if (OpenFileDirect((FSFile *) file, arc, v0 + off, v0 + v1, -1) == 0) {
        return 0;
    }
    if (ReadFile((FSFile *) file, info, 0x20) != 0x20) {
        FS_CloseFile((FSFile *) file);
        return 0;
    }
    FS_CloseFile((FSFile *) file);
    info->mTarget = selector;
    FS_GetOverlayFileID(&id, info);
    if (OpenFileFast((FSFile *) file, id) == 0) {
        return 0;
    }
    info->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
    info->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
    FS_CloseFile((FSFile *) file);
    return 1;
}

u32 LoadOverlayInfo(FSOverlayInfo *info, u32 selector, u32 index) {
    u32 file[17];
    FSFileID id;
    OverlayTableImage *table;
    const CARDRomRegion *ovt9Region = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable0;
    const CARDRomRegion *ovt7Region = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable1;

    if (selector == 0) {
        table = &fsi_ovt9;
    } else {
        table = &fsi_ovt7;
    }
    if (table->mData != 0) {
        if ((index << 5) >= table->mSize) {
            return 0;
        }
        MI_CpuCopy8((u8 *) table->mData + (index << 5), info, 0x20);
        info->mTarget = selector;
        InitFile((FSFile *) file);
        FS_GetOverlayFileID(&id, info);
        if (OpenFileFast((FSFile *) file, id) == 0) {
            return 0;
        }
        info->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
        info->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
        FS_CloseFile((FSFile *) file);
        return 1;
    } else {
        return LoadOverlayInfoCore(info, selector, index, &fsi_arc_rom, (u32) ovt9Region->mOffset, ovt9Region->mLength,
                                   (u32) ovt7Region->mOffset, ovt7Region->mLength);
    }
}
