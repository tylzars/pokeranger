#include "Pokemon/sized_effect_14e.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Effect/plain_effect_spawn.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Math/vector_arithmetic.h"
#include "Map/map.h"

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
