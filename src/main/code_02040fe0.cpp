#include "main/code_02040fe0.h"

void UnkStruct_020346f0::func_02040fe0(s32 b) {
    s32 s = mKind;
    if (s == 0 || s == 1 || s == 3) {
        if (b != 0) {
            mUnk_344.mUnk_0c |= 2;
        } else {
            mUnk_344.mUnk_0c &= ~2;
        }
    } else {
        mUnk_344.mUnk_0c &= ~2;
    }
}
