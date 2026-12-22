#include "main/code_020b5848.h"
#include "main/code_020b567c.h"
#include "main/code_020b5504.h"

#pragma thumb off

void func_020b5848(Unk020b567c *a, Unk020b5504B *b) {
    Unk020b5504B *p = b->mUnk_0c;
    if (p != 0) {
        p->mUnk_08 = b->mUnk_08;
    }
    p = b->mUnk_08;
    if (p != 0) {
        p->mUnk_0c = b->mUnk_0c;
    }
    if (a->mUnk_0000 == b) {
        a->mUnk_0000 = b->mUnk_0c;
    }
    b->mUnk_0c = a->mUnk_000c;
    if (b->mUnk_0c != 0) {
        b->mUnk_0c->mUnk_08 = b;
    }
    b->mUnk_08 = 0;
    a->mUnk_000c = b;
}
