#include "main/code_0206be10.h"
#include "main/code_0206bd90.h"
#include "main/code_0206be70.h"
#include "main/code_02003260.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopAllEffectsByOwner(EffectMgr *manager, Character *owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        Character *ownerRef;
        if (IsCharacterHandleValid(&effect->mOwner) != 0) {
            ownerRef = effect->mOwner.mCharacter;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner) {
            StopActiveEffect(effect);
        }
    }
    RemoveEffectEmittersByOwner(manager, owner);
}
