#include "main/code_020426a4.h"
#include "main/code_02042ab4.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void Pokemon::SpawnOverheadEffect() {
    EffectHandle effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 10);
    position = *GetPosition();
    SpawnPlainEffect(&effect, this, 0x7f, &position, 0, &offset, 0xffff);
}
