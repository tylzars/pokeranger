#include "Pokemon/facing_point_position.h"
#include "Pokemon/facing_point_offset.h"
#include "Math/vector_arithmetic.h"

Vec3 Pokemon::GetFacingPointPosition(s32 facing) {
    Vec3 position;
    Vec3 offset;
    Vec3 offsetCopy;

    position = *GetPosition();
    offset = GetFacingPointOffset(facing);
    offsetCopy = offset;
    AddToVec(&position, offsetCopy);
    return position;
}
