#include "main/code_02041028.h"
#include "main/code_02041078.h"
#include "main/code_020b132c.h"

Vec3 UnkStruct_020346f0::GetFacingPointPosition(int facing) {
    Vec3 position;
    Vec3 offset;
    Vec3 offsetCopy;

    position = *vfunc_76();
    offset = GetFacingPointOffset(facing);
    offsetCopy = offset;
    func_020b1434(&position, &offsetCopy);
    return position;
}
