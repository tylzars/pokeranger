#include "main/code_0206be10.h"
#include "main/code_0206bd90.h"
#include "main/code_0206be70.h"
#include "main/code_02003260.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopAllEffectsByOwner(Unk020519ccH *manager, s32 owner) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        s32 ownerRef;
        if (IsCharacterHandleValid(&effect->mUnk_34c) != 0) {
            ownerRef = effect->mUnk_34c;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner) {
            StopActiveEffect(effect);
        }
    }
    RemoveEffectEmittersByOwner(manager, owner);
}
