#include "main/code_020071f8.h"

#pragma thumb off

void func_020071f8(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    Unk020071f8 *p = (Unk020071f8 *) a;
    p->mUnk_10 = b;
    p->mUnk_14 = c;
    p->mUnk_18 = d;
    p->mUnk_1c = e;
    p->mUnk_20 = f;
    p->mUnk_24 = g;
    p->mUnk_0c = (p->mUnk_0c & ~1) | 1;
}
