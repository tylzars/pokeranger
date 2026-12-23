#include "main/code_020425e0.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void Pokemon::func_02042654() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    SetVec(&offset, 0, GetEffectHeight(), 7);
    position = *vfunc_08();
    SpawnPlainEffect(&effect, this, 0x78, &position, 0, &offset, 0xffff);
}

void Pokemon::func_020425e0() {
    Unk0206a318C effect;
    Vec3 offset;
    Vec3 position;
    s32 height;
    if (mUnk_626 != 0 && mHidden != 0) {
        height = GetSizeClassExtent();
    } else {
        height = GetEffectHeight();
    }
    SetVec(&offset, 0, height, 4);
    position = *vfunc_08();
    SpawnPlainEffect(&effect, this, 0x7a, &position, 0, &offset, 0xffff);
}
