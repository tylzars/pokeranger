#include "main/code_02045a44.h"

#pragma thumb off

void func_02045a44(Unk02045a44A *a, Unk02045a44B *b) {
    if (b->mUnk_04 != 0) {
        b->mUnk_04->mUnk_08 = b->mUnk_08;
    }
    if (b->mUnk_08 != 0) {
        b->mUnk_08->mUnk_04 = b->mUnk_04;
    }
    if (a->mUnk_04 == b) {
        a->mUnk_04 = b->mUnk_04;
    }
}

void func_02045a78(Unk02045a44A *a, Unk02045a44B *b) {
    b->mUnk_04 = a->mUnk_04;
    if (b->mUnk_04 != 0) {
        b->mUnk_04->mUnk_08 = b;
    }
    b->mUnk_08 = 0;
    a->mUnk_04 = b;
}
