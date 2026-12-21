#include "main/code_020b5148.h"
#include "code_020c80ec.h"

#pragma thumb on
#pragma optimization_level 0

void func_020b5148(Unk020b4f84 *a, const void *b, u32 c) {
    u32 d = 0;
    a->mUnk_20 = (Unk020b4f84C *) b;
    *(Unk020b4f84C *) a = *a->mUnk_20;
    if (a->mUnk_00 != c) {
        func_020c80ec();
    }
    d += 32;
    if (a->mUnk_04 != 0) {
        a->mUnk_24 = (u8 *) b + d;
        d += a->mUnk_04;
    }
    if (a->mUnk_08 != 0) {
        a->mUnk_30 = (u32 *) ((u8 *) b + d);
        d += a->mUnk_08 << 2;
    }
    if (a->mUnk_0c != 0) {
        a->mUnk_34 = (Unk020b4f84B *) ((u8 *) b + d);
        d += a->mUnk_0c << 3;
    }
    if (a->mUnk_10 != 0) {
        a->mUnk_38 = (Unk020b4f84B *) ((u8 *) b + d);
        d += a->mUnk_10 << 3;
    }
    if (d < a->mUnk_00) {
        a->mUnk_28 = (u8 *) b + d;
    }
    func_020b4ffc(a);
}
