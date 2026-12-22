#include "main/code_0204204c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02007bc4.h"
#include "main/code_02058084.h"

#pragma thumb on

void UnkStruct_020346f0::func_020423e4() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    Unk0206a318C o3;
    func_020b1468(&v, p->x, 0, q->z + 3);
    if (func_02042e0c() != 0) {
        func_0203ff9c(&o1, this, 0x5a, &v, 0, 0, 0xffff);
    } else if (func_02042e24() != 0) {
        func_0203ff9c(&o2, this, 0x59, &v, 0, 0, 0xffff);
    } else {
        func_0203ff9c(&o3, this, 0x59, &v, 0, 0, 0xffff);
    }
}

Unk0204204cA UnkStruct_020346f0::func_02042244(int b) {
    Unk0204204cA r;
    Vec3 e;
    Vec3 p;
    Vec3 *t;
    func_020b1468(&e, 0, mUnk_3ac, 1);
    t = vfunc_76();
    p.x = t->x;
    p.y = t->y;
    p.z = t->z;
    r.mUnk_00 = 0;
    r.mUnk_04 = 0;
    if (func_02042e0c() != 0) {
        if (b == 0) {
            Unk0206a318C o1;
            func_0203ff9c(&o1, this, 0xf7, &p, 0, &e, 0xffff);
            r.mUnk_00 = o1.mUnk_00;
            r.mUnk_04 = o1.mUnk_04;
        } else if (b == 1) {
            Unk0206a318C o2;
            func_0203ff9c(&o2, this, 0xf8, &p, 0, &e, 0xffff);
            r.mUnk_00 = o2.mUnk_00;
            r.mUnk_04 = o2.mUnk_04;
        } else {
            Unk0206a318C o3;
            func_0203ff9c(&o3, this, 0xf9, &p, 0, &e, 0xffff);
            r.mUnk_00 = o3.mUnk_00;
            r.mUnk_04 = o3.mUnk_04;
        }
    } else if (func_02042e24() != 0) {
        if (b == 0) {
            Unk0206a318C o4;
            func_0203ff9c(&o4, this, 0xf1, &p, 0, &e, 0xffff);
            r.mUnk_00 = o4.mUnk_00;
            r.mUnk_04 = o4.mUnk_04;
        } else if (b == 1) {
            Unk0206a318C o5;
            func_0203ff9c(&o5, this, 0xf2, &p, 0, &e, 0xffff);
            r.mUnk_00 = o5.mUnk_00;
            r.mUnk_04 = o5.mUnk_04;
        } else {
            Unk0206a318C o6;
            func_0203ff9c(&o6, this, 0xf3, &p, 0, &e, 0xffff);
            r.mUnk_00 = o6.mUnk_00;
            r.mUnk_04 = o6.mUnk_04;
        }
    } else {
        if (b == 0) {
            Unk0206a318C o7;
            func_0203ff9c(&o7, this, 0xf4, &p, 0, &e, 0xffff);
            r.mUnk_00 = o7.mUnk_00;
            r.mUnk_04 = o7.mUnk_04;
        } else if (b == 1) {
            Unk0206a318C o8;
            func_0203ff9c(&o8, this, 0xf5, &p, 0, &e, 0xffff);
            r.mUnk_00 = o8.mUnk_00;
            r.mUnk_04 = o8.mUnk_04;
        } else {
            Unk0206a318C o9;
            func_0203ff9c(&o9, this, 0xf6, &p, 0, &e, 0xffff);
            r.mUnk_00 = o9.mUnk_00;
            r.mUnk_04 = o9.mUnk_04;
        }
    }
    return r;
}

void UnkStruct_020346f0::func_020421ec() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 *s = vfunc_76();
    Vec3 v;
    Unk0206a318C o;
    func_020b1468(&v, p->x, q->y, s->z + 2);
    func_0203ff9c(&o, this, 0x9b, &v, 0, 0, 0xffff);
}

void UnkStruct_020346f0::func_02042184() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    func_020b1468(&v, p->x, 0, q->z + 0x1000);
    func_0203ff9c(&o1, this, 0x6f, &v, 0, 0, 0xffff);
    func_0203ff9c(&o2, this, 0x9a, &v, 0, 0, 0xffff);
}

void UnkStruct_020346f0::func_02042134(Vec3 *b) {
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    func_020b1468(&v, b->x, b->y, b->z + 0x1000);
    func_0203ff9c(&o1, this, 0x6f, &v, 0, 0, 0xffff);
    func_0203ff9c(&o2, this, 0x9a, &v, 0, 0, 0xffff);
}

void UnkStruct_020346f0::func_0204204c() {
    Vec3 *p = vfunc_76();
    Vec3 *q = vfunc_76();
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    Unk0206a318C o3;
    func_020b1468(&v, p->x, 0, q->z + 0x200);
    u32 r = func_020583fc(&mUnk_2fc, vfunc_76());
    switch (r) {
        case 8:
        case 0x10:
            func_0203ff9c(&o1, this, 0x6e, &v, 0, 0, 0xffff);
            break;
        case 2:
        case 0x80:
        case 0x100:
        case 0x200000:
            func_0203ff9c(&o2, this, 0x6b, &v, 0, 0, 0xffff);
            break;
        case 0x200:
        case 0x100000:
            func_0203ff9c(&o3, this, 0x9c, &v, 0, 0, 0xffff);
            break;
    }
}
