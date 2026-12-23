#include "main/code_02041a04.h"
#include "main/code_0203ff9c.h"

#pragma thumb on

void UnkStruct_020346f0::SpawnEffectd7At(Vec3 *position) {
    Unk0206a318C effect;
    SpawnPlainEffect(&effect, this, 0xd7, position, 0, 0, 0xffff);
}
