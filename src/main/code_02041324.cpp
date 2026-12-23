#include "main/code_02041324.h"
#include "main/code_020413cc.h"

int Pokemon::GetWalkSpeed() {
    s32 speed;
    s32 kind;

    kind = mKind;
    if (kind == 0) {
        speed = mRecord->mUnk_2c->mWalkSpeed;
    } else if (kind == 1) {
        speed = mRecord->mUnk_34->mWalkSpeed;
    } else if (kind == 2 || kind == 3) {
        speed = mRecord->mUnk_30->mWalkSpeed;
    }
    speed = ScaleBySpeedRate(this, speed);
    if (mSlowed != 0) {
        speed >>= 1;
    }
    return speed;
}

int Pokemon::GetRunSpeed() {
    s32 speed;
    s32 kind;

    kind = mKind;
    if (kind == 0) {
        speed = mRecord->mUnk_2c->mRunSpeed;
    } else if (kind == 1) {
        speed = mRecord->mUnk_34->mRunSpeed;
    } else if (kind == 2 || kind == 3) {
        speed = mRecord->mUnk_30->mRunSpeed;
    }
    speed = ScaleBySpeedRate(this, speed);
    if (mSlowed != 0) {
        speed >>= 1;
    }
    return speed;
}
