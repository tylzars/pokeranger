#include "main/code_02007484.h"
#include "main/code_020073a0.h"

#pragma thumb off

void func_02007484(void *a, s32 b, s32 c) {
    Unk02007354 *p = (Unk02007354 *) a;
    if (p->mUnk_20 == 31 || p->mUnk_20 == 0) {
        p->vfunc_0c();
    } else {
        p->mUnk_28 = b;
        func_020073a0(p);
    }
}
