#include "main/code_02041ce8.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::SpawnCondition2Effect() {
    Vec3 offset;
    Vec3 position;
    Unk0206a318C largeHandle;
    Unk0206a318C smallHandle;
    Unk0206a318C middleHandle;
    SetVec(&offset, 0, 0, 8);
    position = *vfunc_76();
    if (IsLargeSize() != 0) {
        SpawnPlainEffect(&largeHandle, this, 0x138, &position, 0, &offset, 0xffff);
    } else if (IsSmallSize() != 0) {
        SpawnPlainEffect(&smallHandle, this, 0x136, &position, 0, &offset, 0xffff);
    } else {
        SpawnPlainEffect(&middleHandle, this, 0x137, &position, 0, &offset, 0xffff);
    }
}
