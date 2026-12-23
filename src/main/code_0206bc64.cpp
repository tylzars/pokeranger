#include "main/code_0206bc64.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RequestEffectFinishByOwner(EffectMgr *manager, Character *owner) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (effect->mState != EFFECT_STATE_FREE) {
            Character *ownerRef = IsCharacterHandleValid(&effect->mOwner) ? effect->mOwner.mCharacter : 0;
            if (ownerRef == owner) {
                effect->mFinishRequested = EFFECT_FINISH_REQUESTED;
            }
        }
        effect = effect->mNextEffect;
    }
}
