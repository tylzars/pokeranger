#include "main/code_0206549c.h"

#pragma thumb off

void func_020656c8(Unk0206549c *p, Unk0206549cB *q) {
    if (p->mUnk_3c != 0) {
        p->mUnk_3c->mUnk_38 = p->mUnk_38;
    }
    if (p->mUnk_38 != 0) {
        p->mUnk_38->mUnk_3c = p->mUnk_3c;
    } else if (q->mUnk_00 == p) {
        q->mUnk_00 = p->mUnk_3c;
    }
}

void func_02065700(Unk0206549c *p, Unk0206549cB *q) {
    if (q->mUnk_00 != 0) {
        q->mUnk_00->mUnk_38 = p;
        p->mUnk_3c = q->mUnk_00;
    } else {
        p->mUnk_3c = 0;
    }
    p->mUnk_38 = 0;
    q->mUnk_00 = p;
}
