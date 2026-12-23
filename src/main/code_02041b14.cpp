#include "main/code_02041b14.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_0206be70.h"
#include "main/code_02047210.h"

#pragma thumb on

void UnkStruct_020346f0::SetSizedEffect158(int enable) {
    if (enable) {
        Vec3 *position = vfunc_80();
        Vec3 spawnPos;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        if (IsLargeSize()) {
            Unk0206a318C largeHandle;
            SpawnPlainEffect(&largeHandle, this, 0x15a, &spawnPos, 0, 0, 0xffff);
        } else if (IsSmallSize()) {
            Unk0206a318C smallHandle;
            SpawnPlainEffect(&smallHandle, this, 0x158, &spawnPos, 0, 0, 0xffff);
        } else {
            Unk0206a318C middleHandle;
            SpawnPlainEffect(&middleHandle, this, 0x159, &spawnPos, 0, 0, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectFamilyByOwner(&mUnk_2f8->mUnk_19b0, 0x15a, (s32) this);
    } else if (IsSmallSize()) {
        StopEffectFamilyByOwner(&mUnk_2f8->mUnk_19b0, 0x158, (s32) this);
    } else {
        StopEffectFamilyByOwner(&mUnk_2f8->mUnk_19b0, 0x159, (s32) this);
    }
}
