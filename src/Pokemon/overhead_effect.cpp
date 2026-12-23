#include "Pokemon/overhead_effect.h"
#include "Pokemon/effect_height.h"
#include "Effect/plain_effect_spawn.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

void Pokemon::SpawnOverheadEffect() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 10);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, 0x7f, &position, 0, &offset, 0xffff);
}
