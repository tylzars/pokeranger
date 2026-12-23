#include "main/code_02041210.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"

#pragma thumb on

int UnkStruct_020346f0::GetPlayerDistance() {
    Vec3 *position = vfunc_76();
    Vec3 *player = GetPlayerPosition();
    Vec3 *positionAgain = vfunc_76();
    Vec3 *playerAgain = GetPlayerPosition();
    return ComputeLength2D(position->x - player->x, positionAgain->z - playerAgain->z);
}
