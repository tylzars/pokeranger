#include "main/code_02041bf4.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"

#pragma thumb on

void UnkStruct_020346f0::SetSizedEffect14e(int enable) {
    if (enable) {
        Vec3 *position = vfunc_76();
        Vec3 spawnPos;
        Vec3 offset;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        if (IsLargeSize()) {
            Unk0206a318C largeHandle;
            SpawnPlainEffect(&largeHandle, this, 0x150, &spawnPos, 0, &offset, 0xffff);
        } else if (IsSmallSize()) {
            Unk0206a318C smallHandle;
            SpawnPlainEffect(&smallHandle, this, 0x14e, &spawnPos, 0, &offset, 0xffff);
        } else {
            Unk0206a318C middleHandle;
            SpawnPlainEffect(&middleHandle, this, 0x14f, &spawnPos, 0, &offset, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectByIdOwner(&mUnk_2f8->mUnk_19b0, 0x150, (s32) this);
    } else if (IsSmallSize()) {
        StopEffectByIdOwner(&mUnk_2f8->mUnk_19b0, 0x14e, (s32) this);
    } else {
        StopEffectByIdOwner(&mUnk_2f8->mUnk_19b0, 0x14f, (s32) this);
    }
}
