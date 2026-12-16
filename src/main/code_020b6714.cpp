#include "main/code_020b6714.h"

#pragma thumb off

void func_020b6750(Unk020b6714 *a, s32 b) {
    a->mUnk_0c[a->mUnk_04].mUnk_00 = b;
    a->mUnk_04++;
    if (a->mUnk_04 >= 0x200) {
        a->mUnk_04 = 0;
    }
}

void func_020b6714(Unk020b6714 *a, s32 b, s32 c) {
    Unk020b6714B *e = &a->mUnk_0c[a->mUnk_04];

    e->mUnk_00 = b;
    e->mUnk_04 = c;
    a->mUnk_04++;
    if (a->mUnk_04 >= 0x200) {
        a->mUnk_04 = 0;
    }
}
