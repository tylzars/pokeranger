#include "code_020c677c.h"
#include "code_020c615c.h"
#include "code_020c6258.h"

s32 FindFreeThreadId(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gThreadSystem.mThreadTable[i] == 0) {
            return i;
        }
    }
    return -1;
}

void InsertThreadToList(OSThread *a) {
    OSThread *p;
    OSThread *q = 0;
    OSThread *h = gThreadSystem.mList;
    p = h;
    while (p != 0 && p->mPriority < a->mPriority) {
        q = p;
        p = p->mNext;
    }

    if (q == 0) {
        a->mNext = h;
        gThreadSystem.mList = a;
    } else {
        a->mNext = q->mNext;
        q->mNext = a;
    }
}

void RemoveThreadFromList(OSThread *a) {
    OSThread *p = gThreadSystem.mList;
    OSThread *q = 0;

    while (p != 0 && p != a) {
        q = p;
        p = p->mNext;
    }
    if (q == 0) {
        gThreadSystem.mList = a->mNext;
    } else {
        q->mNext = a->mNext;
    }
}
