#include "code_020cb628.h"
#include "code_020cbe2c.h"
#include "file_command_handlers.h"
#include "file_archive_access_3.h"
#include "file_archive_access_7.h"
#include "callees_020ca000.h"

s32 ReadMemCallback(FSArchive *archive, void *dst, u32 pos, u32 size) {
    MI_CpuCopy8((const void *) (archive->mBase + pos), dst, size);
    return ARCHIVE_COMMAND_RESULT_SUCCESS;
}

s32 WriteMemCallback(FSArchive *archive, const void *src, u32 pos, u32 size) {
    MI_CpuCopy8(src, (void *) (archive->mBase + pos), size);
    return ARCHIVE_COMMAND_RESULT_SUCCESS;
}

s32 FSi_ReadMemoryCore(FSArchive *archive, void *dst, u32 pos, u32 size) {
    MI_CpuCopy8((const void *) pos, dst, size);
    return ARCHIVE_COMMAND_RESULT_SUCCESS;
}

FSFile *NextCommand(FSArchive *archive) {
    FSFile *file;
    FSFile *nextFile;
    u32 tempFile[17];
    u32 enabled;
    u32 isFirstRun;

    enabled = OS_DisableInterrupts();
    if (archive->mFlag & ARCHIVE_FLAG_CANCEL_PENDING) {
        archive->mFlag &= ~ARCHIVE_FLAG_CANCEL_PENDING;
        file = archive->mList.mNext;
        if (file != NULL) {
            do {
                nextFile = file->mLink.mNext;
                if ((file->mStat & FS_FILE_CANCEL_REQUESTED) ? 1 : 0) {
                    if (archive->mList.mNext == file) {
                        archive->mList.mNext = nextFile;
                    }
                    FSi_ReleaseCommand(file, ARCHIVE_COMMAND_RESULT_CANCELED);
                    if (nextFile == NULL) {
                        nextFile = archive->mList.mNext;
                    }
                }
                file = nextFile;
            } while (file != NULL);
        }
    }
    if ((archive->mFlag & FS_ARCHIVE_STOP_REQUESTED) == 0 && ((archive->mFlag & FS_ARCHIVE_STOPPED) ? 1 : 0) == 0) {
        file = archive->mList.mNext;
        if (file != NULL) {
            isFirstRun = ((archive->mFlag & ARCHIVE_FLAG_RUNNING) ? 1 : 0) == 0;
            if (isFirstRun != 0) {
                archive->mFlag |= ARCHIVE_FLAG_RUNNING;
            }
            OS_RestoreInterrupts(enabled);
            if (isFirstRun != 0 && (archive->mProcFlag & 0x200)) {
                archive->mProc(file, ARCHIVE_COMMAND_START_RUN);
            }
            enabled = OS_DisableInterrupts();
            file->mStat |= FILE_STAT_STARTED;
            if ((file->mStat & FILE_STAT_SYNC) ? 1 : 0) {
                WakeupThread((u16 *) &file->mQueue);
                OS_RestoreInterrupts(enabled);
                return NULL;
            }
            OS_RestoreInterrupts(enabled);
            return file;
        }
    }
    if (archive->mFlag & ARCHIVE_FLAG_RUNNING) {
        archive->mFlag &= ~ARCHIVE_FLAG_RUNNING;
        if (archive->mProcFlag & 0x400) {
            InitFile((FSFile *) tempFile);
            ((FSFile *) tempFile)->mArc = archive;
            archive->mProc((FSFile *) tempFile, ARCHIVE_COMMAND_STOP_RUN);
        }
    }
    if (archive->mFlag & FS_ARCHIVE_STOP_REQUESTED) {
        archive->mFlag &= ~FS_ARCHIVE_STOP_REQUESTED;
        archive->mFlag |= FS_ARCHIVE_STOPPED;
        WakeupThread(&archive->mStatQ);
    }
    OS_RestoreInterrupts(enabled);
    return NULL;
}
