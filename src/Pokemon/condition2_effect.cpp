#include "Pokemon/condition2_effect.h"
#include "Pokemon/collision_size_and_idle.h"
#include "Effect/plain_effect_spawn.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

void Pokemon::SpawnCondition2Effect() {
    Vec3 offset;
    Vec3 position;
    EffectHandle largeHandle;
    EffectHandle smallHandle;
    EffectHandle middleHandle;
    SetVec(&offset, 0, 0, 8);
    position = *GetPosition();
    if (IsLargeSize() != FALSE) {
        SpawnPlainEffect(&largeHandle, this, 0x138, &position, 0, &offset, 0xffff);
    } else if (IsSmallSize() != FALSE) {
        SpawnPlainEffect(&smallHandle, this, 0x136, &position, 0, &offset, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x137, &position, 0, &offset, 0xffff);
    }
}
