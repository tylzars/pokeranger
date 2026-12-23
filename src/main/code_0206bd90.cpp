#include "main/code_0206bd90.h"
#include "main/code_02003260.h"

#pragma thumb off

void RemoveEffectEmittersByIdOwner(Unk020519ccH *manager, u32 effectId, s32 owner) {
    u32 i;
    for (i = 0; i < manager->mEmitterCount; i++) {
        u32 byteOffset = i * 96;
        s32 *ownerWord = &((Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset))->mUnk_50;
        s32 ownerRef;
        if (IsCharacterHandleValid(ownerWord) != 0) {
            ownerRef = *ownerWord;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner && effectId == *(u16 *) ((u8 *) manager->mEmitters + byteOffset)) {
            ReleaseEffectEmitter((Unk0206e77c *) ((u8 *) manager->mEmitters + byteOffset));
        }
    }
}
