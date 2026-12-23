#include "main/code_0206bcc0.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopFollowEffectsByOwner(Unk020519ccH *manager, Pokemon *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        s32 ownerRef = IsCharacterHandleValid(&effect->mUnk_34c) != 0 ? effect->mUnk_34c : 0;
        if (ownerRef == (s32) owner) {
            if ((u32) (effect->mUnk_337_4 - EFFECT_MOVE_FOLLOW_OWNER) <= 1) {
                StopActiveEffect(effect);
            }
        }
    }
}
