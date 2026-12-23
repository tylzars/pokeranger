#include "main/code_02041bf4.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041bf4(int b) {
    if (b) {
        Vec3 *q = vfunc_76();
        Vec3 v;
        Vec3 w;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        func_020b1468(&w, 0, 0, 1);
        if (IsLargeSize()) {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x150, &v, 0, &w, 0xffff);
        } else if (IsSmallSize()) {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x14e, &v, 0, &w, 0xffff);
        } else {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x14f, &v, 0, &w, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectByIdOwner(&mUnk_2f8->mUnk_19b0, 0x150, (s32) this);
    } else if (IsSmallSize()) {
        StopEffectByIdOwner(&mUnk_2f8->mUnk_19b0, 0x14e, (s32) this);
    } else {
        StopEffectByIdOwner(&mUnk_2f8->mUnk_19b0, 0x14f, (s32) this);
    }
}
