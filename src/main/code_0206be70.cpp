#include "main/code_0206be70.h"
#include "main/code_02003260.h"

#pragma thumb off

// The owner filters only the objects: emitters of these ids are freed for every owner
void StopEffectFamilyByOwner(Unk020519ccH *manager, u16 effectId, s32 owner) {
    EffectReqCsvRow *request = GetEffectReqCsvRow(gEffectCsvTables, effectId);
    u32 i;
    StopOwnerEffectsByIds(manager, effectId, request->mTrailEffectId, request->mEndEffectId, request->mEndHitEffectId,
                          request->mChildEffectId, owner);
    for (i = 0; i < manager->mEmitterCount; i++) {
        u32 byteOffset = i * sizeof(Unk0206e77c);
        u16 emitterEffectId = *(u16 *) ((u8 *) manager->mEmitters + byteOffset);
        Unk0206e77c *emitter = (Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset);
        if (effectId == emitterEffectId || request->mTrailEffectId == emitterEffectId ||
            request->mEndEffectId == emitterEffectId || request->mEndHitEffectId == emitterEffectId ||
            request->mChildEffectId == emitterEffectId) {
            ReleaseEffectEmitter(emitter);
        }
    }
}

void RemoveEffectEmittersByOwner(Unk020519ccH *manager, s32 owner) {
    s32 i;
    for (i = 0; i < manager->mEmitterCount; i++) {
        u32 byteOffset = i * sizeof(Unk0206e77c);
        s32 *ownerWord = &((Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset))->mOwner;
        s32 ownerRef;
        if (IsCharacterHandleValid(ownerWord) != 0) {
            ownerRef = *ownerWord;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner) {
            ReleaseEffectEmitter((Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset));
        }
    }
}
