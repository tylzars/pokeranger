#include "main/code_020051a8.h"
#include "code_020c1b28.h"
#include "main/code_0206549c.h"

#pragma thumb on

s32 GetCharacterMoveX(Character *character) {
    return character->mMoveInputX;
}

s32 GetCharacterMoveY(Character *character) {
    return character->mMoveInputY;
}

// Short input vectors are doubled first to keep the angle precise.
s32 Character::GetMoveInputHeading() {
    s32 moveX = mMoveInputX;
    s32 moveY = mMoveInputY;
    s32 i;
    if (moveX != 0 && moveY != 0) {
        for (i = 0; i < 10 && (moveX < 0 ? -moveX : moveX) < 0x1000 && (moveY < 0 ? -moveY : moveY) < 0x1000; i++) {
            moveX <<= 1;
            moveY <<= 1;
        }
    }
    return FX_Atan2(-moveX, moveY);
}
