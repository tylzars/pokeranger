#include "main/code_02040018.h"
#include "main/code_020050cc.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"
#include "main/code_0206a390.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"

#pragma thumb on

void SetCondition8EffectHold(Character *character, int enabled) {
    if (enabled) {
        if ((character->mConditionFlags & CONDITION_FLAG_CONDITION8_HOLD) == 0) {
            Vec3 offset;
            Vec3 position;
            Vec3 *characterPosition;
            EffectHandle effectHandle;
            character->mConditionFlags |= CONDITION_FLAG_CONDITION8_HOLD;
            character->mConditionFrames = 0;
            offset = character->GetEffectOffset();
            characterPosition = character->GetPosition();
            position = *characterPosition;
            AddToVec(&position, offset);
            SetEffectHandle(&effectHandle, SpawnEffect(&character->mAccessMap->mEffectMgr, 0x7d, character, &position,
                                                       0, 0, 0xffff, 0, 0, 6));
            character->mCondition8Effect.mEmitter = effectHandle.mEmitter;
            character->mCondition8Effect.mSerial = effectHandle.mSerial;
        }
    } else {
        character->mConditionFlags &= ~CONDITION_FLAGS_CONDITION8;
        if (IsEffectAlive(&character->mCondition8Effect) != FALSE) {
            StopEffect(&character->mCondition8Effect);
        }
    }
}
