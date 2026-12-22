#include "code_020c677c.h"
#include "code_020c615c.h"
#include "code_020c6258.h"

s32 func_020c682c(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (data_020f699c.mUnk_14[i] == 0) {
            return i;
        }
    }
    return -1;
}

void func_020c67c4(OSThread *a) {
    OSThread *p;
    OSThread *q = 0;
    OSThread *h = data_020f699c.mUnk_0c;
    p = h;
    while (p != 0 && p->mPriority < a->mPriority) {
        q = p;
        p = p->mNext;
    }

    if (q == 0) {
        a->mNext = h;
        data_020f699c.mUnk_0c = a;
    } else {
        a->mNext = q->mNext;
        q->mNext = a;
    }
}

void func_020c677c(OSThread *a) {
    OSThread *p = data_020f699c.mUnk_0c;
    OSThread *q = 0;

    while (p != 0 && p != a) {
        q = p;
        p = p->mNext;
    }
    if (q == 0) {
        data_020f699c.mUnk_0c = a->mNext;
    } else {
        q->mNext = a->mNext;
    }
}
