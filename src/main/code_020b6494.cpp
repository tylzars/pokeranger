#include "main/code_020b6494.h"

#pragma thumb off

void func_020b64ec(Unk020b6494 *a, u32 b) {
    a->mUnk_04 = b;
    a->mUnk_00 = 0;
    a->mUnk_0c = 0;
    a->mUnk_08 = 0;
    a->mUnk_10 = 0;
}

u32 func_020b64cc(Unk020b6494 *a) {
    if (a->mUnk_00 < 0xffff) {
        a->mUnk_00 = a->mUnk_00 + 1;
    }
    return a->mUnk_00;
}

u32 func_020b64b4(Unk020b6494 *a) {
    if (a->mUnk_00 != 0) {
        a->mUnk_00 = a->mUnk_00 - 1;
    }
    return a->mUnk_00;
}

void func_020b6494(Unk020b6494 *a) {
    a->mUnk_00 = 0;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_00 = a->mUnk_00 | 1;
}
