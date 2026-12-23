#include "main/code_020051a8.h"
#include "code_020c1b28.h"
#include "main/code_0206549c.h"

#pragma thumb on

s32 GetCharacterMoveX(UnkStruct_02007bc4 *character) {
    return character->mUnk_3fc;
}

s32 GetCharacterMoveY(UnkStruct_02007bc4 *character) {
    return character->mUnk_400;
}

s32 UnkStruct_02007bc4::func_020051a8() {
    s32 moveX = mUnk_3fc;
    s32 moveY = mUnk_400;
    s32 i;
    if (moveX != 0 && moveY != 0) {
        for (i = 0; i < 10 && (moveX < 0 ? -moveX : moveX) < 0x1000 && (moveY < 0 ? -moveY : moveY) < 0x1000; i++) {
            moveX <<= 1;
            moveY <<= 1;
        }
    }
    return FX_Atan2(-moveX, moveY);
}
