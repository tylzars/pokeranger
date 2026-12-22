#include "code_020cb358.h"
#include "file_command_handlers.h"
#include "file_archive_access_3.h"
#include "callees_020ca000.h"
#include "cpu_copy_fill_2.h"

u32 SendArchiveCommand(FSFile *f, u32 b) {
    FSArchive *a;
    u32 c;
    u32 e;
    FSFile *t;
    FSFile *p;
    FSFile *n;
    u32 r;

    a = f->mArc;
    f->mCommand = b;
    f->mError = 2;
    c = 1 << b;
    f->mStat |= 1;
    e = OS_DisableInterrupts();
    if (a->mFlag & 0x80) {
        FSi_ReleaseCommand(f, 3);
        OS_RestoreInterrupts(e);
        return 0;
    }
    if (c & 0x1fc) {
        f->mStat |= 4;
    }
    t = (FSFile *) &a->mList;
    p = f->mLink.mPrev;
    n = f->mLink.mNext;
    if (p != 0) {
        p->mLink.mNext = n;
    }
    if (n != 0) {
        n->mLink.mPrev = p;
    }
    while (t->mLink.mNext != 0) {
        t = t->mLink.mNext;
    }
    t->mLink.mNext = f;
    f->mLink.mPrev = t;
    f->mLink.mNext = 0;
    r = 0;
    if (a->mFlag & 8) {
        r = 1;
    }
    if (r == 0 && (a->mFlag & 0x10) == 0) {
        a->mFlag |= 0x10;
        OS_RestoreInterrupts(e);
        if (a->mProcFlag & 0x200) {
            a->mProc(f, 9);
        }
        e = OS_DisableInterrupts();
        f->mStat |= 0x40;
        if (((f->mStat & 4) ? 1 : 0) == 0) {
            OS_RestoreInterrupts(e);
            FSi_ExecuteAsyncCommand(f);
            return 1;
        }
        OS_RestoreInterrupts(e);
    } else {
        if (((f->mStat & 4) ? 1 : 0) == 0) {
            OS_RestoreInterrupts(e);
            return 1;
        }
        do {
            SleepThread((u16 *) &f->mQueue);
        } while ((f->mStat & 0x40) == 0);
        OS_RestoreInterrupts(e);
    }
    return FSi_ExecuteSyncCommand(f);
}

void InitArchive(FSArchive *a) {
    MI_CpuFill8(a, 0, 0x50);
    a->mSyncQ = 0;
    a->mStatQ = 0;
}
