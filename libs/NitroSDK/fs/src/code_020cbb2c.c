#include "code_020cbb2c.h"
#include "code_020cb358.h"
#include "code_020cbe2c.h"
#include "file_archive_access_2.h"
#include "file_archive_access_7.h"
#include "code_020caef8.h"

u32 FindPath(FSFile *file, const u8 *path, void *result, void *dir) {
    FileCommandData startDir;
    FSArchive *arc;
    s32 nameLen;

    if (path[0] == '/' || path[0] == '\\') {
        startDir.h.mArc = gCurrentDirectory.h.mArc;
        startDir.h.mOwnId = 0;
        startDir.h.mPos = 0;
        startDir.h.mIndex = 0;
        path++;
    } else {
        startDir = gCurrentDirectory;
        for (nameLen = 0; nameLen <= 3; nameLen++) {
            if (path[nameLen] == 0 || path[nameLen] == '/' || path[nameLen] == '\\') {
                break;
            }
            if (path[nameLen] == ':') {
                arc = FS_FindArchive(path, nameLen);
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
                path += nameLen + 1;
                if (path[0] == '/' || path[0] == '\\') {
                    path++;
                }
                break;
            }
        }
    }
    file->mArc = startDir.h.mArc;
    file->mPath = path;
    file->mArg = startDir;
    if (dir != 0) {
        file->mFindDirectory = 1;
        file->mResult = dir;
    } else {
        file->mFindDirectory = 0;
        file->mResult = result;
    }
    return SendArchiveCommand(file, 4);
}

s32 ReadFileCore(FSFile *file, void *dst, s32 len, u32 isAsync) {
    s32 requestedLen = len;
    u32 startPos = file->mPosition;
    u32 endPos = file->mProp.p.mUnk_08;
    file->mArg.w.mUnk_00 = (u32) dst;
    if (len > (s32) (endPos - startPos)) {
        len = endPos - startPos;
    }
    if (len < 0) {
        len = 0;
    }
    file->mArg.w.mUnk_04 = requestedLen;
    file->mArg.w.mUnk_08 = len;
    if (isAsync == 0) {
        file->mStat |= 4;
    }
    SendArchiveCommand(file, 0);
    if (isAsync == 0) {
        if (FS_WaitAsync(file) != 0) {
            len = file->mPosition - startPos;
        } else {
            len = -1;
        }
    }
    return len;
}

u32 ConvertPathToFileID(FSFileID *fileId, const u8 *path) {
    u32 file[17];

    InitFile((FSFile *) file);
    return FindPath((FSFile *) file, path, fileId, 0) != 0;
}

u32 OpenFileDirect(FSFile *file, FSArchive *arc, u32 start, u32 end, u32 fileId) {
    file->mArc = arc;
    file->mArg.w.mUnk_08 = fileId;
    file->mArg.w.mUnk_00 = start;
    file->mArg.w.mUnk_04 = end;
    if (SendArchiveCommand(file, 7) == 0) {
        return 0;
    }
    file->mStat |= 0x10;
    file->mStat &= ~0x20;
    return 1;
}

u32 OpenFileFast(FSFile *file, FSFileID fileId) {
    if (fileId.mArc == 0) {
        return 0;
    }
    file->mArc = fileId.mArc;
    file->mArg.d.mId = fileId;
    if (SendArchiveCommand(file, 6) == 0) {
        return 0;
    }
    file->mStat |= 0x10;
    file->mStat &= ~0x20;
    return 1;
}
