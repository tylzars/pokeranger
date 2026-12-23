#include "main/code_0206be70.h"
#include "main/code_02003260.h"

#pragma thumb off

// The owner filters only the objects: emitters of these ids are freed for every owner
void StopEffectFamilyByOwner(Unk020698d4 *manager, u16 effectId, s32 owner) {
    EffectReqCsvRow *request = GetEffectReqCsvRow(gEffectCsvTables, effectId);
    u32 i;
    StopOwnerEffectsByIds(manager, effectId, request->mUnk_34, request->mUnk_36, request->mUnk_38_0,
                          request->mChildEffectId, owner);
    for (i = 0; i < manager->mEmitterCount; i++) {
        u32 byteOffset = i * 96;
        u16 slotId = *(u16 *) ((u8 *) manager->mEmitters + byteOffset);
        Unk0206e77c *emitter = (Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset);
        if (effectId == slotId || request->mUnk_34 == slotId || request->mUnk_36 == slotId ||
            request->mUnk_38_0 == slotId || request->mChildEffectId == slotId) {
            ReleaseEffectEmitter(emitter);
        }
    }
}

void RemoveEffectEmittersByOwner(Unk020698d4 *manager, s32 owner) {
    s32 i;
    for (i = 0; i < manager->mEmitterCount; i++) {
        u32 byteOffset = i * 96;
        s32 *ownerWord = &((Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset))->mUnk_50;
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
