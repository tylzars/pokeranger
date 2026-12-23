#include "main/code_020426a4.h"
#include "main/code_02042ab4.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_020426a4() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    func_020b1468(&offset, 0, GetEffectHeight(), 10);
    position = *vfunc_76();
    SpawnPlainEffect(&effect, this, 0x7f, &position, 0, &offset, 0xffff);
}
