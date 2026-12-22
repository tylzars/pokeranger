#include "main/code_020426f4.h"
#include "main/code_02042a5c.h"
#include "main/code_02042ab4.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_0203ff9c.h"
#include "main/code_020b132c.h"

#pragma thumb on

// Shows one of two effects for a rate above or below 100 percent.
void UnkStruct_020346f0::func_020429b8(s32 b) {
    Unk0206a318C c;
    Unk0206a318C d;
    Vec3 e;
    Vec3 f;
    s32 g;
    if (mKind == 2 && func_02043364(b) != 0x12 && b != 0 && b != 0xb) {
        func_020b1468(&e, 0, func_02042ab4(), 0xb);
        f = *vfunc_76();
        g = func_02043270(b);
        if (g > 100) {
            func_0203ff9c(&c, this, 0x18a, &f, 0, &e, 0xffff);
        } else if (g < 100) {
            func_0203ff9c(&d, this, 0x18b, &f, 0, &e, 0xffff);
        }
    }
}

void UnkStruct_020346f0::func_020428ec() {
    Unk0206a318C b;
    Unk0206a318C c;
    Unk0206a318C d;
    Unk0206a318C e;
    Vec3 f;
    Vec3 g;
    Vec3 *h = vfunc_76();
    func_020b1468(&f, h->x, 0, vfunc_76()->z);
    func_0203ff9c(&b, this, 0x53, &f, 0, 0, 0xffff);
    h = vfunc_76();
    func_020b1468(&g, h->x, 0, vfunc_76()->z + 1);
    if (IsLargeSize()) {
        func_0203ff9c(&c, this, 0x5d, &g, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        func_0203ff9c(&d, this, 0x5b, &g, 0, 0, 0xffff);
    } else {
        func_0203ff9c(&e, this, 0x5c, &g, 0, 0, 0xffff);
    }
}

void UnkStruct_020346f0::func_02042818() {
    Unk0206a318C b;
    Unk0206a318C c;
    Unk0206a318C d;
    Unk0206a318C e;
    Unk0206a318C f;
    Unk0206a318C g;
    Vec3 h;
    Vec3 *i = vfunc_76();
    func_020b1468(&h, i->x, 0, vfunc_76()->z + 1);
    if (IsLargeSize()) {
        func_0203ff9c(&b, this, 0x60, &h, 0, 0, 0xffff);
        func_0203ff9c(&c, this, 0x63, &h, 0, 0, 0xffff);
    } else if (IsSmallSize()) {
        func_0203ff9c(&d, this, 0x5f, &h, 0, 0, 0xffff);
        func_0203ff9c(&e, this, 0x62, &h, 0, 0, 0xffff);
    } else {
        func_0203ff9c(&f, this, 0x5f, &h, 0, 0, 0xffff);
        func_0203ff9c(&g, this, 0x62, &h, 0, 0, 0xffff);
    }
}

void UnkStruct_020346f0::func_02042794() {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    s32 e;
    if (mUnk_67a == 0) {
        if (mUnk_626 != 0 && mUnk_65d != 0) {
            e = func_02042a5c();
        } else {
            e = func_02042ab4();
        }
        func_020b1468(&c, 0, e, 6);
        d = *vfunc_76();
        func_0203ff9c(&b, this, 0xbd, &d, 0, &c, 0xffff);
        mUnk_67a = 60;
    }
}

void UnkStruct_020346f0::func_02042744() {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    func_020b1468(&c, 0, func_02042ab4(), 5);
    d = *vfunc_76();
    func_0203ff9c(&b, this, 0x77, &d, 0, &c, 0xffff);
}

void UnkStruct_020346f0::func_020426f4() {
    Unk0206a318C b;
    Vec3 c;
    Vec3 d;
    func_020b1468(&c, 0, func_02042ab4(), 5);
    d = *vfunc_76();
    func_0203ff9c(&b, this, 0x79, &d, 0, &c, 0xffff);
}
