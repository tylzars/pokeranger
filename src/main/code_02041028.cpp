#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_020b132c.h"

Vec3 Pokemon::GetFacingPointPosition(int facing) {
    Vec3 position;
    Vec3 offset;
    Vec3 offsetCopy;

    position = *GetPosition();
    offset = GetFacingPointOffset(facing);
    offsetCopy = offset;
    AddToVec(&position, offsetCopy);
    return position;
}
