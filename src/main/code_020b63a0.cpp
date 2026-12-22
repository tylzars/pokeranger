#include "main/code_020b63a0.h"
#include "main/code_020b5504.h"

#pragma thumb off

u32 func_020b63b8(Unk020b63a0 *a) {
    Unk020b5504B *p = a->mUnk_04;
    if (p != 0) {
        return p->mUnk_04->mUnk_00;
    }
    return 0;
}

u32 func_020b63a0(Unk020b63a0 *a) {
    Unk020b5504B *p = a->mUnk_08;
    if (p != 0) {
        return p->mUnk_04->mUnk_00;
    }
    return 0;
}
