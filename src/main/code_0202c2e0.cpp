#include "main/code_0202c2e0.h"

#pragma thumb off

// non-matching: regs: the stores of 0 at +0x4 through +0x1c use r0, not r2
Unk0202c330 *func_0202c2e0(Unk0202c330 *a, u16 b) {
    *(const void **) a = data_020e64c4;
    a->mUnk_04 = 0;
    a->mUnk_08 = 0;
    a->mUnk_0c = 0;
    a->mUnk_10 = 0;
    a->mUnk_14 = b;
    a->mUnk_18 = 0;
    a->mUnk_1a = 0;
    a->mUnk_1c = 0;
    func_0202c330(a, func_0202c35c());
    return a;
}
