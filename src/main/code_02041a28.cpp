#include "main/code_02041a28.h"
#include "main/code_02047210.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void Pokemon::SetEffectd7(BOOL enable) {
    if (enable) {
        Vec3 *position = GetPosition();
        Vec3 spawnPos;
        EffectHandle effect;
        spawnPos.x = position->x;
        spawnPos.y = position->y;
        spawnPos.z = position->z;
        spawnPos.z = spawnPos.z + 0x200;
        SpawnPlainEffect(&effect, this, 215, &spawnPos, 0, 0, 0xffff);
    } else {
        StopEffectByIdOwner(&mAccessMap->mEffectMgr, 215, this);
    }
}
