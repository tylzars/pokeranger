#include "main/code_020ac32c.h"
#include "main/code_020d93b4.h"
#include "main/code_020aef18.h"

#pragma thumb on

void func_020ac358(Unk020a9b4cA *a, Unk020a9b4cB **b) {
    u8 e[1];
    u8 f[1];
    func_020d93b4(&e[0], 1);
    if (a->mUnk_04 < a->mUnk_08) {
        a->mUnk_04++;
        a->mUnk_00[a->mUnk_04 - 1] = *b;
    } else {
        func_020af244(a, b, *(Unk020a9b4cG *) func_020d93b4(&f[0], 1));
    }
}

Unk020a9b4cF *func_020ac32c(Unk020a9b4cF *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    a->mUnk_00 = data_020ef4e4;
    a->mUnk_04 = b;
    a->mUnk_00 = data_020ef2a4;
    a->mUnk_08 = c;
    a->mUnk_0c = d;
    a->mUnk_10 = e;
    a->mUnk_14 = f;
    a->mUnk_20 = g;
    a->mUnk_24 = h;
    return a;
}
