#include "main/code_02004fb0.h"
#include "main/code_0206549c.h"

#pragma thumb on

void Player::func_02004fdc(s32 enabled) {
    if (enabled) {
        if ((mConditionFlags & 0x20) == 0) {
            mConditionFlags |= 0x20;
        }
    } else {
        mConditionFlags &= ~0x30;
    }
}

void Player::func_02004fb0(s32 enabled) {
    if (enabled) {
        if ((mConditionFlags & 0x80) == 0) {
            mConditionFlags |= 0x80;
        }
    } else {
        mConditionFlags &= ~0xc0;
    }
}
