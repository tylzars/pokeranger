#include "main/code_0203a5a4.h"

void func_0203a5d0(UnkStruct_020346f0 *a) {
    a->mUnk_6d0 = 1;
    a->mUnk_6d1[1] = 0;
    a->mUnk_6d1[0] = 0;
    a->mUnk_6d3 = 1;
    a->mUnk_6d4[0] = 0;
    a->mUnk_6d6 = 1;
    a->mUnk_6d8 = 0;
    a->mUnk_6e0 = 0;
}

s32 func_0203a5a4(UnkStruct_020346f0 *a) {
    s32 r = 0;
    if (a->mUnk_6d0 != 0) {
        r = 1;
    }
    if (a->mUnk_6d6 > 0) {
        a->mUnk_6d6--;
        if (a->mUnk_6d6 == 0) {
            r = 1;
        }
    }
    return r;
}
