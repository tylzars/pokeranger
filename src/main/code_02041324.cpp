#include "main/code_02041324.h"
#include "main/code_020413cc.h"

int UnkStruct_020346f0::GetWalkSpeed() {
    s32 speed;
    s32 kind;

    kind = mUnk_4a0;
    if (kind == 0) {
        speed = mUnk_4b8->mUnk_2c->mWalkSpeed;
    } else if (kind == 1) {
        speed = mUnk_4b8->mUnk_34->mWalkSpeed;
    } else if (kind == 2 || kind == 3) {
        speed = mUnk_4b8->mUnk_30->mWalkSpeed;
    }
    speed = func_020413cc(this, speed);
    if (mSlowed != 0) {
        speed >>= 1;
    }
    return speed;
}

int UnkStruct_020346f0::GetRunSpeed() {
    s32 speed;
    s32 kind;

    kind = mUnk_4a0;
    if (kind == 0) {
        speed = mUnk_4b8->mUnk_2c->mRunSpeed;
    } else if (kind == 1) {
        speed = mUnk_4b8->mUnk_34->mRunSpeed;
    } else if (kind == 2 || kind == 3) {
        speed = mUnk_4b8->mUnk_30->mRunSpeed;
    }
    speed = func_020413cc(this, speed);
    if (mSlowed != 0) {
        speed >>= 1;
    }
    return speed;
}
