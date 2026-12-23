#include "main/code_02041a28.h"
#include "main/code_02047210.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void Pokemon::SetEffectd7(int enable) {
    if (enable) {
        Vec3 *position = vfunc_08();
        Vec3 spawnPos;
        Unk0206a318C effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 215, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mUnk_00->mEffectMgr, 215, (s32) this);
    }
}
