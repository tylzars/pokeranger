#include "main/code_0203a5a4.h"

void UnkStruct_020346f0::ResetMoveState() {
    mMoveStarting = 1;
    mUnk_6d2 = 0;
    mUnk_6d1 = 0;
    mUnk_6d3 = 1;
    mUnk_6d4 = 0;
    mRetargetTimer = 1;
    mUnk_6d8 = 0;
    mUnk_6e0 = 0;
}

s32 UnkStruct_020346f0::DecrementRetargetTimer() {
    s32 r = 0;
    if (mMoveStarting != 0) {
        r = 1;
    }
    if (mRetargetTimer > 0) {
        mRetargetTimer--;
        if (mRetargetTimer == 0) {
            r = 1;
        }
    }
    return r;
}
