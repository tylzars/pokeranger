#include "main/code_020415d8.h"

s32 UnkStruct_020346f0::GetFacing() {
    if (mUnk_4cc != 0) {
        if (mAnimation == 3) {
            if (mFacing == 0) {
                return 0;
            }
            return 3;
        }
        if (mAnimation == 4) {
            if (mFacing == 0) {
                return 1;
            }
            return 2;
        }
        return mFacing;
    }
    return mFacing;
}
