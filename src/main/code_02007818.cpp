#include "main/code_02007818.h"

void func_02007830(Unk02003260G *a, Unk02003260A *b) {
    a->mUnk_00 = b;
    if (b != 0) {
        a->mUnk_04 = b->mUnk_04;
    }
}

s32 func_02007818(void *a) {
    Unk02003260G *x = (Unk02003260G *) a;
    s32 r = 0;
    if (x->mUnk_00 != 0) {
        if (x->mUnk_04 == x->mUnk_00->mUnk_04) {
            r = 1;
        }
    }
    return r;
}
