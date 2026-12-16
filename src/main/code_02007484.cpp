#include "main/code_02007484.h"
#include "main/code_020073a0.h"

#pragma thumb off

void func_02007484(Unk02007354 *a, s32 b, s32 c) {
    if (a->mUnk_20 == 31 || a->mUnk_20 == 0) {
        a->vfunc_0c();
    } else {
        a->mUnk_28 = b;
        func_020073a0(a);
    }
}
