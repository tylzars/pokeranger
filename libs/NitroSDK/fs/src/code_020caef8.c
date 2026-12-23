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
    u32 d;
    u32 e;
    FSArchive *t;
    FSArchive *n;
    FileCommandData *g;

    d = 0;
    e = OS_DisableInterrupts();
    if (FS_FindArchive(b, c) == 0) {
        t = arc_list;
        if (t == 0) {
            arc_list = a;
            g = &gCurrentDirectory;
            g->h.mArc = a;
            g->h.mPos = d;
            g->h.mIndex = d;
            g->h.mOwnId = d;
        } else {
            n = t->mNext;
            if (n != 0) {
                do {
                    t = n;
                    n = n->mNext;
                } while (n != 0);
            }
            t->mNext = a;
            a->mPrev = t;
        }
        a->mName = FSi_GetPackedName(b, c);
        a->mFlag |= 1;
        d = 1;
    }
    OS_RestoreInterrupts(e);
    return d;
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
    FSFile f;
    u32 d;
    u32 g;
    d = (u32) (a->mFatSize + a->mFntSize + 0x20);
    g = (d + 0x1f) & ~0x1f;
    d = g;
    if (d <= c) {
        u8 *e = (u8 *) ((b + 0x1f) & ~0x1f);
        InitFile(&f);
        if (OpenFileDirect(&f, a, a->mFat, a->mFat + a->mFatSize, -1) != 0) {
            if (ReadFile(&f, e, a->mFatSize) < 0) {
                MI_CpuFill8(e, 0, a->mFatSize);
            }
            FS_CloseFile(&f);
        }
        a->mFat = (u32) e;
        e += a->mFatSize;
        if (OpenFileDirect(&f, a, a->mFnt, a->mFnt + a->mFntSize, -1) != 0) {
            if (ReadFile(&f, e, a->mFntSize) < 0) {
                MI_CpuFill8(e, 0, a->mFntSize);
            }
            FS_CloseFile(&f);
        }
        a->mFnt = (u32) e;
        a->mLoadMem = b;
        a->mTable = FSi_ReadMemoryCore;
        a->mFlag |= 4;
    }
    return d;
}

u32 SuspendArchive(FSArchive *a) {
    u32 e;
    u32 r;

    e = OS_DisableInterrupts();
    r = ((a->mFlag & 8) ? 1 : 0) == 0;
    if (r != 0) {
        if (a->mFlag & 0x10) {
            a->mFlag |= 0x40;
            do {
                SleepThread(&a->mStatQ);
            } while (a->mFlag & 0x40);
        } else {
            a->mFlag |= 8;
        }
    }
    OS_RestoreInterrupts(e);
    return r;
}

u32 ResumeArchive(FSArchive *a) {
    FSFile *f;
    u32 e;
    u32 r;

    f = 0;
    e = OS_DisableInterrupts();
    r = ((a->mFlag & 8) ? 1 : 0) == 0;
    if (r == 0) {
        a->mFlag &= ~8;
        f = NextCommand(a);
    }
    OS_RestoreInterrupts(e);
    if (f != 0) {
        FSi_ExecuteAsyncCommand(f);
    }
    return r;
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
    FSFile *f;
    u32 e;

    if (a->mFlag & 0x100) {
        f = a->mList.mNext;
        a->mFlag &= ~0x100;
        FSi_ReleaseCommand(f, b);
        f = NextCommand(a);
        if (f == 0) {
            return;
        }
        FSi_ExecuteAsyncCommand(f);
        return;
    }
    f = a->mList.mNext;
    e = OS_DisableInterrupts();
    f->mError = b;
    a->mFlag &= ~0x200;
    WakeupThread(&a->mSyncQ);
    OS_RestoreInterrupts(e);
}
