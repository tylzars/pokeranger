#include "main/code_02029ee4.h"

#pragma thumb off

void func_02029f3c(Unk020295fc *a, s32 b) {
    if (b != 0) {
        a->mUnk_28 |= 8;
    } else {
        a->mUnk_28 &= ~8;
    }
}

void func_02029f1c(Unk020295fc *a, s32 b) {
    if (b != 0) {
        a->mUnk_28 |= 0x400;
    } else {
        a->mUnk_28 &= ~0x400;
    }
}

void func_02029f10(void *a, int b, int c) {
    Unk020295fc *x = (Unk020295fc *) a;
    x->mUnk_04 = b;
    x->mUnk_08 = c;
}

void func_02029efc(Unk020295fc *a, Unk02029efc *b) {
    a->mUnk_04 = b->mUnk_00;
    a->mUnk_08 = b->mUnk_04;
}

s32 func_02029ef4(void *a) {
    return ((Unk020295fc *) a)->mUnk_04;
}

s32 func_02029eec(Unk020295fc *a) {
    return a->mUnk_08;
}

void func_02029ee4(Unk020295fc *a, u8 b) {
    a->mUnk_2c = b;
}
