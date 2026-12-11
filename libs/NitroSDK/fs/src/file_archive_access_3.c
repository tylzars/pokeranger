#include "file_archive_access_3.h"

s32 func_020ca33c(FSFile *file, u32 command);
u32 OS_RestoreInterrupts(u32 a);
u32 OS_DisableInterrupts(void);
FSFile *func_020cb628(FSArchive *archive);
void func_020c63a4(OSThreadQueue *queue);
void FSi_ReleaseCommand(FSFile *file, s32 result);

// Runs the given command and then the following queued ones, until one continues in the background or one has a thread
// waiting for it (that thread is woken).
void FSi_ExecuteAsyncCommand(FSFile *file) {
    FSArchive *archive;
    u32 savedInterrupts;

    archive = file->mArc;
    if (file == 0) {
        return;
    }
    do {
        savedInterrupts = OS_DisableInterrupts();
        file->mStat |= FILE_STATUS_BIT_STARTED;
        if (((file->mStat & FILE_STATUS_BIT_SYNC) ? 1 : 0) != 0) {
            func_020c63a4(&file->mQueue);
            OS_RestoreInterrupts(savedInterrupts);
            return;
        }
        file->mStat |= FILE_STATUS_BIT_ASYNC;
        OS_RestoreInterrupts(savedInterrupts);
        if (func_020ca33c(file, file->mCommand) == ARCHIVE_COMMAND_RESULT_RUNNING_IN_BACKGROUND) {
            return;
        }
        file = func_020cb628(archive);
    } while (file != 0);
}

// Runs one command to completion, then runs the commands queued behind it; returns 1 when the command finished without
// error.
u32 FSi_ExecuteSyncCommand(FSFile *file) {
    FSFile *next;

    FSi_ReleaseCommand(file, func_020ca33c(file, file->mCommand));
    next = func_020cb628(file->mArc);
    if (next != 0) {
        FSi_ExecuteAsyncCommand(next);
    }
    return file->mError == ARCHIVE_COMMAND_RESULT_SUCCESS;
}
