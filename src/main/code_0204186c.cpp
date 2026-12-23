#include "main/code_0204186c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_020418e0(int enable) {
    if (enable) {
        Vec3 *position = vfunc_76();
        Vec3 spawnPos;
        Vec3 offset;
        Unk0206a318C effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        func_020b1468(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 201, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), 201, (s32) this);
    }
}

void UnkStruct_020346f0::func_0204186c(int enable) {
    if (enable) {
        Vec3 *position = vfunc_76();
        Vec3 spawnPos;
        Vec3 offset;
        Unk0206a318C effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        func_020b1468(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 202, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), 202, (s32) this);
    }
}
