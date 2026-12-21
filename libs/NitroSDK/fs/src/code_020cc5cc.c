#include "code_020cc5cc.h"
#include "code_020cbe2c.h"
#include "code_020cc7f0.h"
#include "file_archive_access_7.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
u32 func_020cbb2c(FSFile *file, FSFileID fileID);
u32 func_020cbba8(FSFile *file, FSArchive *archive, u32 start, u32 end, u32 d);
s32 func_020cb968(FSFile *file, void *dst, s32 len);
extern Unk020cbf14 fsi_ovt9;
extern Unk020cbf14 fsi_ovt7;
extern FSArchive fsi_arc_rom;

u32 func_020cc6e0(FSOverlayInfo *a, u32 b, u32 c, FSArchive *d, u32 e, u32 f, u32 g, u32 h) {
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
    func_020cbe2c((FSFile *) file);
    if (func_020cbba8((FSFile *) file, d, v0 + off, v0 + v1, -1) == 0) {
        return 0;
    }
    if (func_020cb968((FSFile *) file, a, 0x20) != 0x20) {
        FS_CloseFile((FSFile *) file);
        return 0;
    }
    FS_CloseFile((FSFile *) file);
    a->mTarget = b;
    FS_GetOverlayFileID(&id, a);
    if (func_020cbb2c((FSFile *) file, id) == 0) {
        return 0;
    }
    a->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
    a->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
    FS_CloseFile((FSFile *) file);
    return 1;
}

u32 func_020cc5cc(FSOverlayInfo *a, u32 b, u32 c) {
    u32 file[17];
    FSFileID id;
    Unk020cbf14 *t;
    const CARDRomRegion *p = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable0;
    const CARDRomRegion *q = &((OSSystemWork *) 0x027ffc00)->mRomHeader.mHead.mOverlayTable1;

    if (b == 0) {
        t = &fsi_ovt9;
    } else {
        t = &fsi_ovt7;
    }
    if (t->mUnk_00 != 0) {
        if ((c << 5) >= t->mUnk_04) {
            return 0;
        }
        MI_CpuCopy8((u8 *) t->mUnk_00 + (c << 5), a, 0x20);
        a->mTarget = b;
        func_020cbe2c((FSFile *) file);
        FS_GetOverlayFileID(&id, a);
        if (func_020cbb2c((FSFile *) file, id) == 0) {
            return 0;
        }
        a->mFileOffset = ((FSFile *) file)->mProp.w.mUnk_04;
        a->mFileLength = ((FSFile *) file)->mProp.w.mUnk_08 - ((FSFile *) file)->mProp.w.mUnk_04;
        FS_CloseFile((FSFile *) file);
        return 1;
    } else {
        return func_020cc6e0(a, b, c, &fsi_arc_rom, (u32) p->mOffset, p->mLength, (u32) q->mOffset, q->mLength);
    }
}
