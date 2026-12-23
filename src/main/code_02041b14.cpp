#include "main/code_02041b14.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_0206be70.h"
#include "main/code_02047210.h"

#pragma thumb on

void Pokemon::SetSizedEffect158(BOOL enable) {
    if (enable) {
        Vec3 *position = GetShapePosition();
        Vec3 spawnPos;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        if (IsLargeSize()) {
            EffectHandle largeHandle;
            SpawnPlainEffect(&largeHandle, this, 0x15a, &spawnPos, 0, 0, 0xffff);
        } else if (IsSmallSize()) {
            EffectHandle smallHandle;
            SpawnPlainEffect(&smallHandle, this, 0x158, &spawnPos, 0, 0, 0xffff);
        } else {
            EffectHandle middleHandle;
            SpawnPlainEffect(&middleHandle, this, 0x159, &spawnPos, 0, 0, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, 0x15a, this);
    } else if (IsSmallSize()) {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, 0x158, this);
    } else {
        StopEffectFamilyByOwner(&mAccessMap->mEffectMgr, 0x159, this);
    }
}
