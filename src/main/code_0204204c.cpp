#include "main/code_0204204c.h"
#include "main/code_0203ff9c.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02007bc4.h"
#include "main/code_02058084.h"

#pragma thumb on

void func_0204204c(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    Unk0206a318C o3;
    func_020b1468(&v, p->x, 0, q->z + 0x200);
    u32 r = func_020583fc(&a->mUnk_2fc, a->vfunc_76());
    switch (r) {
        case 8:
        case 0x10:
            func_0203ff9c(&o1, a, 0x6e, &v, 0, 0, 0xffff);
            break;
        case 2:
        case 0x80:
        case 0x100:
        case 0x200000:
            func_0203ff9c(&o2, a, 0x6b, &v, 0, 0, 0xffff);
            break;
        case 0x200:
        case 0x100000:
            func_0203ff9c(&o3, a, 0x9c, &v, 0, 0, 0xffff);
            break;
    }
}

void func_02042134(UnkStruct_020346f0 *a, Vec3 *b) {
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    func_020b1468(&v, b->x, b->y, b->z + 0x1000);
    func_0203ff9c(&o1, a, 0x6f, &v, 0, 0, 0xffff);
    func_0203ff9c(&o2, a, 0x9a, &v, 0, 0, 0xffff);
}

void func_02042184(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    func_020b1468(&v, p->x, 0, q->z + 0x1000);
    func_0203ff9c(&o1, a, 0x6f, &v, 0, 0, 0xffff);
    func_0203ff9c(&o2, a, 0x9a, &v, 0, 0, 0xffff);
}

void func_020421ec(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 *s = a->vfunc_76();
    Vec3 v;
    Unk0206a318C o;
    func_020b1468(&v, p->x, q->y, s->z + 2);
    func_0203ff9c(&o, a, 0x9b, &v, 0, 0, 0xffff);
}

// non-matching: size, frame: sub sp #120 vs #112; the two zero stores go to sp+12 and sp+16 vs [r5, #0] and [r5, #4];
// each branch ends with an ldr/str pair through sp+12 and sp+16 vs through [r5]; 8 bytes larger; 93 words differ
// (first +0x2)
Unk020655e0C func_02042244(UnkStruct_020346f0 *a, int b) {
    Unk020655e0C r;
    Vec3 e;
    Vec3 p;
    Vec3 *t;
    func_020b1468(&e, 0, a->mUnk_3ac, 1);
    t = a->vfunc_76();
    p.x = t->x;
    p.y = t->y;
    p.z = t->z;
    r.mUnk_00 = 0;
    r.mUnk_04 = 0;
    if (func_02042e0c(a) != 0) {
        if (b == 0) {
            Unk0206a318C o1;
            func_0203ff9c(&o1, a, 0xf7, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o1.mUnk_00;
            r.mUnk_04 = o1.mUnk_04;
        } else if (b == 1) {
            Unk0206a318C o2;
            func_0203ff9c(&o2, a, 0xf8, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o2.mUnk_00;
            r.mUnk_04 = o2.mUnk_04;
        } else {
            Unk0206a318C o3;
            func_0203ff9c(&o3, a, 0xf9, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o3.mUnk_00;
            r.mUnk_04 = o3.mUnk_04;
        }
    } else if (func_02042e24(a) != 0) {
        if (b == 0) {
            Unk0206a318C o4;
            func_0203ff9c(&o4, a, 0xf1, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o4.mUnk_00;
            r.mUnk_04 = o4.mUnk_04;
        } else if (b == 1) {
            Unk0206a318C o5;
            func_0203ff9c(&o5, a, 0xf2, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o5.mUnk_00;
            r.mUnk_04 = o5.mUnk_04;
        } else {
            Unk0206a318C o6;
            func_0203ff9c(&o6, a, 0xf3, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o6.mUnk_00;
            r.mUnk_04 = o6.mUnk_04;
        }
    } else {
        if (b == 0) {
            Unk0206a318C o7;
            func_0203ff9c(&o7, a, 0xf4, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o7.mUnk_00;
            r.mUnk_04 = o7.mUnk_04;
        } else if (b == 1) {
            Unk0206a318C o8;
            func_0203ff9c(&o8, a, 0xf5, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o8.mUnk_00;
            r.mUnk_04 = o8.mUnk_04;
        } else {
            Unk0206a318C o9;
            func_0203ff9c(&o9, a, 0xf6, &p, 0, &e, 0xffff);
            r.mUnk_00 = (Unk020655e0B *) o9.mUnk_00;
            r.mUnk_04 = o9.mUnk_04;
        }
    }
    return r;
}

void func_020423e4(UnkStruct_020346f0 *a) {
    Vec3 *p = a->vfunc_76();
    Vec3 *q = a->vfunc_76();
    Vec3 v;
    Unk0206a318C o1;
    Unk0206a318C o2;
    Unk0206a318C o3;
    func_020b1468(&v, p->x, 0, q->z + 3);
    if (func_02042e0c(a) != 0) {
        func_0203ff9c(&o1, a, 0x5a, &v, 0, 0, 0xffff);
    } else if (func_02042e24(a) != 0) {
        func_0203ff9c(&o2, a, 0x59, &v, 0, 0, 0xffff);
    } else {
        func_0203ff9c(&o3, a, 0x59, &v, 0, 0, 0xffff);
    }
}
