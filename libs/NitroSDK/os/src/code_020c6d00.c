#include "code_020c6d00.h"

void func_020c6d4c(Unk020c6d00 *a, Unk020c6d00B *b) {
    Unk020c6d00B *t = a->mMutexQueue.mTail;

    if (t == 0) {
        a->mMutexQueue.mHead = b;
    } else {
        t->mPrev = b;
    }
    b->mNext = t;
    b->mPrev = 0;
    a->mMutexQueue.mTail = b;
}

void func_020c6d28(Unk020c6d00 *a, Unk020c6d00B *b) {
    Unk020c6d00B *n = b->mPrev;
    Unk020c6d00B *p = b->mNext;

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

Unk020c6d00B *func_020c6d00(Unk020c6d00 *a) {
    Unk020c6d00B *h = a->mMutexQueue.mHead;
    Unk020c6d00B *n = h->mPrev;

    if (n == 0) {
        a->mMutexQueue.mTail = 0;
    } else {
        n->mNext = 0;
    }
    a->mMutexQueue.mHead = n;
    return h;
}
