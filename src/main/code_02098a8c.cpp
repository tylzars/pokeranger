#include "main/code_02098a8c.h"

#pragma thumb on

void func_02098ab4(Unk02098a8c *a, Unk02098a8cB *b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_34[i] == b) {
            a->mUnk_34[i] = 0;
        }
    }
}

Unk02098a8cB *func_02098a8c(Unk02098a8c *a, u8 b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        Unk02098a8cB *p = a->mUnk_34[i];
        if (p != 0 && b == p->mUnk_4c) {
            return p;
        }
    }
    return 0;
}

#pragma thumb off
