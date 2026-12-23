#include "main/code_02004f54.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"

#pragma thumb on

void SetCondition4EffectHold(Unk02003260A *character, int enabled) {
    if (enabled) {
        if ((character->mUnk_41c & 0x200) == 0) {
            character->mUnk_41c |= 0x200;
            character->mUnk_449 = 0;
        }
    } else {
        character->mUnk_41c &= ~0x300;
        if (IsEffectAlive(&character->mUnk_454) != 0) {
            StopEffect(&character->mUnk_454);
        }
    }
}
