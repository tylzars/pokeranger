#include "main/code_02096610.h"
#include "main/code_020b20e8.h"

#pragma thumb on

void func_02096610(Unk02096248 *a, u8 b, u8 c, u32 *d) {
    a->mUnk_14 = b;
    a->mUnk_15 = c;
    a->mUnk_16 = b << 3;
    a->mUnk_18 = c << 3;
    a->mUnk_08 = (b * c) << 5;
    if (d != 0) {
        a->mUnk_04 = d;
        a->mUnk_0a = 0;
    } else {
        a->mUnk_04 = (u32 *) func_020b20e8(a->mUnk_08);
        a->mUnk_0a = 1;
    }
}
