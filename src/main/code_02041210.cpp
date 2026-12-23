#include "main/code_02041210.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"

#pragma thumb on

s32 Pokemon::GetPlayerDistance() {
    Vec3 *position = GetPosition();
    Vec3 *player = GetPlayerPosition();
    Vec3 *positionAgain = GetPosition();
    Vec3 *playerAgain = GetPlayerPosition();
    return ComputeLength2D(position->x - player->x, positionAgain->z - playerAgain->z);
}
