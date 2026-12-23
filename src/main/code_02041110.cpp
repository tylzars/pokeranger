#include "main/code_02041110.h"
#include "main/code_0204307c.h"
#include "main/code_0204124c.h"

#pragma thumb on

s32 Pokemon::GetPointDistance(Vec3 *point) {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    return ComputeLength2D(forX->x - point->x, forZ->z - point->z);
}

s32 Pokemon::GetHomeDistance() {
    Vec3 *forX = GetPosition();
    Vec3 *forZ = GetPosition();
    return ComputeLength2D(forX->x - mHomePosition.x, forZ->z - mHomePosition.z);
}

BOOL Pokemon::IsInHomeArea(Vec3 *point) {
    Vec3 home = mHomePosition;
    s32 extent = GetHomeAreaExtent();
    if (point->x < home.x - extent || point->x > home.x + extent || point->z < home.z - extent ||
        point->z > home.z + extent) {
        return FALSE;
    }
    return TRUE;
}
