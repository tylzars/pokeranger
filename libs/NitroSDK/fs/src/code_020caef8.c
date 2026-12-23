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
#include "sound_archive_load.h"

FSArchive *arc_list;
FileCommandData gCurrentDirectory;

u32 RegisterArchiveName(FSArchive *a, const u8 *b, s32 c) {
    u32 result;
    u32 enabled;
    FSArchive *tail;
    FSArchive *next;
    FileCommandData *currentDirectory;

    result = 0;
    enabled = OS_DisableInterrupts();
    if (FS_FindArchive(b, c) == 0) {
        tail = arc_list;
        if (tail == 0) {
            arc_list = a;
            currentDirectory = &gCurrentDirectory;
            currentDirectory->h.mArc = a;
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
            tail->mNext = a;
            a->mPrev = tail;
        }
        a->mName = FSi_GetPackedName(b, c);
        a->mFlag |= 1;
        result = 1;
    }
    OS_RestoreInterrupts(enabled);
    return result;
}

u32 LoadArchive(FSArchive *a, u8 *b, u32 c, u32 d, u32 e, u32 g, FS_ARCHIVE_READ_FUNC h, FS_ARCHIVE_WRITE_FUNC i) {
    a->mBase = b;
    a->mFatSize = d;
    a->mFatBak = c;
    a->mFat = a->mFatBak;
    a->mFntSize = g;
    a->mFntBak = e;
    a->mFnt = a->mFntBak;
    h = h ? h : ReadMemCallback;
    i = i ? i : WriteMemCallback;
    a->mRead = h;
    a->mWrite = i;
    a->mTable = a->mRead;
    a->mLoadMem = 0;
    a->mFlag |= 2;
    return 1;
}

u32 LoadArchiveTables(FSArchive *a, u32 b, u32 c) {
    FSFile file;
    u32 totalSize;
    u32 alignedSize;
    totalSize = (u32) (a->mFatSize + a->mFntSize + 0x20);
    alignedSize = (totalSize + 0x1f) & ~0x1f;
    totalSize = alignedSize;
    if (totalSize <= c) {
        u8 *cursor = (u8 *) ((b + 0x1f) & ~0x1f);
        InitFile(&file);
        if (OpenFileDirect(&file, a, a->mFat, a->mFat + a->mFatSize, -1) != 0) {
            if (ReadFile(&file, cursor, a->mFatSize) < 0) {
                MI_CpuFill8(cursor, 0, a->mFatSize);
            }
            FS_CloseFile(&file);
        }
        a->mFat = (u32) cursor;
        cursor += a->mFatSize;
        if (OpenFileDirect(&file, a, a->mFnt, a->mFnt + a->mFntSize, -1) != 0) {
            if (ReadFile(&file, cursor, a->mFntSize) < 0) {
                MI_CpuFill8(cursor, 0, a->mFntSize);
            }
            FS_CloseFile(&file);
        }
        a->mFnt = (u32) cursor;
        a->mLoadMem = b;
        a->mTable = FSi_ReadMemoryCore;
        a->mFlag |= 4;
    }
    return totalSize;
}

u32 SuspendArchive(FSArchive *a) {
    u32 enabled;
    u32 wasRunning;

    enabled = OS_DisableInterrupts();
    wasRunning = ((a->mFlag & 8) ? 1 : 0) == 0;
    if (wasRunning != 0) {
        if (a->mFlag & 0x10) {
            a->mFlag |= 0x40;
            do {
                SleepThread(&a->mStatQ);
            } while (a->mFlag & 0x40);
        } else {
            a->mFlag |= 8;
        }
    }
    OS_RestoreInterrupts(enabled);
    return wasRunning;
}

u32 ResumeArchive(FSArchive *a) {
    FSFile *nextFile;
    u32 enabled;
    u32 wasRunning;

    nextFile = 0;
    enabled = OS_DisableInterrupts();
    wasRunning = ((a->mFlag & 8) ? 1 : 0) == 0;
    if (wasRunning == 0) {
        a->mFlag &= ~8;
        nextFile = NextCommand(a);
    }
    OS_RestoreInterrupts(enabled);
    if (nextFile != 0) {
        FSi_ExecuteAsyncCommand(nextFile);
    }
    return wasRunning;
}

void SetArchiveProc(FSArchive *a, FS_ARCHIVE_PROC_FUNC b, u32 c) {
    if (c == 0) {
        b = 0;
    } else if (b == 0) {
        c = 0;
    }
    a->mProc = b;
    a->mProcFlag = c;
}

void NotifyArchiveAsyncEnd(FSArchive *a, s32 b) {
    FSFile *file;
    u32 enabled;

    if (a->mFlag & 0x100) {
        file = a->mList.mNext;
        a->mFlag &= ~0x100;
        FSi_ReleaseCommand(file, b);
        file = NextCommand(a);
        if (file == 0) {
            return;
        }
        FSi_ExecuteAsyncCommand(file);
        return;
    }
    file = a->mList.mNext;
    enabled = OS_DisableInterrupts();
    file->mError = b;
    a->mFlag &= ~0x200;
    WakeupThread(&a->mSyncQ);
    OS_RestoreInterrupts(enabled);
}
