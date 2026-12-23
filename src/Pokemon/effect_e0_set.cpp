#include "Pokemon/effect_e0_set.h"
#include "Map/map.h"
#include "Effect/plain_effect_spawn.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

void Pokemon::SetEffecte0(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 224, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 224, this);
    }
}
