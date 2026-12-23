#include "main/code_02042518.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"

#pragma thumb on

void UnkStruct_020346f0::SpawnTimeLimitEffect() {
    Vec3 offset;
    Vec3 position;
    Unk0206a318C handle;
    Vec3 *source;
    s32 height;
    if (mUnk_626 != 0 && mUnk_65d != 0) {
        height = GetSizeClassExtent();
    } else {
        height = GetEffectHeight();
    }
    func_020b1468(&offset, 0, height, 4);
    source = vfunc_76();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    SpawnPlainEffect(&handle, this, 0x111, &position, NULL, &offset, 0xffff);
}

void UnkStruct_020346f0::SpawnSlowedEffect() {
    Vec3 offset;
    Vec3 position;
    Unk0206a318C handle;
    Vec3 *source;
    func_020b1468(&offset, 0, GetEffectHeight(), 8);
    source = vfunc_76();
    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    SpawnPlainEffect(&handle, this, 0x7d, &position, NULL, &offset, 0xffff);
}
