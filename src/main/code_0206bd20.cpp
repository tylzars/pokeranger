#include "main/code_0206bd20.h"
#include "main/code_0206bd90.h"
#include "main/code_02003260.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopEffectByIdOwner(EffectMgr *manager, s16 effectId, Character *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        Character *ownerRef;
        if (IsCharacterHandleValid(&effect->mOwner) != 0) {
            ownerRef = effect->mOwner.mCharacter;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner && effect->mEffectId == effectId) {
            StopActiveEffect(effect);
        }
    }
    RemoveEffectEmittersByIdOwner(manager, effectId, owner);
}
