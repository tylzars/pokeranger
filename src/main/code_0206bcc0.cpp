#include "main/code_0206bcc0.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopFollowEffectsByOwner(EffectMgr *manager, Pokemon *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        s32 ownerRef = IsCharacterHandleValid(&effect->mOwner) != 0 ? effect->mOwner : 0;
        if (ownerRef == (s32) owner) {
            if ((u32) (effect->mMoveKind - EFFECT_MOVE_FOLLOW_OWNER) <= 1) {
                StopActiveEffect(effect);
            }
        }
    }
}
