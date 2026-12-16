#include "main/code_020b2624.h"

#pragma thumb off

Unk020b2624 *func_020b2624(Unk020b2624 *a, u32 *b, s32 c) {
    a->mUnk_00 = b + 1;
    a->mUnk_04 = (u32 *) ((u8 *) b + c - 4);
    *a->mUnk_00 = (u32) b;
    *b = 0;
    *a->mUnk_04 = *b;
    return a;
}
