#include "Pokemon/effect_e0_at.h"
#include "Effect/plain_effect_spawn.h"

#pragma thumb on

void Pokemon::SpawnEffecte0At(Vec3 *position) {
    EffectHandle effect;
    SpawnPlainEffect(&effect, this, 0xe0, position, 0, 0, 0xffff);
}
