#include "Pokemon/effects_c9_ca.h"
#include "Map/map.h"
#include "Effect/plain_effect_spawn.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

void Pokemon::SetEffectc9(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        Vec3 offset;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 201, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 201, this);
    }
}

void Pokemon::SetEffectca(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        Vec3 offset;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 202, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 202, this);
    }
}
