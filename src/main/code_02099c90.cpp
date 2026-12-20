#include "main/code_02099c90.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"

#pragma thumb on

void func_02099c90(UnkStruct_0209a610 *a, u8 b, u8 c) {
    a->mUnk_4f = b;
    a->mUnk_50 = c;
    s32 d = a->mUnk_13;
    s32 e = a->mUnk_14;
    if (d < a->mUnk_4f) {
        d = a->mUnk_4f;
    }
    if (e < a->mUnk_50) {
        e = a->mUnk_50;
    }
    a->mUnk_13 = d;
    a->mUnk_14 = e;
}

#pragma thumb off
