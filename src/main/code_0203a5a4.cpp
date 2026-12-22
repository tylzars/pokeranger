#include "main/code_0203a5a4.h"

void UnkStruct_020346f0::func_0203a5d0() {
    mUnk_6d0 = 1;
    mUnk_6d2 = 0;
    mUnk_6d1 = 0;
    mUnk_6d3 = 1;
    mUnk_6d4 = 0;
    mUnk_6d6 = 1;
    mUnk_6d8 = 0;
    mUnk_6e0 = 0;
}

s32 UnkStruct_020346f0::func_0203a5a4() {
    s32 r = 0;
    if (mUnk_6d0 != 0) {
        r = 1;
    }
    if (mUnk_6d6 > 0) {
        mUnk_6d6--;
        if (mUnk_6d6 == 0) {
            r = 1;
        }
    }
    return r;
}
