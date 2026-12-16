#include "main/code_02041bf4.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_0206bd20.h"
#include "main/code_020b132c.h"

#pragma thumb on

void func_02041bf4(UnkStruct_020346f0 *a, int b) {
    if (b) {
        Vec3 *q = a->vfunc_76();
        Vec3 v;
        Vec3 w;
        v.x = q->x;
        v.y = q->y;
        v.z = q->z;
        func_020b1468(&w, 0, 0, 1);
        if (func_02042e0c(a)) {
            Unk0206a318C t;
            func_0203ff9c(&t, a, 0x150, &v, 0, &w, 0xffff);
        } else if (func_02042e24(a)) {
            Unk0206a318C t;
            func_0203ff9c(&t, a, 0x14e, &v, 0, &w, 0xffff);
        } else {
            Unk0206a318C t;
            func_0203ff9c(&t, a, 0x14f, &v, 0, &w, 0xffff);
        }
    } else if (func_02042e0c(a)) {
        func_0206bd20((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 0x150, (s32) a);
    } else if (func_02042e24(a)) {
        func_0206bd20((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 0x14e, (s32) a);
    } else {
        func_0206bd20((Unk020698d4 *) ((u8 *) a->mUnk_2f8 + 0x19b0), 0x14f, (s32) a);
    }
}
