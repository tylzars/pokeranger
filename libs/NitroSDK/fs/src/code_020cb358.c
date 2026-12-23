#include "code_020cb358.h"
#include "file_command_handlers.h"
#include "file_archive_access_3.h"
#include "callees_020ca000.h"
#include "cpu_copy_fill_2.h"

u32 SendArchiveCommand(FSFile *f, u32 b) {
    FSArchive *arc;
    u32 commandBit;
    u32 enabled;
    FSFile *tail;
    FSFile *prev;
    FSFile *next;
    u32 isSuspended;

    arc = f->mArc;
    f->mCommand = b;
    f->mError = 2;
    commandBit = 1 << b;
    f->mStat |= 1;
    enabled = OS_DisableInterrupts();
    if (arc->mFlag & 0x80) {
        FSi_ReleaseCommand(f, 3);
        OS_RestoreInterrupts(enabled);
        return 0;
    }
    if (commandBit & 0x1fc) {
        f->mStat |= 4;
    }
    tail = (FSFile *) &arc->mList;
    prev = f->mLink.mPrev;
    next = f->mLink.mNext;
    if (prev != 0) {
        prev->mLink.mNext = next;
    }
    if (next != 0) {
        next->mLink.mPrev = prev;
    }
    while (tail->mLink.mNext != 0) {
        tail = tail->mLink.mNext;
    }
    tail->mLink.mNext = f;
    f->mLink.mPrev = tail;
    f->mLink.mNext = 0;
    isSuspended = 0;
    if (arc->mFlag & 8) {
        isSuspended = 1;
    }
    if (isSuspended == 0 && (arc->mFlag & 0x10) == 0) {
        arc->mFlag |= 0x10;
        OS_RestoreInterrupts(enabled);
        if (arc->mProcFlag & 0x200) {
            arc->mProc(f, 9);
        }
        enabled = OS_DisableInterrupts();
        f->mStat |= 0x40;
        if (((f->mStat & 4) ? 1 : 0) == 0) {
            OS_RestoreInterrupts(enabled);
            FSi_ExecuteAsyncCommand(f);
            return 1;
        }
        OS_RestoreInterrupts(enabled);
    } else {
        if (((f->mStat & 4) ? 1 : 0) == 0) {
            OS_RestoreInterrupts(enabled);
            return 1;
        }
        do {
            SleepThread((u16 *) &f->mQueue);
        } while ((f->mStat & 0x40) == 0);
        OS_RestoreInterrupts(enabled);
    }
    return FSi_ExecuteSyncCommand(f);
}

void InitArchive(FSArchive *a) {
    MI_CpuFill8(a, 0, 0x50);
    a->mSyncQ = 0;
    a->mStatQ = 0;
}
