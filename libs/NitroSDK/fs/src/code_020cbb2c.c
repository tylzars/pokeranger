#include "code_020cbb2c.h"
#include "code_020cb358.h"
#include "code_020cbe2c.h"
#include "file_archive_access_2.h"
#include "file_archive_access_7.h"
#include "code_020caef8.h"

u32 FindPath(FSFile *a, const u8 *b, void *c, void *d) {
    FileCommandData e;
    FSArchive *g;
    s32 h;

    if (b[0] == '/' || b[0] == '\\') {
        e.h.mArc = gCurrentDirectory.h.mArc;
        e.h.mOwnId = 0;
        e.h.mPos = 0;
        e.h.mIndex = 0;
        b++;
    } else {
        e = gCurrentDirectory;
        for (h = 0; h <= 3; h++) {
            if (b[h] == 0 || b[h] == '/' || b[h] == '\\') {
                break;
            }
            if (b[h] == ':') {
                g = FS_FindArchive(b, h);
                if (g == 0) {
                    return 0;
                }
                if (((g->mFlag & 2) ? 1 : 0) == 0) {
                    return 0;
                }
                e.h.mArc = g;
                e.h.mPos = 0;
                e.h.mIndex = 0;
                e.h.mOwnId = 0;
                b += h + 1;
                if (b[0] == '/' || b[0] == '\\') {
                    b++;
                }
                break;
            }
        }
    }
    a->mArc = e.h.mArc;
    a->mPath = b;
    a->mArg = e;
    if (d != 0) {
        a->mFindDirectory = 1;
        a->mResult = d;
    } else {
        a->mFindDirectory = 0;
        a->mResult = c;
    }
    return SendArchiveCommand(a, 4);
}

s32 ReadFileCore(FSFile *a, void *b, s32 c, u32 d) {
    s32 g = c;
    u32 e = a->mPosition;
    u32 f = a->mProp.p.mUnk_08;
    a->mArg.w.mUnk_00 = (u32) b;
    if (c > (s32) (f - e)) {
        c = f - e;
    }
    if (c < 0) {
        c = 0;
    }
    a->mArg.w.mUnk_04 = g;
    a->mArg.w.mUnk_08 = c;
    if (d == 0) {
        a->mStat |= 4;
    }
    SendArchiveCommand(a, 0);
    if (d == 0) {
        if (FS_WaitAsync(a) != 0) {
            c = a->mPosition - e;
        } else {
            c = -1;
        }
    }
    return c;
}

u32 ConvertPathToFileID(FSFileID *a, const u8 *b) {
    u32 f[17];

    InitFile((FSFile *) f);
    return FindPath((FSFile *) f, b, a, 0) != 0;
}

u32 OpenFileDirect(FSFile *a, FSArchive *b, u32 c, u32 d, u32 e) {
    a->mArc = b;
    a->mArg.w.mUnk_08 = e;
    a->mArg.w.mUnk_00 = c;
    a->mArg.w.mUnk_04 = d;
    if (SendArchiveCommand(a, 7) == 0) {
        return 0;
    }
    a->mStat |= 0x10;
    a->mStat &= ~0x20;
    return 1;
}

u32 OpenFileFast(FSFile *a, FSFileID b) {
    if (b.mArc == 0) {
        return 0;
    }
    a->mArc = b.mArc;
    a->mArg.d.mId = b;
    if (SendArchiveCommand(a, 6) == 0) {
        return 0;
    }
    a->mStat |= 0x10;
    a->mStat &= ~0x20;
    return 1;
}
