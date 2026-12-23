#include "Pokemon/target_distance.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"

#pragma thumb on

s32 Pokemon::GetTargetDistance() {
    Vec3 *positionForX = GetPosition();
    Vec3 *positionForZ = GetPosition();
    return ComputeLength2D(positionForX->x - mTarget.x, positionForZ->z - mTarget.z);
}
