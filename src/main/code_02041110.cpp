#include "main/code_02041110.h"
#include "main/code_0204307c.h"
#include "main/code_0204124c.h"

#pragma thumb on

int UnkStruct_020346f0::GetPointDistance(Vec3 *point) {
    Vec3 *forX = vfunc_76();
    Vec3 *forZ = vfunc_76();
    return ComputeLength2D(forX->x - point->x, forZ->z - point->z);
}

int UnkStruct_020346f0::GetHomeDistance() {
    Vec3 *forX = vfunc_76();
    Vec3 *forZ = vfunc_76();
    return ComputeLength2D(forX->x - mHomePosition.x, forZ->z - mHomePosition.z);
}

int UnkStruct_020346f0::IsInHomeArea(Vec3 *point) {
    Vec3 home = mHomePosition;
    s32 extent = GetHomeAreaExtent();
    if (point->x < home.x - extent || point->x > home.x + extent || point->z < home.z - extent ||
        point->z > home.z + extent) {
        return FALSE;
    }
    return TRUE;
}
