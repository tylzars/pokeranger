#include "code_020cbb2c.h"
#include "code_020cb358.h"
#include "code_020cbe2c.h"
#include "file_archive_access_2.h"
#include "file_archive_access_7.h"
#include "code_020caef8.h"

u32 FindPath(FSFile *a, const u8 *b, void *c, void *d) {
    FileCommandData startDir;
    FSArchive *arc;
    s32 nameLen;

    if (b[0] == '/' || b[0] == '\\') {
        startDir.h.mArc = gCurrentDirectory.h.mArc;
        startDir.h.mOwnId = 0;
        startDir.h.mPos = 0;
        startDir.h.mIndex = 0;
        b++;
    } else {
        startDir = gCurrentDirectory;
        for (nameLen = 0; nameLen <= 3; nameLen++) {
            if (b[nameLen] == 0 || b[nameLen] == '/' || b[nameLen] == '\\') {
                break;
            }
            if (b[nameLen] == ':') {
                arc = FS_FindArchive(b, nameLen);
                if (arc == 0) {
                    return 0;
                }
                if (((arc->mFlag & 2) ? 1 : 0) == 0) {
                    return 0;
                }
                startDir.h.mArc = arc;
                startDir.h.mPos = 0;
                startDir.h.mIndex = 0;
                startDir.h.mOwnId = 0;
                b += nameLen + 1;
                if (b[0] == '/' || b[0] == '\\') {
                    b++;
                }
                break;
            }
        }
    }
    a->mArc = startDir.h.mArc;
    a->mPath = b;
    a->mArg = startDir;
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
    s32 requestedLen = c;
    u32 startPos = a->mPosition;
    u32 endPos = a->mProp.p.mUnk_08;
    a->mArg.w.mUnk_00 = (u32) b;
    if (c > (s32) (endPos - startPos)) {
        c = endPos - startPos;
    }
    if (c < 0) {
        c = 0;
    }
    a->mArg.w.mUnk_04 = requestedLen;
    a->mArg.w.mUnk_08 = c;
    if (d == 0) {
        a->mStat |= 4;
    }
    SendArchiveCommand(a, 0);
    if (d == 0) {
        if (FS_WaitAsync(a) != 0) {
            c = a->mPosition - startPos;
        } else {
            c = -1;
        }
    }
    return c;
}

u32 ConvertPathToFileID(FSFileID *a, const u8 *b) {
    u32 file[17];

    InitFile((FSFile *) file);
    return FindPath((FSFile *) file, b, a, 0) != 0;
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
