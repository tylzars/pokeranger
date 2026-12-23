#include "code_020cc5cc.h"
#include "code_020cbe2c.h"
#include "code_020cc7f0.h"
#include "file_archive_access_7.h"
#include "code_020cbf14.h"
#include "code_020cbb2c.h"
#include "code_020cb968.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);

u32 LoadOverlayInfoCore(FSOverlayInfo *a, u32 b, u32 c, FSArchive *d, u32 e, u32 f, u32 g, u32 h) {
    u32 file[17];
    FSFileID id;
    u32 off;
    u32 v0;
    u32 v1;

    if (b == 0) {
        v0 = e;
        v1 = f;
    } else {
        v0 = g;
        v1 = h;
    }
    off = c << 5;
    if (off >= v1) {
        return 0;
    }
    InitFile((FSFile *) file);
    if (OpenFileDirect((FSFile *) file, d, v0 + off, v0 + v1, -1) == 0) {
        return 0;
    }
    if (ReadFile((FSFile *) file, a, 0x20) != 0x20) {
        FS_CloseFile((FSFile *) file);
        return 0;
    }
    FS_CloseFile((FSFile *) file);
    a->mTarget = b;
    FS_GetOverlayFileID(&id, a);
    if (OpenFileFast((FSFile *) file, id) == 0) {
        return 0;
    }
    a->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
    a->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
    FS_CloseFile((FSFile *) file);
    return 1;
}

u32 LoadOverlayInfo(FSOverlayInfo *a, u32 b, u32 c) {
    u32 file[17];
    FSFileID id;
    OverlayTableImage *table;
    const CARDRomRegion *ovt9Region = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable0;
    const CARDRomRegion *ovt7Region = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable1;

    if (b == 0) {
        table = &fsi_ovt9;
    } else {
        table = &fsi_ovt7;
    }
    if (table->mData != 0) {
        if ((c << 5) >= table->mSize) {
            return 0;
        }
        MI_CpuCopy8((u8 *) table->mData + (c << 5), a, 0x20);
        a->mTarget = b;
        InitFile((FSFile *) file);
        FS_GetOverlayFileID(&id, a);
        if (OpenFileFast((FSFile *) file, id) == 0) {
            return 0;
        }
        a->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
        a->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
        FS_CloseFile((FSFile *) file);
        return 1;
    } else {
        return LoadOverlayInfoCore(a, b, c, &fsi_arc_rom, (u32) ovt9Region->mOffset, ovt9Region->mLength,
                                   (u32) ovt7Region->mOffset, ovt7Region->mLength);
    }
}
