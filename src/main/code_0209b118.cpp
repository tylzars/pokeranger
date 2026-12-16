#include "main/code_0209b118.h"

#pragma thumb on

Unk0209b118 *func_0209b118(void *a, Unk0209b118B *b, Unk0209b118 *c) {
    b->mUnk_08 = b->mUnk_08 - 1;
    if (b->mUnk_08 != 0) {
        Unk0209b118 *p = b->mUnk_00;
        if (p == c) {
            b->mUnk_00 = p->mUnk_04;
        }
        p = b->mUnk_04;
        if (p == c) {
            b->mUnk_04 = p->mUnk_00;
        }
        c->mUnk_04->mUnk_00 = c->mUnk_00;
        c->mUnk_00->mUnk_04 = c->mUnk_04;
    } else {
        b->mUnk_00 = 0;
        b->mUnk_04 = 0;
    }
    return c;
}

#pragma thumb off
