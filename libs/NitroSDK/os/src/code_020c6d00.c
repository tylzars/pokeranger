#include "code_020c6d00.h"

void EnqueueTail(OSThread *thread, OSMutex *mutex) {
    OSMutex *tail = thread->mMutexQueue.mTail;

    if (tail == 0) {
        thread->mMutexQueue.mHead = mutex;
    } else {
        tail->mPrev = mutex;
    }
    mutex->mNext = tail;
    mutex->mPrev = 0;
    thread->mMutexQueue.mTail = mutex;
}

void DequeueItem(OSThread *thread, OSMutex *mutex) {
    OSMutex *prev = mutex->mPrev;
    OSMutex *next = mutex->mNext;

    if (prev == 0) {
        thread->mMutexQueue.mTail = next;
    } else {
        prev->mNext = next;
    }
    if (next == 0) {
        thread->mMutexQueue.mHead = prev;
    } else {
        next->mPrev = prev;
    }
}

OSMutex *PopThreadMutex(OSThread *thread) {
    OSMutex *head = thread->mMutexQueue.mHead;
    OSMutex *prev = head->mPrev;

    if (prev == 0) {
        thread->mMutexQueue.mTail = 0;
    } else {
        prev->mNext = 0;
    }
    thread->mMutexQueue.mHead = prev;
    return head;
}
