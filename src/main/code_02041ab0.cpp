#include "main/code_02041ab0.h"
#include "main/code_02047210.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::SetEffecte0(int enable) {
    if (enable) {
        Vec3 *position = vfunc_76();
        Vec3 spawnPos;
        Unk0206a318C effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 224, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mUnk_2f8->mUnk_19b0, 224, (s32) this);
    }
}
