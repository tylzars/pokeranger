#include "main/code_02029e68.h"

#pragma thumb off

void func_02029e7c(Obj *a, s32 b) {
    a->mUnk_30 = b;
}

s32 func_02029e68(Obj *a) {
    if (a->mUnk_28 & 1) {
        return 1;
    }
    return 0;
}
