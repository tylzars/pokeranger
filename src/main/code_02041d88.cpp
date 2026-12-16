#include "main/code_02041d88.h"
#include "main/unk_types.h"
#include "main/code_0203f27c.h"
#include "main/code_0203fdf4.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02041028.h"
#include "main/code_020415d8.h"
#include "main/code_02042d84.h"
#include "main/code_0206bae8.h"

#pragma thumb on

void func_02041d88(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 *r = a->vfunc_76();
    Vec3 v;
    Unk0206a318C o;
    func_020b1468(&v, p->x, q->y, r->z + 1);
    func_0203ff9c(&o, a, 0x68, &v, 0, 0, 0xffff);
}

void func_02041de0(UnkStruct_020346f0 *a) {
    if (func_0203fdf4(a) == 0) {
        Vec3 v;
        Unk0206a318C o;
        v = func_02041028(a, func_020415d8(a));
        func_0203ff9c(&o, a, a->mUnk_4b8->mUnk_28->mUnk_00, &v, 0, 0, 0xffff);
    }
}

void func_02041e34(UnkStruct_020346f0 *a, Unk0206a318C *b) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 v;
    Vec3 w;
    Unk0206a318C o;
    func_020b1468(&v, p->x, 0, q->z);
    func_020b1468(&w, 0, 0, 1);
    func_0203ff9c(&o, a, 0xc3, &v, 0, &w, 0xffff);
    b->mUnk_00 = o.mUnk_00;
    b->mUnk_04 = o.mUnk_04;
}

void func_02041e98(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 v;
    Unk0206a318C o;
    func_020b1468(&v, p->x, 0, q->z);
    func_0203ff9c(&o, a, 0x21, &v, 0, 0, 0xffff);
}

void func_02041ee4(UnkStruct_020346f0 *a, int b) {
    if (func_02042e0c(a) != 0) {
        func_0206bae8(&a->mUnk_2f8->mUnk_19b0, 0xc1, a, b);
    } else if (func_02042e24(a) != 0) {
        func_0206bae8(&a->mUnk_2f8->mUnk_19b0, 0xbf, a, b);
    } else {
        func_0206bae8(&a->mUnk_2f8->mUnk_19b0, 0xc0, a, b);
    }
}
