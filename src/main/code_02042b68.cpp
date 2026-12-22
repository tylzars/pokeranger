#include "main/code_02042b68.h"

s32 UnkStruct_020346f0::GetTurnSpeed() {
    s32 speed = mUnk_4b8->mTurnSpeed;
    if (mRunning != 0) {
        speed <<= 1;
        if (speed < 200) {
            speed = 200;
        }
    }
    return speed;
}
