#include "code_020c6d00.h"

void EnqueueTail(OSThread *a, OSMutex *b) {
    OSMutex *tail = a->mMutexQueue.mTail;

    if (tail == 0) {
        a->mMutexQueue.mHead = b;
    } else {
        tail->mPrev = b;
    }
    b->mNext = tail;
    b->mPrev = 0;
    a->mMutexQueue.mTail = b;
}

void DequeueItem(OSThread *a, OSMutex *b) {
    OSMutex *prev = b->mPrev;
    OSMutex *next = b->mNext;

    if (prev == 0) {
        a->mMutexQueue.mTail = next;
    } else {
        prev->mNext = next;
    }
    if (next == 0) {
        a->mMutexQueue.mHead = prev;
    } else {
        next->mPrev = prev;
    }
}

OSMutex *PopThreadMutex(OSThread *a) {
    OSMutex *head = a->mMutexQueue.mHead;
    OSMutex *prev = head->mPrev;

    if (prev == 0) {
        a->mMutexQueue.mTail = 0;
    } else {
        prev->mNext = 0;
    }
    a->mMutexQueue.mHead = prev;
    return head;
}
