#include "main/code_02007590.h"

#pragma thumb off

void func_02007590(void *a, u32 b, u32 c) {
    Unk02007590 *x = (Unk02007590 *) a;
    x->mUnk_00 = x->mUnk_02 = x->mUnk_04 = b;
    x->mUnk_06 = x->mUnk_07 = x->mUnk_08 = c;
    x->mUnk_0c = x->mUnk_10 = 0;
}
