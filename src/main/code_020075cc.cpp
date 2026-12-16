#include "main/code_020075cc.h"
#include "main/code_02003260.h"

Unk020075cc *func_020075fc(Unk020075cc *a) {
    func_02007590(a, 0x7fff, 31);
    return a;
}

Unk020075cc *func_020075f0(Unk020075cc *a, u32 b, u32 c) {
    func_02007590(a, b, c);
    return a;
}

void func_020075cc(Unk020075cc *a, u32 b, u32 c, u32 d) {
    if (d == 0) {
        func_02007590(a, b, c);
    } else {
        a->mUnk_10 = d;
        a->mUnk_0c = a->mUnk_10;
        a->mUnk_02 = a->mUnk_00;
        a->mUnk_04 = b;
        a->mUnk_07 = a->mUnk_06;
        a->mUnk_08 = c;
    }
}
