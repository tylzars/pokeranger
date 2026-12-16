#include "main/code_0202c2e0.h"

#pragma thumb off

// non-matching: regs: the stores of 0 at +0x4 through +0x1c use r0, not r2
Unk0202c330::Unk0202c330(u16 b) {
    *(const void **) this = data_020e64c4;
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
    mUnk_10 = 0;
    mUnk_14 = b;
    mUnk_18 = 0;
    mUnk_1a = 0;
    mUnk_1c = 0;
    func_0202c330(this, func_0202c35c());
}
