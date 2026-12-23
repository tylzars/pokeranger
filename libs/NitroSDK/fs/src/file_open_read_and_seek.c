#include "file_open_read_and_seek.h"
#include "archive_register_load_and_command_queue.h"
#include "thread_creation_and_scheduling.h"
#include "interrupt_and_copy_declarations.h"

void InitFile(FSFile *file) {
    file->mLink.mPrev = 0;
    file->mLink.mNext = file->mLink.mPrev;
    *(u16 *) &file->mQueue = 0;
    file->mArc = 0;
    file->mCommand = 14;
    file->mStat = 0;
}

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

u32 FS_OpenFile(FSFile *file, const u8 *path) {
    FSFileID fileID;

    if (ConvertPathToFileID(&fileID, path) != 0) {
        if (OpenFileFast(file, fileID) != 0) {
            return 1;
        }
    }
    return 0;
}

u32 FS_CloseFile(FSFile *file) {
    if (SendArchiveCommand(file, 8) == 0) {
        return 0;
    }
    file->mArc = 0;
    file->mCommand = ARCHIVE_COMMAND_INDEX_UNSET;
    file->mStat &= ~(FILE_STATUS_BIT_IS_FILE | FILE_STATUS_BIT_IS_DIRECTORY);
    return 1;
}

// Waits until the file has no command pending; runs the command itself if it has neither started nor been marked to
// wait. Returns 1 when the command finished without error.
u32 FS_WaitAsync(FSFile *file) {
    u32 needsRun;
    u32 savedInterrupts;

    needsRun = 0;
    savedInterrupts = OS_DisableInterrupts();
    if (((file->mStat & FILE_STATUS_BIT_BUSY) ? 1 : 0) != 0) {
        needsRun = (file->mStat & (FILE_STATUS_BIT_SYNC | FILE_STATUS_BIT_STARTED)) == 0;
        if (needsRun) {
            file->mStat |= FILE_STATUS_BIT_SYNC;
            do {
                SleepThread((u16 *) &file->mQueue);
            } while ((file->mStat & FILE_STATUS_BIT_STARTED) == 0);
        } else {
            do {
                SleepThread((u16 *) &file->mQueue);
            } while (((file->mStat & FILE_STATUS_BIT_BUSY) ? 1 : 0) != 0);
        }
    }
    OS_RestoreInterrupts(savedInterrupts);
    if (needsRun) {
        return FSi_ExecuteSyncCommand(file);
    }
    return file->mError == ARCHIVE_COMMAND_RESULT_SUCCESS;
}

void CancelFile(FSFile *file) {
    u32 enabled;
    u32 isBusy;

    enabled = OS_DisableInterrupts();
    isBusy = (file->mStat & 1) != 0;
    if (isBusy != 0) {
        file->mStat |= 2;
        *(u32 *) ((u8 *) file->mArc + 0x10) |= 0x20;
    }
    OS_RestoreInterrupts(enabled);
}

s32 ReadFile(FSFile *file, void *buffer, s32 length) {
    return ReadFileCore(file, buffer, length, 0);
}

u32 SeekFile(FSFile *file, s32 offset, s32 mode) {
    switch (mode) {
        case 0:
            offset += (s32) file->mProp.p.mUnk_04;
            break;
        case 1:
            offset += file->mPosition;
            break;
        case 2:
            offset += file->mProp.p.mUnk_08;
            break;
        default:
            return 0;
    }
    if (offset < (s32) file->mProp.p.mUnk_04) {
        offset = (s32) file->mProp.p.mUnk_04;
    }
    if (offset > file->mProp.p.mUnk_08) {
        offset = file->mProp.p.mUnk_08;
    }
    file->mPosition = offset;
    return 1;
}
