#include "code_020cb628.h"
#include "code_020cbe2c.h"
#include "file_command_handlers.h"
#include "file_archive_access_3.h"
#include "callees_020ca000.h"

// non-matching: frame: the stack frame is 4 bytes larger (add sp, sp, #4 more) because the local file object is 4 bytes
// larger
FSFile *func_020cb628(FSArchive *a) {
    FSFile *f;
    FSFile *n;
    FSFile g;
    u32 e;
    u32 r;

    e = OS_DisableInterrupts();
    if (a->mFlag & 0x20) {
        a->mFlag &= ~0x20;
        f = a->mList.mNext;
        if (f != 0) {
            do {
                n = f->mLink.mNext;
                if ((f->mStat & 2) ? 1 : 0) {
                    if (a->mList.mNext == f) {
                        a->mList.mNext = n;
                    }
                    FSi_ReleaseCommand(f, 3);
                    if (n == 0) {
                        n = a->mList.mNext;
                    }
                }
                f = n;
            } while (f != 0);
        }
    }
    if ((a->mFlag & 0x40) == 0 && ((a->mFlag & 8) ? 1 : 0) == 0) {
        f = a->mList.mNext;
        if (f != 0) {
            r = ((a->mFlag & 0x10) ? 1 : 0) == 0;
            if (r != 0) {
                a->mFlag |= 0x10;
            }
            OS_RestoreInterrupts(e);
            if (r != 0 && (a->mProcFlag & 0x200)) {
                a->mProc(f, 9);
            }
            e = OS_DisableInterrupts();
            f->mStat |= 0x40;
            if ((f->mStat & 4) ? 1 : 0) {
                func_020c63a4((u16 *) &f->mQueue);
                OS_RestoreInterrupts(e);
                return 0;
            }
            OS_RestoreInterrupts(e);
            return f;
        }
    }
    if (a->mFlag & 0x10) {
        a->mFlag &= ~0x10;
        if (a->mProcFlag & 0x400) {
            func_020cbe2c(&g);
            g.mArc = a;
            a->mProc(&g, 10);
        }
    }
    if (a->mFlag & 0x40) {
        a->mFlag &= ~0x40;
        a->mFlag |= 8;
        func_020c63a4(&a->mStatQ);
    }
    OS_RestoreInterrupts(e);
    return 0;
}

s32 func_020cb870(FSArchive *a, void *b, u32 c, u32 d) {
    MI_CpuCopy8((const void *) (a->mBase + c), b, d);
    return 0;
}

s32 func_020cb844(FSArchive *a, const void *b, u32 c, u32 d) {
    MI_CpuCopy8(b, (void *) (a->mBase + c), d);
    return 0;
}

s32 func_020cb820(FSArchive *a, void *b, u32 c, u32 d) {
    MI_CpuCopy8((const void *) c, b, d);
    return 0;
}
