#include "file_archive_access_7.h"
#include "code_020c6418.h"

u32 OpenFileFast(FSFile *file, FSFileID fileID);
u32 ConvertPathToFileID(FSFileID *fileID, const u8 *path);
u32 SendArchiveCommand(FSFile *file, u32 command);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
u32 FSi_ExecuteSyncCommand(FSFile *file);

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
