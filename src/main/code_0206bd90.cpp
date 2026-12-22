#include "main/code_0206bd90.h"
#include "main/code_02003260.h"

#pragma thumb off

void RemoveEffectEmittersByIdOwner(Unk020698d4 *manager, u32 effectId, s32 owner) {
    u32 i;
    for (i = 0; i < manager->mUnk_1a; i++) {
        u32 byteOffset = i * 96;
        s32 *ownerWord = &((Unk0206e77c *) ((u8 *) manager->mUnk_04 + byteOffset))->mUnk_50;
        s32 ownerRef;
        if (func_02007818(ownerWord) != 0) {
            ownerRef = *ownerWord;
        } else {
            ownerRef = 0;
        }
        if (ownerRef == owner && effectId == *(u16 *) ((u8 *) manager->mUnk_04 + byteOffset)) {
            func_0206e77c((Unk0206e77c *) ((u8 *) manager->mUnk_04 + byteOffset));
        }
    }
}
