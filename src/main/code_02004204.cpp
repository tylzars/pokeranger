#include "main/code_02004204.h"
#include "main/code_02003e88.h"
#include "main/code_02004238.h"
#include "main/code_02007bc4.h"

#pragma thumb on

void Player::SetHiddenByState(s32 hidden) {
    if (hidden != 0) {
        mCharacterFlags |= CHARACTER_FLAG_HIDDEN_BY_STATE;
    } else {
        mCharacterFlags &= ~CHARACTER_FLAG_HIDDEN_BY_STATE;
    }
    RefreshCharacterTouchable(this);
}
