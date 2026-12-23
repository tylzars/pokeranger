#include "Pokemon/effect_152_at.h"
#include "Effect/plain_effect_spawn.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

void Pokemon::SpawnEffect152At(Vec3 *position) {
    Vec3 offset;
    EffectHandle effect;
    SetVec(&offset, 0, 0, 1);
    SpawnPlainEffect(&effect, this, 0x152, position, 0, &offset, 0xffff);
}
