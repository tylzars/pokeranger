#include "main/code_02004f54.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"

#pragma thumb on

void SetCondition4EffectHold(Character *character, int enabled) {
    if (enabled) {
        if ((character->mConditionFlags & CONDITION_FLAG_CONDITION4_HOLD) == 0) {
            character->mConditionFlags |= CONDITION_FLAG_CONDITION4_HOLD;
            character->mCondition4Frames = 0;
        }
    } else {
        character->mConditionFlags &= ~CONDITION_FLAGS_CONDITION4;
        if (IsEffectAlive(&character->mCondition4Effect) != FALSE) {
            StopEffect(&character->mCondition4Effect);
        }
    }
}
