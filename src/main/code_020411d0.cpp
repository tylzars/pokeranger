#include "main/code_020411d0.h"
#include "main/code_0204307c.h"

#pragma thumb on

int Pokemon::GetTargetDistance() {
    Vec3 *p = vfunc_08();
    Vec3 *q = vfunc_08();
    return ComputeLength2D(p->x - mTarget.x, q->z - mTarget.z);
}
