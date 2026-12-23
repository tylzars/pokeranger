#include "main/code_020411d0.h"
#include "main/code_0204307c.h"

#pragma thumb on

int Pokemon::GetTargetDistance() {
    Vec3 *p = GetPosition();
    Vec3 *q = GetPosition();
    return ComputeLength2D(p->x - mTarget.x, q->z - mTarget.z);
}
