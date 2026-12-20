#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020c63a4.h"
#include "code_020c6d00.h"
#include "main/unk_c_types.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void func_020c6ea4(OSMutex *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *c = data_020f699c.mUnk_08;
    OSMutex *z = 0;

    while (1) {
        if (a->mHolder == 0) {
            a->mHolder = c;
            a->mLockCount = a->mLockCount + 1;
            func_020c6d4c(c, a);
            break;
        }
        if (a->mHolder == c) {
            a->mLockCount = a->mLockCount + 1;
            break;
        }
        c->mQueue = &a->mQueue;
        func_020c6418(&a->mQueue);
        c->mQueue = 0;
    }
    OS_RestoreInterrupts(s);
}

void func_020c6e34(OSMutex *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *c = data_020f699c.mUnk_08;

    if (a->mHolder == c) {
        a->mLockCount = a->mLockCount - 1;
        if (a->mLockCount == 0) {
            func_020c6d28(c, a);
            a->mHolder = 0;
            func_020c63a4(&a->mQueue);
        }
    }
    OS_RestoreInterrupts(s);
}

void func_020c6de4(OSThread *a) {
    OSMutex *m;

    if (a->mMutexQueue.mHead == 0) {
        return;
    }
    do {
        m = func_020c6d00(a);
        m->mLockCount = 0;
        m->mHolder = 0;
        func_020c63a4(&m->mQueue);
    } while (a->mMutexQueue.mHead != 0);
}

s32 func_020c6d70(OSMutex *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *c = data_020f699c.mUnk_08;
    s32 r;

    if (a->mHolder == 0) {
        a->mHolder = c;
        a->mLockCount = a->mLockCount + 1;
        func_020c6d4c(c, a);
        r = 1;
    } else if (a->mHolder == c) {
        a->mLockCount = a->mLockCount + 1;
        r = 1;
    } else {
        r = 0;
    }
    OS_RestoreInterrupts(s);
    return r;
}
