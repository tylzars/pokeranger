#include "code_020c6d00.h"

void EnqueueTail(OSThread *a, OSMutex *b) {
    OSMutex *t = a->mMutexQueue.mTail;

    if (t == 0) {
        a->mMutexQueue.mHead = b;
    } else {
        t->mPrev = b;
    }
    b->mNext = t;
    b->mPrev = 0;
    a->mMutexQueue.mTail = b;
}

void DequeueItem(OSThread *a, OSMutex *b) {
    OSMutex *n = b->mPrev;
    OSMutex *p = b->mNext;

    if (n == 0) {
        a->mMutexQueue.mTail = p;
    } else {
        n->mNext = p;
    }
    if (p == 0) {
        a->mMutexQueue.mHead = n;
    } else {
        p->mPrev = n;
    }
}

OSMutex *PopThreadMutex(OSThread *a) {
    OSMutex *h = a->mMutexQueue.mHead;
    OSMutex *n = h->mPrev;

    if (n == 0) {
        a->mMutexQueue.mTail = 0;
    } else {
        n->mNext = 0;
    }
    a->mMutexQueue.mHead = n;
    return h;
}
