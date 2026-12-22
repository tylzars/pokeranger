#include "main/code_02041d88.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fdf4.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02042d84.h"
#include "main/code_0206b98c.h"

#pragma thumb on

void UnkStruct_020346f0::func_02041ee4(int b) {
    if (func_02042e0c() != 0) {
        func_0206bae8(&mUnk_2f8->mUnk_19b0, 0xc1, this, b);
    } else if (func_02042e24() != 0) {
        func_0206bae8(&mUnk_2f8->mUnk_19b0, 0xbf, this, b);
    } else {
        func_0206bae8(&mUnk_2f8->mUnk_19b0, 0xc0, this, b);
    }
}

void UnkStruct_020346f0::func_02041e98() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 v;
    Unk0206a318C o;
    func_020b1468(&v, p->x, 0, q->z);
    func_0203ff9c(&o, this, 0x21, &v, 0, 0, 0xffff);
}

void UnkStruct_020346f0::func_02041e34(Unk0206a318C *b) {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 v;
    Vec3 w;
    Unk0206a318C o;
    func_020b1468(&v, p->x, 0, q->z);
    func_020b1468(&w, 0, 0, 1);
    func_0203ff9c(&o, this, 0xc3, &v, 0, &w, 0xffff);
    b->mUnk_00 = o.mUnk_00;
    b->mUnk_04 = o.mUnk_04;
}

void UnkStruct_020346f0::func_02041de0() {
    if (func_0203fdf4() == 0) {
        Vec3 v;
        Unk0206a318C o;
        v = GetFacingPointPosition(GetFacing());
        func_0203ff9c(&o, this, mUnk_4b8->mUnk_28->mUnk_00, &v, 0, 0, 0xffff);
    }
}

void UnkStruct_020346f0::func_02041d88() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 *r = vfunc_76();
    Vec3 v;
    Unk0206a318C o;
    func_020b1468(&v, p->x, q->y, r->z + 1);
    func_0203ff9c(&o, this, 0x68, &v, 0, 0, 0xffff);
}
