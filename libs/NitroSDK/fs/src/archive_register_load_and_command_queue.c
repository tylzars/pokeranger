#include "archive_register_load_and_command_queue.h"
#include "file_open_read_and_seek.h"
#include "file_command_handlers.h"
#include "interrupt_and_copy_declarations.h"
#include "file_command_dispatch.h"
#include "thread_creation_and_scheduling.h"
#include "processor_copy_and_fill_loops.h"
#include "file_and_archive_types.h"

// Packs a name of at most three characters into a word, one byte each, upper case folded to lower; a longer name gives
// 0.
u32 FSi_GetPackedName(const u8 *name, s32 nameLen) {
    u32 packed;
    u32 diff;
    int charIndex;

    packed = 0;
    if (nameLen <= 3) {
        for (charIndex = 0; charIndex < nameLen; charIndex++) {
            if (name[charIndex] == 0) {
                break;
            }
            diff = name[charIndex] - 0x41;
            packed |= ((diff <= 0x19) ? diff + 0x61 : diff + 0x41) << (charIndex * 8);
        }
    }
    return packed;
}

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
            WakeupThread((u16 *) &file->mQueue);
            OS_RestoreInterrupts(savedInterrupts);
            return;
        }
        file->mStat |= FILE_STATUS_BIT_ASYNC;
        OS_RestoreInterrupts(savedInterrupts);
        if (TranslateCommand(file, file->mCommand) == ARCHIVE_COMMAND_RESULT_RUNNING_IN_BACKGROUND) {
            return;
        }
        file = NextCommand(archive);
    } while (file != 0);
}

// Runs one command to completion, then runs the commands queued behind it; returns 1 when the command finished without
// error.
u32 FSi_ExecuteSyncCommand(FSFile *file) {
    FSFile *next;

    FSi_ReleaseCommand(file, TranslateCommand(file, file->mCommand));
    next = NextCommand(file->mArc);
    if (next != 0) {
        FSi_ExecuteAsyncCommand(next);
    }
    return file->mError == ARCHIVE_COMMAND_RESULT_SUCCESS;
}

u32 SendArchiveCommand(FSFile *file, u32 command) {
    FSArchive *arc;
    u32 commandBit;
    u32 enabled;
    FSFile *tail;
    FSFile *prev;
    FSFile *next;
    u32 isSuspended;

    arc = file->mArc;
    file->mCommand = command;
    file->mError = 2;
    commandBit = 1 << command;
    file->mStat |= 1;
    enabled = OS_DisableInterrupts();
    if (arc->mFlag & 0x80) {
        FSi_ReleaseCommand(file, 3);
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    if (commandBit & 0x1fc) {
        file->mStat |= 4;
    }
    tail = (FSFile *) &arc->mList;
    prev = file->mLink.mPrev;
    next = file->mLink.mNext;
    if (prev != 0) {
        prev->mLink.mNext = next;
    }
    if (next != 0) {
        next->mLink.mPrev = prev;
    }
    while (tail->mLink.mNext != 0) {
        tail = tail->mLink.mNext;
    }
    tail->mLink.mNext = file;
    file->mLink.mPrev = tail;
    file->mLink.mNext = 0;
    isSuspended = 0;
    if (arc->mFlag & 8) {
        isSuspended = 1;
    }
    if (isSuspended == 0 && (arc->mFlag & 0x10) == 0) {
        arc->mFlag |= 0x10;
        OS_RestoreInterrupts(enabled);
        if (arc->mProcFlag & 0x200) {
            arc->mProc(file, 9);
        }
        enabled = OS_DisableInterrupts();
        file->mStat |= 0x40;
        if (((file->mStat & 4) ? 1 : 0) == 0) {
            OS_RestoreInterrupts(enabled);
            FSi_ExecuteAsyncCommand(file);
            return 1;
        }
        OS_RestoreInterrupts(enabled);
    } else {
        if (((file->mStat & 4) ? 1 : 0) == 0) {
            OS_RestoreInterrupts(enabled);
            return 1;
        }
        do {
            SleepThread((u16 *) &file->mQueue);
        } while ((file->mStat & 0x40) == 0);
        OS_RestoreInterrupts(enabled);
    }
    return FSi_ExecuteSyncCommand(file);
}

void InitArchive(FSArchive *arc) {
    MI_CpuFill8(arc, 0, 0x50);
    arc->mSyncQ = 0;
    arc->mStatQ = 0;
}

FSArchive *FS_FindArchive(const u8 *name, s32 nameLen) {
    OSIntrMode enabled;
    u32 packedName;
    FSArchive *arc;

    packedName = FSi_GetPackedName(name, nameLen);
    enabled = OS_DisableInterrupts();
    arc = arc_list;
    while (arc != 0 && arc->mName != packedName) {
        arc = arc->mNext;
    }
    OS_RestoreInterrupts(enabled);
    return arc;
}

FSArchive *arc_list;
FileCommandData gCurrentDirectory;

u32 RegisterArchiveName(FSArchive *arc, const u8 *name, s32 nameLen) {
    u32 result;
    u32 enabled;
    FSArchive *tail;
    FSArchive *next;
    FileCommandData *currentDirectory;

    result = 0;
    enabled = OS_DisableInterrupts();
    if (FS_FindArchive(name, nameLen) == 0) {
        tail = arc_list;
        if (tail == 0) {
            arc_list = arc;
            currentDirectory = &gCurrentDirectory;
            currentDirectory->h.mArc = arc;
            currentDirectory->h.mPos = result;
            currentDirectory->h.mIndex = result;
            currentDirectory->h.mOwnId = result;
        } else {
            next = tail->mNext;
            if (next != 0) {
                do {
                    tail = next;
                    next = next->mNext;
                } while (next != 0);
            }
            tail->mNext = arc;
            arc->mPrev = tail;
        }
        arc->mName = FSi_GetPackedName(name, nameLen);
        arc->mFlag |= 1;
        result = 1;
    }
    OS_RestoreInterrupts(enabled);
    return result;
}

u32 LoadArchive(FSArchive *arc, u8 *base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, FS_ARCHIVE_READ_FUNC read,
                FS_ARCHIVE_WRITE_FUNC i) {
    arc->mBase = base;
    arc->mFatSize = fatSize;
    arc->mFatBak = fat;
    arc->mFat = arc->mFatBak;
    arc->mFntSize = fntSize;
    arc->mFntBak = fnt;
    arc->mFnt = arc->mFntBak;
    read = read ? read : ReadMemCallback;
    i = i ? i : WriteMemCallback;
    arc->mRead = read;
    arc->mWrite = i;
    arc->mTable = arc->mRead;
    arc->mLoadMem = 0;
    arc->mFlag |= 2;
    return 1;
}

u32 LoadArchiveTables(FSArchive *arc, u32 mem, u32 size) {
    FSFile file;
    u32 totalSize;
    u32 alignedSize;
    totalSize = (u32) (arc->mFatSize + arc->mFntSize + 0x20);
    alignedSize = (totalSize + 0x1f) & ~0x1f;
    totalSize = alignedSize;
    if (totalSize <= size) {
        u8 *cursor = (u8 *) ((mem + 0x1f) & ~0x1f);
        InitFile(&file);
        if (OpenFileDirect(&file, arc, arc->mFat, arc->mFat + arc->mFatSize, -1) != 0) {
            if (ReadFile(&file, cursor, arc->mFatSize) < 0) {
                MI_CpuFill8(cursor, 0, arc->mFatSize);
            }
            FS_CloseFile(&file);
        }
        arc->mFat = (u32) cursor;
        cursor += arc->mFatSize;
        if (OpenFileDirect(&file, arc, arc->mFnt, arc->mFnt + arc->mFntSize, -1) != 0) {
            if (ReadFile(&file, cursor, arc->mFntSize) < 0) {
                MI_CpuFill8(cursor, 0, arc->mFntSize);
            }
            FS_CloseFile(&file);
        }
        arc->mFnt = (u32) cursor;
        arc->mLoadMem = mem;
        arc->mTable = FSi_ReadMemoryCore;
        arc->mFlag |= 4;
    }
    return totalSize;
}

u32 SuspendArchive(FSArchive *arc) {
    u32 enabled;
    u32 wasRunning;

    enabled = OS_DisableInterrupts();
    wasRunning = ((arc->mFlag & 8) ? 1 : 0) == 0;
    if (wasRunning != 0) {
        if (arc->mFlag & 0x10) {
            arc->mFlag |= 0x40;
            do {
                SleepThread(&arc->mStatQ);
            } while (arc->mFlag & 0x40);
        } else {
            arc->mFlag |= 8;
        }
    }
    OS_RestoreInterrupts(enabled);
    return wasRunning;
}

u32 ResumeArchive(FSArchive *arc) {
    FSFile *nextFile;
    u32 enabled;
    u32 wasRunning;

    nextFile = 0;
    enabled = OS_DisableInterrupts();
    wasRunning = ((arc->mFlag & 8) ? 1 : 0) == 0;
    if (wasRunning == 0) {
        arc->mFlag &= ~8;
        nextFile = NextCommand(arc);
    }
    OS_RestoreInterrupts(enabled);
    if (nextFile != 0) {
        FSi_ExecuteAsyncCommand(nextFile);
    }
    return wasRunning;
}

void SetArchiveProc(FSArchive *arc, FS_ARCHIVE_PROC_FUNC proc, u32 flags) {
    if (flags == 0) {
        proc = 0;
    } else if (proc == 0) {
        flags = 0;
    }
    arc->mProc = proc;
    arc->mProcFlag = flags;
}

void NotifyArchiveAsyncEnd(FSArchive *arc, s32 result) {
    FSFile *file;
    u32 enabled;

    if (arc->mFlag & 0x100) {
        file = arc->mList.mNext;
        arc->mFlag &= ~0x100;
        FSi_ReleaseCommand(file, result);
        file = NextCommand(arc);
        if (file == 0) {
            return;
        }
        FSi_ExecuteAsyncCommand(file);
        return;
    }
    file = arc->mList.mNext;
    enabled = OS_DisableInterrupts();
    file->mError = result;
    arc->mFlag &= ~0x200;
    WakeupThread(&arc->mSyncQ);
    OS_RestoreInterrupts(enabled);
}
