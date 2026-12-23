#include "main/code_02041bf4.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"
#include "main/code_02047210.h"

#pragma thumb on

void Pokemon::SetSizedEffect14e(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        Vec3 offset;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        if (IsLargeSize()) {
            EffectHandle largeHandle;
            SpawnPlainEffect(&largeHandle, this, 0x150, &spawnPos, 0, &offset, 0xffff);
        } else if (IsSmallSize()) {
            EffectHandle smallHandle;
            SpawnPlainEffect(&smallHandle, this, 0x14e, &spawnPos, 0, &offset, 0xffff);
        } else {
            EffectHandle middleHandle;
            SpawnPlainEffect(&middleHandle, this, 0x14f, &spawnPos, 0, &offset, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 0x150, this);
    } else if (IsSmallSize()) {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 0x14e, this);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 0x14f, this);
    }
}
