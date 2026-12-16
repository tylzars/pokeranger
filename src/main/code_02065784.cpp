#include "main/code_02065784.h"

#pragma thumb on

void func_02065784(Unk02065784 *p, s32 q) {
    if (q > 8) {
        return;
    }
    if (q == 0) {
        p->mUnk_28 = 0;
        p->mUnk_2e = 0;
        p->mUnk_30 = 0;
        p->mUnk_2c = 0;
        return;
    }
    if (p->mUnk_28 != 0 && p->mUnk_28 > q) {
        return;
    }
    if ((u32) (q - 5) <= 3) {
        p->mUnk_01 = 1;
    } else {
        p->mUnk_01 = 0;
    }
    p->mUnk_28 = q;
    p->mUnk_2e = 0;
    p->mUnk_30 = 0;
    p->mUnk_2c = 0;
}
