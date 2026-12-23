#include "main/code_020411d0.h"
#include "main/code_0204307c.h"

#pragma thumb on

int UnkStruct_020346f0::GetTargetDistance() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    return ComputeLength2D(p->x - mTarget.x, q->z - mTarget.z);
}
