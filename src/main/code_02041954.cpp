#include "main/code_02041954.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041954(Vec3 *position) {
    Vec3 offset;
    Unk0206a318C effect;
    func_020b1468(&offset, 0, 0, 1);
    SpawnPlainEffect(&effect, this, 0x152, position, 0, &offset, 0xffff);
}
