#include "main/code_020411d0.h"
#include "main/code_0204307c.h"

#pragma thumb on

s32 Pokemon::GetTargetDistance() {
    Vec3 *positionForX = GetPosition();
    Vec3 *positionForZ = GetPosition();
    return ComputeLength2D(positionForX->x - mTarget.x, positionForZ->z - mTarget.z);
}
