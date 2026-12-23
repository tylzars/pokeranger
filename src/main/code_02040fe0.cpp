#include "main/code_02040fe0.h"

void UnkStruct_020346f0::SetTouchable(s32 enabled) {
    s32 kind = mKind;
    if (kind == 0 || kind == 1 || kind == 3) {
        if (enabled != 0) {
            mUnk_344.mFlags |= 2;
        } else {
            mUnk_344.mFlags &= ~2;
        }
    } else {
        mUnk_344.mFlags &= ~2;
    }
}
