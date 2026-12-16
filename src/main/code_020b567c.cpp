#include "main/code_020b567c.h"

#pragma thumb off

void func_020b567c(Unk020b567c *a, Unk020b567cB *b) {
    Unk020b567cB *p = b->mUnk_0c;
    if (p != 0) {
        p->mUnk_08 = b->mUnk_08;
    }
    p = b->mUnk_08;
    if (p != 0) {
        p->mUnk_0c = b->mUnk_0c;
    }
    if (a->mUnk_04 == b) {
        a->mUnk_04 = b->mUnk_0c;
    }
    b->mUnk_0c = a->mUnk_0c;
    if (b->mUnk_0c != 0) {
        b->mUnk_0c->mUnk_08 = b;
    }
    b->mUnk_08 = 0;
    a->mUnk_0c = b;
}
