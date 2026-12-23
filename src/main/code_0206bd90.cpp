#include "main/code_0206bd90.h"
#include "main/code_02003260.h"

#pragma thumb off

void RemoveEffectEmittersByIdOwner(EffectMgr *manager, u32 effectId, Character *owner) {
    u32 i;
    for (i = 0; i < manager->mEmitterCount; i++) {
        CharacterHandle *ownerWord = &manager->mEmitters[i].mOwner;
        Character *ownerRef;
        if (IsCharacterHandleValid(ownerWord) != 0) {
            ownerRef = ownerWord->mCharacter;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner && effectId == manager->mEmitters[i].mEffectId) {
            ReleaseEffectEmitter(&manager->mEmitters[i]);
        }
    }
}
