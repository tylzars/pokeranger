#include "main/code_020071f8.h"

#pragma thumb off

void func_020071f8(Unk020071f8 *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    a->mUnk_10 = b;
    a->mUnk_14 = c;
    a->mUnk_18 = d;
    a->mUnk_1c = e;
    a->mUnk_20 = f;
    a->mUnk_24 = g;
    a->mUnk_0c = (a->mUnk_0c & ~1) | 1;
}
