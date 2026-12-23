#include "main/code_02040018.h"
#include "main/code_0203ff9c.h"
#include "main/code_02047210.h"

#pragma thumb on

void SpawnPlainEffect(Unk0206a318C *handle, UnkStruct_020346f0 *owner, u32 effectId, Vec3 *position, Vec3 *d,
                      Vec3 *offset, u16 duration) {
    SetEffectHandle(handle,
                    SpawnEffect(&owner->mUnk_2f8->mUnk_19b0, effectId, owner, position, d, offset, duration, 0, 0, 1));
}
