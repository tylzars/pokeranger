#include "main/code_0206be70.h"
#include "main/code_02003260.h"

#pragma thumb off

// The owner filters only the objects: emitters of these ids are freed for every owner
void StopEffectFamilyByOwner(EffectMgr *manager, u16 effectId, Character *owner) {
    EffectReqCsvRow *request = GetEffectReqCsvRow(gEffectCsvTables, effectId);
    u32 i;
    StopOwnerEffectsByIds(manager, effectId, request->mTrailEffectId, request->mEndEffectId, request->mEndHitEffectId,
                          request->mChildEffectId, owner);
    for (i = 0; i < manager->mEmitterCount; i++) {
        u16 emitterEffectId = manager->mEmitters[i].mEffectId;
        Unk0206e77c *emitter = &manager->mEmitters[i];
        if (effectId == emitterEffectId || request->mTrailEffectId == emitterEffectId ||
            request->mEndEffectId == emitterEffectId || request->mEndHitEffectId == emitterEffectId ||
            request->mChildEffectId == emitterEffectId) {
            ReleaseEffectEmitter(emitter);
        }
    }
}

void RemoveEffectEmittersByOwner(EffectMgr *manager, Character *owner) {
    s32 i;
    for (i = 0; i < manager->mEmitterCount; i++) {
        CharacterHandle *ownerWord = &manager->mEmitters[i].mOwner;
        Character *ownerRef;
        if (IsCharacterHandleValid(ownerWord) != 0) {
            ownerRef = ownerWord->mCharacter;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner) {
            ReleaseEffectEmitter(&manager->mEmitters[i]);
        }
    }
}
