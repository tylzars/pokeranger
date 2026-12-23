#include "main/code_02041210.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"

#pragma thumb on

int UnkStruct_020346f0::GetPlayerDistance() {
    Vec3 *position = vfunc_76();
    Vec3 *player = func_02044934();
    Vec3 *positionAgain = vfunc_76();
    Vec3 *playerAgain = func_02044934();
    return func_020446f0(position->x - player->x, positionAgain->z - playerAgain->z);
}
