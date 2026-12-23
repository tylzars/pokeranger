#include "main/code_02004f54.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"

#pragma thumb on

void SetCondition4EffectHold(Character *character, int enabled) {
    if (enabled) {
        if ((character->mConditionFlags & 0x200) == 0) {
            character->mConditionFlags |= 0x200;
            character->mCondition4Frames = 0;
        }
    } else {
        character->mConditionFlags &= ~0x300;
        if (IsEffectAlive(&character->mCondition4Effect) != 0) {
            StopEffect(&character->mCondition4Effect);
        }
    }
}
