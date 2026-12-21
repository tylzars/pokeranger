#include "main/code_02029ee4.h"

#pragma thumb off

void func_02029f3c(Obj *a, s32 b) {
    if (b != 0) {
        a->mUnk_28 |= 8;
    } else {
        a->mUnk_28 &= ~8;
    }
}

void func_02029f1c(Obj *a, s32 b) {
    if (b != 0) {
        a->mUnk_28 |= 0x400;
    } else {
        a->mUnk_28 &= ~0x400;
    }
}

void func_02029f10(void *a, int b, int c) {
    Obj *x = (Obj *) a;
    x->mUnk_04 = b;
    x->mUnk_08 = c;
}

void func_02029efc(Obj *a, Vec3 *b) {
    a->mUnk_04 = b->x;
    a->mUnk_08 = b->y;
}

s32 func_02029ef4(void *a) {
    return ((Obj *) a)->mUnk_04;
}

s32 func_02029eec(Obj *a) {
    return a->mUnk_08;
}

void func_02029ee4(Obj *a, s32 b) {
    a->mUnk_2c = b;
}
