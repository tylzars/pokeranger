#include "main/code_0202a9d0.h"

#pragma thumb off

void func_0202aa08(Unk0202a3f0 *a, Unk0202a3f0 **b, Unk0202a3f0 **c) {
    if (*b != 0) {
        (*b)->mUnk_48 = a;
        a->mUnk_44 = *b;
    } else {
        a->mUnk_44 = 0;
    }
    a->mUnk_48 = 0;
    *b = a;
    if (*c == 0) {
        *c = a;
    }
}

void func_0202a9d0(Unk0202a3f0 *a, Unk0202a3f0 **b, Unk0202a3f0 **c) {
    if (*c != 0) {
        (*c)->mUnk_44 = a;
        a->mUnk_48 = *c;
    } else {
        a->mUnk_48 = 0;
    }
    a->mUnk_44 = 0;
    *c = a;
    if (*b == 0) {
        *b = a;
    }
}
