#include "main/code_020425e0.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02042654() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    func_020b1468(&offset, 0, GetEffectHeight(), 7);
    position = *vfunc_76();
    SpawnPlainEffect(&effect, this, 0x78, &position, 0, &offset, 0xffff);
}

void UnkStruct_020346f0::func_020425e0() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    s32 height;
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        height = GetSizeClassExtent();
    } else {
        height = GetEffectHeight();
    }
    func_020b1468(&offset, 0, height, 4);
    position = *vfunc_76();
    SpawnPlainEffect(&effect, this, 0x7a, &position, 0, &offset, 0xffff);
}
