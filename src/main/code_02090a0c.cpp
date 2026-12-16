#include "main/code_02090a0c.h"
#include "code_020c1734.h"

#pragma thumb off

void func_02090a0c(Unk02090a0c *a, s32 b) {
    a->mUnk_00 = b;
    a->mUnk_18 = func_020c1734(a->mUnk_00, data_020de4a0[a->mUnk_32]) << 4;
    a->mUnk_14 = a->mUnk_18;
    a->mUnk_10 = a->mUnk_14;
}
