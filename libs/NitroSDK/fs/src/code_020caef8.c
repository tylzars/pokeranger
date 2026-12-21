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

extern FSArchive *arc_list;

u32 func_020cb248(FSArchive *a, const u8 *b, s32 c) {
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
            g = &data_020f88cc;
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

u32 func_020cb1d0(FSArchive *a, u8 *b, u32 c, u32 d, u32 e, u32 g, FS_ARCHIVE_READ_FUNC h, FS_ARCHIVE_WRITE_FUNC i) {
    a->mBase = b;
    a->mFatSize = d;
    a->mFatBak = c;
    a->mFat = a->mFatBak;
    a->mFntSize = g;
    a->mFntBak = e;
    a->mFnt = a->mFntBak;
    h = h ? h : func_020cb870;
    i = i ? i : func_020cb844;
    a->mRead = h;
    a->mWrite = i;
    a->mTable = a->mRead;
    a->mLoadMem = 0;
    a->mFlag |= 2;
    return 1;
}

// non-matching: regs, order: the rounded sum: r4 vs r5; the rounded pointer: r5 vs r4; 14 words differ (first +0x24)
u32 func_020cb0a4(FSArchive *a, u32 b, u32 c) {
    u32 f[17];
    u8 *e;
    u32 d;

    d = a->mFatSize + a->mFntSize + 0x20;
    d = (d + 0x1f) & ~0x1f;
    if (d <= c) {
        e = (u8 *) ((b + 0x1f) & ~0x1f);
        func_020cbe2c((FSFile *) f);
        if (func_020cbba8((FSFile *) f, a, a->mFat, a->mFat + a->mFatSize, -1) != 0) {
            if (func_020cb968((FSFile *) f, e, a->mFatSize) < 0) {
                MI_CpuFill8(e, 0, a->mFatSize);
            }
            FS_CloseFile((FSFile *) f);
        }
        a->mFat = (u32) e;
        e += a->mFatSize;
        if (func_020cbba8((FSFile *) f, a, a->mFnt, a->mFnt + a->mFntSize, -1) != 0) {
            if (func_020cb968((FSFile *) f, e, a->mFntSize) < 0) {
                MI_CpuFill8(e, 0, a->mFntSize);
            }
            FS_CloseFile((FSFile *) f);
        }
        a->mFnt = (u32) e;
        a->mTable = func_020cb820;
        a->mLoadMem = b;
        a->mFlag |= 4;
    }
    return d;
}

u32 func_020cb014(FSArchive *a) {
    u32 e;
    u32 r;

    e = OS_DisableInterrupts();
    r = ((a->mFlag & 8) ? 1 : 0) == 0;
    if (r != 0) {
        if (a->mFlag & 0x10) {
            a->mFlag |= 0x40;
            do {
                func_020c6418(&a->mStatQ);
            } while (a->mFlag & 0x40);
        } else {
            a->mFlag |= 8;
        }
    }
    OS_RestoreInterrupts(e);
    return r;
}

u32 func_020caf98(FSArchive *a) {
    FSFile *f;
    u32 e;
    u32 r;

    f = 0;
    e = OS_DisableInterrupts();
    r = ((a->mFlag & 8) ? 1 : 0) == 0;
    if (r == 0) {
        a->mFlag &= ~8;
        f = func_020cb628(a);
    }
    OS_RestoreInterrupts(e);
    if (f != 0) {
        FSi_ExecuteAsyncCommand(f);
    }
    return r;
}

void func_020caf78(FSArchive *a, FS_ARCHIVE_PROC_FUNC b, u32 c) {
    if (c == 0) {
        b = 0;
    } else if (b == 0) {
        c = 0;
    }
    a->mProc = b;
    a->mProcFlag = c;
}

void func_020caef8(FSArchive *a, s32 b) {
    FSFile *f;
    u32 e;

    if (a->mFlag & 0x100) {
        f = a->mList.mNext;
        a->mFlag &= ~0x100;
        FSi_ReleaseCommand(f, b);
        f = func_020cb628(a);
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
    func_020c63a4(&a->mSyncQ);
    OS_RestoreInterrupts(e);
}
