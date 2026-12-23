#include "code_020cb358.h"
#include "file_command_handlers.h"
#include "file_archive_access_3.h"
#include "callees_020ca000.h"
#include "cpu_copy_fill_2.h"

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
