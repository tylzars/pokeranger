#include "main/code_02041f44.h"
#include "main/code_02042d84.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"
#include "main/code_0206efd8.h"
#include "main/code_0206b4ac.h"

#pragma thumb on

// Turns the effect on the ground under the object on or off.
void UnkStruct_020346f0::func_02041f44(int b) {
    if (b) {
        Vec3 c;
        Unk0206a318C d;
        Unk0206a318C e;
        Unk0206a318C f;
        Vec3 *p = vfunc_76();
        Vec3 *q = vfunc_76();
        func_020b1468(&c, p->x, 0, q->z);
        if (IsLargeSize() != 0) {
            if (func_0206efd8(&mUnk_55c) == 0) {
                func_0203ff9c(&d, this, 0xc1, &c, 0, 0, 0xffff);
                mUnk_55c = d;
            }
        } else if (IsSmallSize() != 0) {
            if (func_0206efd8(&mUnk_55c) == 0) {
                func_0203ff9c(&e, this, 0xbf, &c, 0, 0, 0xffff);
                mUnk_55c = e;
            }
        } else if (func_0206efd8(&mUnk_55c) == 0) {
            func_0203ff9c(&f, this, 0xc0, &c, 0, 0, 0xffff);
            mUnk_55c = f;
        }
    } else if (func_0206efd8(&mUnk_55c) != 0) {
        func_0206b4ac((Unk0206b4ac *) ((u8 *) mUnk_2f8 + 0x19b0), (Unk0206b4acB *) &mUnk_55c);
    }
}
