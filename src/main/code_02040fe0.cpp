#include "main/code_02040fe0.h"

void UnkStruct_020346f0::func_02040fe0(s32 enable) {
    s32 kind = mKind;
    if (kind == 0 || kind == 1 || kind == 3) {
        if (enable != 0) {
            mUnk_344.mUnk_0c |= 2;
        } else {
            mUnk_344.mUnk_0c &= ~2;
        }
    } else {
        mUnk_344.mUnk_0c &= ~2;
    }
}
