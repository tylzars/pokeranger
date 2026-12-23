#include "main/code_0204186c.h"
#include "main/code_02047210.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void Pokemon::SetEffectc9(int enable) {
    if (enable) {
        Vec3 *position = vfunc_08();
        Vec3 spawnPos;
        Vec3 offset;
        Unk0206a318C effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 201, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mUnk_00->mEffectMgr, 201, (s32) this);
    }
}

void Pokemon::SetEffectca(int enable) {
    if (enable) {
        Vec3 *position = vfunc_08();
        Vec3 spawnPos;
        Vec3 offset;
        Unk0206a318C effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        SetVec(&offset, 0, 0, 1);
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 202, &spawnPos, 0, &offset, 0xffff);
    } else {
        StopEffectByIdOwner(&mUnk_00->mEffectMgr, 202, (s32) this);
    }
}
