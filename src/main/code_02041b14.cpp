#include "main/code_02041b14.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_0206be70.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041b14(int b) {
    if (b) {
        Vec3 *q = vfunc_80();
        Vec3 v;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        if (IsLargeSize()) {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x15a, &v, 0, 0, 0xffff);
        } else if (IsSmallSize()) {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x158, &v, 0, 0, 0xffff);
        } else {
            Unk0206a318C t;
            func_0203ff9c(&t, this, 0x159, &v, 0, 0, 0xffff);
        }
    } else if (IsLargeSize()) {
        StopEffectFamilyByOwner(&mUnk_2f8->mUnk_19b0, 0x15a, (s32) this);
    } else if (IsSmallSize()) {
        StopEffectFamilyByOwner(&mUnk_2f8->mUnk_19b0, 0x158, (s32) this);
    } else {
        StopEffectFamilyByOwner(&mUnk_2f8->mUnk_19b0, 0x159, (s32) this);
    }
}
