#include "main/code_0206be70.h"
#include "main/code_02003260.h"

#pragma thumb off

// The owner filters only the objects: emitters of these ids are freed for every owner
void StopEffectFamilyByOwner(Unk020698d4 *manager, u16 effectId, s32 owner) {
    Unk020f46b4A *request = func_020697e4(data_020f46b4, effectId);
    u32 i;
    func_02069928(manager, effectId, request->mUnk_34, request->mUnk_36, request->mUnk_38_0, request->mUnk_38_11,
                  owner);
    for (i = 0; i < manager->mUnk_1a; i++) {
        u32 byteOffset = i * 96;
        u16 slotId = *(u16 *) ((u8 *) manager->mUnk_04 + byteOffset);
        Unk0206e77c *emitter = (Unk0206e77c *) ((u8 *) manager->mUnk_04 + byteOffset);
        if (effectId == slotId || request->mUnk_34 == slotId || request->mUnk_36 == slotId ||
            request->mUnk_38_0 == slotId || request->mUnk_38_11 == slotId) {
            func_0206e77c(emitter);
        }
    }
}

void RemoveEffectEmittersByOwner(Unk020698d4 *manager, s32 owner) {
    s32 i;
    for (i = 0; i < manager->mUnk_1a; i++) {
        u32 byteOffset = i * 96;
        s32 *ownerWord = &((Unk0206e77c *) ((u8 *) manager->mUnk_04 + byteOffset))->mUnk_50;
        s32 ownerRef;
        if (func_02007818(ownerWord) != 0) {
            ownerRef = *ownerWord;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner) {
            func_0206e77c((Unk0206e77c *) ((u8 *) manager->mUnk_04 + byteOffset));
        }
    }
}
