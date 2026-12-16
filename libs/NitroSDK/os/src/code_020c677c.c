#include "code_020c677c.h"
#include "main/unk_c_types.h"

s32 func_020c682c(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (data_020f699c.mUnk_14[i] == 0) {
            return i;
        }
    }
    return -1;
}

// non-matching: regs: the head copy and the walking pointer are in r3 and lr, not lr and r3; the ldr at +0x10, the mov
// at +0x14 and +0x1c, the ldr at +0x20 and +0x2c and the str at +0x44 use the other one
void func_020c67c4(OSThread *a) {
    OSThread *h = data_020f699c.mUnk_0c;
    OSThread *q = 0;
    OSThread *p = h;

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
