#include "Pokemon/home_distance.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/rest_time_and_home_extent.h"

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
