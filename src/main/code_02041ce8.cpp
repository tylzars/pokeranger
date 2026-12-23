#include "main/code_02041ce8.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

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
