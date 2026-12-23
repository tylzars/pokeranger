#include "code_020caef8.h"
#include "code_020cb628.h"
#include "code_020cb968.h"
#include "code_020cb358.h"
#include "code_020cbb2c.h"
#include "code_020cbe2c.h"
#include "file_archive_access_2.h"
#include "file_archive_access_3.h"
#include "file_archive_access_7.h"
#include "file_command_handlers.h"
#include "code_020cb898.h"
#include "callees_020ca000.h"
#include "cpu_copy_fill_2.h"
#include "file_and_archive_types.h"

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
