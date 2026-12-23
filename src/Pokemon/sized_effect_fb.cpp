#include "Pokemon/sized_effect_fb.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Effect/plain_effect_spawn.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

void Pokemon::SpawnSizedEffectfb() {
    Vec3 *posX = GetPosition();
    Vec3 *posY = GetPosition();
    Vec3 *posZ = GetPosition();
    Vec3 spawnPos;
    EffectHandle effectLarge;
    EffectHandle effectSmall;
    EffectHandle effectMid;
    SetVec(&spawnPos, posX->x, posY->y, posZ->z + 0x400);
    if (IsLargeSize() != FALSE) {
        SpawnPlainEffect(&effectLarge, this, 0xfd, &spawnPos, 0, 0, 0xffff);
    } else if (IsSmallSize() != FALSE) {
        SpawnPlainEffect(&effectSmall, this, 0xfb, &spawnPos, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&effectMid, this, 0xfc, &spawnPos, 0, 0, 0xffff);
    }
}
