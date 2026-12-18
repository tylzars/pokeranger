#include "main/code_02095c48.h"
#include "main/code_02095b20.h"

#pragma thumb off

static inline void func_02095b20_inline(Unk020b51f8 *a, u32 b) {
    if (a->mUnk_08 != 0) {
        func_020b51f8(a);
    }
    a->mUnk_00 = 0;
    a->mUnk_04 = b;
}

Unk02095b54 *func_02095c48(Unk02095b54 *a, u32 b) {
    *(s32 *) &a->mUnk_0000.mUnk_00 = 0;
    a->mUnk_0000.mUnk_04 = 0;
    a->mUnk_0000.mUnk_08 = 0;
    a->mUnk_0000.mUnk_0c = 0;
    a->mUnk_0010.mUnk_00 = 0;
    a->mUnk_0010.mUnk_04 = 0;
    a->mUnk_0010.mUnk_08 = 0;
    a->mUnk_0010.mUnk_0c = 0;
    func_02095b20_inline((Unk020b51f8 *) &a->mUnk_0000, b);
    func_02095b20_inline((Unk020b51f8 *) &a->mUnk_0010, 512);
    Unk020b5214B *q = a->mUnk_0020;
    for (s32 i = 0; i < 512; i++, q++) {
        func_020b5354(&a->mUnk_0010, q, 1, 1);
    }
    Unk02095b54B *p = a->mUnk_2820;
    for (s32 i = 0; i < 512; i++, p++) {
        if (p != 0) {
            p->mUnk_00 = 0;
            p->mUnk_04 = (u32) a;
        }
    }
    return a;
}
