#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020c6258.h"
#include "code_020c6d00.h"
#include "code_020c615c.h"
#include "callees_020ca000.h"

void LockMutex(OSMutex *a) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = gThreadSystem.mCurrent;
    OSMutex *z = 0;

    while (1) {
        if (a->mHolder == 0) {
            a->mHolder = currentThread;
            a->mLockCount = a->mLockCount + 1;
            EnqueueTail(currentThread, a);
            break;
        }
        if (a->mHolder == currentThread) {
            a->mLockCount = a->mLockCount + 1;
            break;
        }
        currentThread->mQueue = &a->mQueue;
        SleepThread(&a->mQueue);
        currentThread->mQueue = 0;
    }
    OS_RestoreInterrupts(enabled);
}

void UnlockMutex(OSMutex *a) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = gThreadSystem.mCurrent;

    if (a->mHolder == currentThread) {
        a->mLockCount = a->mLockCount - 1;
        if (a->mLockCount == 0) {
            DequeueItem(currentThread, a);
            a->mHolder = 0;
            WakeupThread(&a->mQueue);
        }
    }
    OS_RestoreInterrupts(enabled);
}

void UnlockAllMutex(OSThread *a) {
    OSMutex *mutex;

    if (a->mMutexQueue.mHead == 0) {
        return;
    }
    do {
        mutex = PopThreadMutex(a);
        mutex->mLockCount = 0;
        mutex->mHolder = 0;
        WakeupThread(&mutex->mQueue);
    } while (a->mMutexQueue.mHead != 0);
}

s32 TryLockMutex(OSMutex *a) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = gThreadSystem.mCurrent;
    s32 locked;

    if (a->mHolder == 0) {
        a->mHolder = currentThread;
        a->mLockCount = a->mLockCount + 1;
        EnqueueTail(currentThread, a);
        locked = 1;
    } else if (a->mHolder == currentThread) {
        a->mLockCount = a->mLockCount + 1;
        locked = 1;
    } else {
        locked = 0;
    }
    OS_RestoreInterrupts(enabled);
    return locked;
}
