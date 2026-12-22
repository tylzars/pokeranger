#include "main/code_02040fe0.h"

void UnkStruct_020346f0::func_02040fe0(s32 b) {
    s32 s = mKind;
    if (s == 0 || s == 1 || s == 3) {
        if (b != 0) {
            mUnk_350 |= 2;
        } else {
            mUnk_350 &= ~2;
        }
    } else {
        mUnk_350 &= ~2;
    }
}
