#include "main/code_0204186c.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void UnkStruct_020346f0::func_020418e0(int b) {
    if (b) {
        Vec3 *q = vfunc_76();
        Vec3 v;
        Vec3 w;
        Unk0206a318C t;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        func_020b1468(&w, 0, 0, 1);
        v.z = v.z + 0x200;
        func_0203ff9c(&t, this, 201, &v, 0, &w, 0xffff);
    } else {
        StopEffectByIdOwner((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), 201, (s32) this);
    }
}

void UnkStruct_020346f0::func_0204186c(int b) {
    if (b) {
        Vec3 *q = vfunc_76();
        Vec3 v;
        Vec3 w;
        Unk0206a318C t;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        func_020b1468(&w, 0, 0, 1);
        v.z = v.z + 0x200;
        func_0203ff9c(&t, this, 202, &v, 0, &w, 0xffff);
    } else {
        StopEffectByIdOwner((Unk020698d4 *) ((u8 *) mUnk_2f8 + 0x19b0), 202, (s32) this);
    }
}
