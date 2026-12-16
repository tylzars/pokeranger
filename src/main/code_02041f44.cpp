#include "main/code_02041f44.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206b4ac.h"

#pragma thumb on

void func_02041f44(UnkStruct_020346f0 *a, int b) {
    if (b) {
        Vec3 c;
        Unk0206a318C d;
        Unk0206a318C e;
        Unk0206a318C f;
        Vec3 *p = a->vfunc_76();
        Vec3 *q = a->vfunc_76();
        func_020b1468(&c, p->x, 0, q->z);
        if (func_02042e0c(a) != 0) {
            if (func_0206efd8((Unk020655e0C *) &a->mUnk_55c) == 0) {
                func_0203ff9c(&d, a, 0xc1, &c, 0, 0, 0xffff);
                a->mUnk_55c = d;
            }
        } else if (func_02042e24(a) != 0) {
            if (func_0206efd8((Unk020655e0C *) &a->mUnk_55c) == 0) {
                func_0203ff9c(&e, a, 0xbf, &c, 0, 0, 0xffff);
                a->mUnk_55c = e;
            }
        } else if (func_0206efd8((Unk020655e0C *) &a->mUnk_55c) == 0) {
            func_0203ff9c(&f, a, 0xc0, &c, 0, 0, 0xffff);
            a->mUnk_55c = f;
        }
    } else if (func_0206efd8((Unk020655e0C *) &a->mUnk_55c) != 0) {
        func_0206b4ac((Unk0206b4ac *) ((u8 *) a->mUnk_2f8 + 0x19b0), (Unk0206b4acB *) &a->mUnk_55c);
    }
}
