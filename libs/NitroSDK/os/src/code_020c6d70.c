#include "code_020c6d70.h"
#include "code_020c6e34.h"
#include "code_020c6ea4.h"
#include "code_020c6258.h"
#include "code_020c6d00.h"
#include "code_020c615c.h"
#include "callees_020ca000.h"

void LockMutex(OSMutex *mutex) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = gThreadSystem.mCurrent;
    OSMutex *z = 0;

    while (1) {
        if (mutex->mHolder == 0) {
            mutex->mHolder = currentThread;
            mutex->mLockCount = mutex->mLockCount + 1;
            EnqueueTail(currentThread, mutex);
            break;
        }
        if (mutex->mHolder == currentThread) {
            mutex->mLockCount = mutex->mLockCount + 1;
            break;
        }
        currentThread->mQueue = &mutex->mQueue;
        SleepThread(&mutex->mQueue);
        currentThread->mQueue = 0;
    }
    OS_RestoreInterrupts(enabled);
}

void UnlockMutex(OSMutex *mutex) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = gThreadSystem.mCurrent;

    if (mutex->mHolder == currentThread) {
        mutex->mLockCount = mutex->mLockCount - 1;
        if (mutex->mLockCount == 0) {
            DequeueItem(currentThread, mutex);
            mutex->mHolder = 0;
            WakeupThread(&mutex->mQueue);
        }
    }
    OS_RestoreInterrupts(enabled);
}

void UnlockAllMutex(OSThread *thread) {
    OSMutex *mutex;

    if (thread->mMutexQueue.mHead == 0) {
        return;
    }
    do {
        mutex = PopThreadMutex(thread);
        mutex->mLockCount = 0;
        mutex->mHolder = 0;
        WakeupThread(&mutex->mQueue);
    } while (thread->mMutexQueue.mHead != 0);
}

s32 TryLockMutex(OSMutex *mutex) {
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = gThreadSystem.mCurrent;
    s32 locked;

    if (mutex->mHolder == 0) {
        mutex->mHolder = currentThread;
        mutex->mLockCount = mutex->mLockCount + 1;
        EnqueueTail(currentThread, mutex);
        locked = 1;
    } else if (mutex->mHolder == currentThread) {
        mutex->mLockCount = mutex->mLockCount + 1;
        locked = 1;
    } else {
        locked = 0;
    }
    OS_RestoreInterrupts(enabled);
    return locked;
}
