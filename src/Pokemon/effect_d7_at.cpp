#include "Pokemon/effect_d7_at.h"
#include "Effect/plain_effect_spawn.h"

#pragma thumb on

void Pokemon::SpawnEffectd7At(Vec3 *position) {
    EffectHandle effect;
    SpawnPlainEffect(&effect, this, 0xd7, position, 0, 0, 0xffff);
}
