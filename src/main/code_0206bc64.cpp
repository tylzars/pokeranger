#include "main/code_0206bc64.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RequestEffectFinishByOwner(Unk020519ccH *manager, s32 owner) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (effect->mUnk_339_0 != EFFECT_STATE_FREE) {
            s32 ownerRef = IsCharacterHandleValid(&effect->mUnk_34c) ? effect->mUnk_34c : 0;
            if (ownerRef == owner) {
                effect->mUnk_339_3 = EFFECT_FINISH_REQUESTED;
            }
        }
        effect = effect->mUnk_360;
    }
}
