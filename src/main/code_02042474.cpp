#include "main/code_02042474.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02042474() {
    Vec3 *posX = vfunc_76();
    Vec3 *posY = vfunc_76();
    Vec3 *posZ = vfunc_76();
    Vec3 spawnPos;
    Unk0206a318C effectLarge;
    Unk0206a318C effectSmall;
    Unk0206a318C effectMid;
    func_020b1468(&spawnPos, posX->x, posY->y, posZ->z + 0x400);
    if (IsLargeSize() != 0) {
        SpawnPlainEffect(&effectLarge, this, 0xfd, &spawnPos, 0, 0, 0xffff);
    } else if (IsSmallSize() != 0) {
        SpawnPlainEffect(&effectSmall, this, 0xfb, &spawnPos, 0, 0, 0xffff);
    } else {
        SpawnPlainEffect(&effectMid, this, 0xfc, &spawnPos, 0, 0, 0xffff);
    }
}
