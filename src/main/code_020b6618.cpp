#include "main/code_020b6714.h"

#pragma thumb off

void func_020b66c8(Unk020b6714 *a, s32 b, s32 c, s32 d) {
    Unk020b6714B *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}

void func_020b6674(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e) {
    Unk020b6714B *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    p->mUnk_0c = e;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}

void func_020b6618(Unk020b6714 *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    Unk020b6714B *p = &a->mUnk_0c[a->mUnk_04];
    p->mUnk_00 = b;
    p->mUnk_04 = c;
    p->mUnk_08 = d;
    p->mUnk_0c = e;
    p->mUnk_10 = f;
    a->mUnk_04 = a->mUnk_04 + 1;
    if (a->mUnk_04 >= 512) {
        a->mUnk_04 = 0;
    }
}
