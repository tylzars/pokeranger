#include "Pokemon/sized_effect_158.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Effect/plain_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Map/map.h"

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
