#include "main/code_02099b80.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"

#pragma thumb on

void func_02099b80(UnkStruct_0209a610 *a, s32 b, s32 c) {
    if (c != 0 && c < a->mUnk_55) {
        a->mUnk_53 = c;
    }
    s32 d = b * 2;
    if (d != 0 && d < a->mUnk_56) {
        a->mUnk_54 = d;
    }
    if (a->mUnk_52 != 0) {
        a->mUnk_52 = 25 - (a->mUnk_54 + 2);
    }
    a->mUnk_4d |= 1;
}
