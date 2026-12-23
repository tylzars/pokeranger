#include "main/code_02041a8c.h"
#include "main/code_0203ff9c.h"

#pragma thumb on

void Pokemon::SpawnEffecte0At(Vec3 *position) {
    EffectHandle effect;
    SpawnPlainEffect(&effect, this, 0xe0, position, 0, 0, 0xffff);
}
