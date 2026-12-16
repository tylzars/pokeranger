#include "main/code_020b4f84.h"

#pragma thumb on

#pragma optimization_level 0
u8 *func_020b4f84(Unk020b4f84 *a, u32 b) {
    if (a->mUnk_20 == 0) {
        return 0;
    }
    if (b < a->mUnk_0c) {
        return a->mUnk_24 + a->mUnk_34[b].mUnk_00;
    }
    return 0;
}

#pragma thumb off
