#include "main/code_0206bd20.h"
#include "main/code_0206bd90.h"
#include "main/code_02003260.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopEffectByIdOwner(Unk020519ccH *manager, s16 effectId, s32 owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        s32 ownerRef;
        if (IsCharacterHandleValid(&effect->mUnk_34c) != 0) {
            ownerRef = effect->mUnk_34c;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner && effect->mUnk_2b6 == effectId) {
            StopActiveEffect(effect);
        }
    }
    RemoveEffectEmittersByIdOwner(manager, effectId, owner);
}
