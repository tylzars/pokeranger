#include "main/code_02041b14.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206be70.h"

#pragma thumb on

void func_02041b14(UnkStruct_020346f0 *a, int b) {
    if (b) {
        Vec3 *q = a->vfunc_80();
        Vec3 v;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        if (func_02042e0c(a)) {
            Unk0206a318C t;
            func_0203ff9c(&t, a, 0x15a, &v, 0, 0, 0xffff);
        } else if (func_02042e24(a)) {
            Unk0206a318C t;
            func_0203ff9c(&t, a, 0x158, &v, 0, 0, 0xffff);
        } else {
            Unk0206a318C t;
            func_0203ff9c(&t, a, 0x159, &v, 0, 0, 0xffff);
        }
    } else if (func_02042e0c(a)) {
        func_0206bed8((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 0x15a, (s32) a);
    } else if (func_02042e24(a)) {
        func_0206bed8((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 0x158, (s32) a);
    } else {
        func_0206bed8((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 0x159, (s32) a);
    }
}
