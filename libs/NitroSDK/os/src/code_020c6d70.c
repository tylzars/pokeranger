#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020c6258.h"
#include "code_020c6d00.h"
#include "code_020c615c.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void LockMutex(OSMutex *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *c = gThreadSystem.mCurrent;
    OSMutex *z = 0;

    while (1) {
        if (a->mHolder == 0) {
            a->mHolder = c;
            a->mLockCount = a->mLockCount + 1;
            EnqueueTail(c, a);
            break;
        }
        if (a->mHolder == c) {
            a->mLockCount = a->mLockCount + 1;
            break;
        }
        c->mQueue = &a->mQueue;
        SleepThread(&a->mQueue);
        c->mQueue = 0;
    }
    OS_RestoreInterrupts(s);
}

void UnlockMutex(OSMutex *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *c = gThreadSystem.mCurrent;

    if (a->mHolder == c) {
        a->mLockCount = a->mLockCount - 1;
        if (a->mLockCount == 0) {
            DequeueItem(c, a);
            a->mHolder = 0;
            WakeupThread(&a->mQueue);
        }
    }
    OS_RestoreInterrupts(s);
}

void UnlockAllMutex(OSThread *a) {
    OSMutex *m;

    if (a->mMutexQueue.mHead == 0) {
        return;
    }
    do {
        m = PopThreadMutex(a);
        m->mLockCount = 0;
        m->mHolder = 0;
        WakeupThread(&m->mQueue);
    } while (a->mMutexQueue.mHead != 0);
}

s32 TryLockMutex(OSMutex *a) {
    u32 s = OS_DisableInterrupts();
    OSThread *c = gThreadSystem.mCurrent;
    s32 r;

    if (a->mHolder == 0) {
        a->mHolder = c;
        a->mLockCount = a->mLockCount + 1;
        EnqueueTail(c, a);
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
