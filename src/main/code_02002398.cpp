#include "main/code_02002398.h"
#include "main/code_02004000.h"
#include "main/code_02004768.h"
#include "main/code_020075cc.h"
#include "main/code_020b132c.h"
#include "main/code_01ff8000.h"
#include "main/code_02001afc.h"
#include "main/code_020b62ac.h"
#include "main/code_020b5f7c.h"
#include "main/code_020b63a0.h"
#include "main/code_0206549c.h"

#pragma thumb on

void func_020026c0(UnkStruct_02003b30 *a, s32 b) {
    Unk02003260A *p = a->mUnk_1c;
    while (p != 0) {
        if (b != 0) {
            p->mUnk_418 &= 0xfffffc1f;
            p->mUnk_418 |= 0x100;
        } else {
            p->mUnk_418 &= 0xfffffeff;
        }
        p = p->mUnk_37c;
    }
}

void func_0200267c(UnkStruct_02003b30 *a) {
    Unk02003260A *p = a->mUnk_1c;
    while (p != 0) {
        p->mUnk_418 &= ~0x20;
        p->mUnk_418 &= ~0x40;
        p->mUnk_418 &= ~0x80;
        p->mUnk_418 &= 0xfffffeff;
        p = p->mUnk_37c;
    }
}

void func_020025a0(UnkStruct_02003b30 *a) {
    s32 i;
    u16 *q;
    s32 j;
    u16 c;
    u16 d;
    a->mUnk_2c = 0x600;
    for (i = 0; i < 5; i++) {
        if (a->mUnk_30[i].mUnk_0c == 0) {
            if (data_020dc6ac[i].mUnk_00 == a->mUnk_30[i].mUnk_04) {
                func_020075cc(&a->mUnk_30[i], data_020dc6ac[i].mUnk_02, 30, data_020dc6ac[i].mUnk_04);
            } else {
                func_020075cc(&a->mUnk_30[i], data_020dc6ac[i].mUnk_00, 30, data_020dc6ac[i].mUnk_04);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        c = a->mUnk_30[i].mUnk_00;
        func_01ff90a0(&a->mUnk_30[i]);
        d = a->mUnk_30[i].mUnk_00;
        if (func_020b63a0(&a->mUnk_94[i]) == 0) {
            func_020b62ac((Unk020b62ac *) &a->mUnk_94[i], 0, 128);
        }
        if (func_020b63a0(&a->mUnk_94[i]) != 0 && c != d) {
            q = a->mUnk_d0[i];
            for (j = 0; j < 64; j++) {
                *q++ = d;
            }
            DC_FlushRange(a->mUnk_d0[i], 128);
            func_020b5f7c((Unk020b60f8 *) &a->mUnk_94[i], (s32) a->mUnk_d0[i], 128);
        }
    }
}

void UnkStruct_0200568c::func_v2(UnkStruct_02064f60 *a) {}

s32 *UnkStruct_0200568c::func_02002590() {
    return &mUnk_39c;
}

s32 *UnkStruct_0200568c::func_02002584() {
    return &mUnk_3b4;
}

s32 UnkStruct_0200568c::func_02002550() {
    return (s32) (((s64) mUnk_3e8 * (s64) mUnk_3e4 + 0x800) >> 12);
}

Vec3 *UnkStruct_0200568c::func_02002544() {
    return &mUnk_384;
}

s32 func_0200253c() {
    return 0x1000;
}

s32 func_02002538() {
    return 1;
}

void UnkStruct_02046e18::func_v5() {}

s32 UnkStruct_02046e18::func_v4(s32 a, s32 b) {
    return 0;
}

s32 UnkStruct_02005c68::func_v3() {
    return mUnk_28;
}

void UnkStruct_02005c68::func_v2(s32 a) {
    mUnk_28 = a;
}

s32 UnkStruct_0200568c::func_02002524() {
    return 0;
}

Vec3 UnkStruct_0200568c::func_02002504(s32 a) {
    Vec3 v;
    func_020b1468(&v, 0, 0, 0);
    return v;
}

void UnkStruct_0200568c::func_020024f8(s32 a) {
    mUnk_41e = a;
}

s32 UnkStruct_0200568c::func_020024ec() {
    return mUnk_41e;
}

void UnkStruct_0200568c::func_020024e8() {}

void UnkStruct_0200568c::func_020024e4() {}

void UnkStruct_0200568c::func_020024e0(s32 a) {}

s32 UnkStruct_0200568c::func_020024dc() {
    return 1;
}

s32 UnkStruct_0200568c::func_020024d8() {
    return 0;
}

s32 UnkStruct_0200568c::func_020024d4() {
    return 0;
}

s32 UnkStruct_0200568c::func_020024d0(s32 a) {
    return 0;
}

s32 UnkStruct_0200568c::func_020024cc() {
    return 0;
}

s32 UnkStruct_0200568c::func_020024c8() {
    return 0;
}

s32 UnkStruct_0200568c::func_020024c4(s32 a) {
    return 0;
}

s32 UnkStruct_0200568c::func_020024c0() {
    return 0;
}

s32 UnkStruct_0200568c::func_020024bc() {
    return 0;
}

s32 UnkStruct_0200568c::func_020024b8(s32 a, s32 b) {
    return 0;
}

s32 UnkStruct_0200568c::func_020024b4(s32 a) {
    return 0;
}

void UnkStruct_0200568c::func_020024b0() {}

void UnkStruct_0200568c::func_020024ac(Unk0206549c *a) {}

s32 UnkStruct_0200568c::func_020024a0() {
    return mUnk_3cc;
}

void UnkStruct_0200568c::func_02002494(s32 a) {
    mUnk_3cc = a;
}

void UnkStruct_0200568c::func_02002474(Vec3 *a) {
    mUnk_384.x = a->x;
    mUnk_384.y = a->y;
    mUnk_384.z = a->z;
}

void UnkStruct_0200568c::func_02002458(s32 a, s32 b, s32 c) {
    mUnk_384.x = a;
    mUnk_384.y = b;
    mUnk_384.z = c;
}

Vec3 UnkStruct_0200568c::func_02002434() {
    Vec3 v;
    func_020b1468(&v, 0, 0x4000, 0);
    return v;
}

void UnkStruct_0200568c::func_02002430() {}

void UnkStruct_0200568c::func_0200242c() {}

void UnkStruct_0200568c::func_02002428() {}

void UnkStruct_0200568c::func_02002424() {}

void UnkStruct_0200568c::func_02002420(s32 a, s32 b, s32 c) {}

void UnkStruct_0200568c::func_0200241c(s32 a, s32 b) {}

s32 UnkStruct_0200568c::func_02002418(s32 a, s32 b, s32 c) {
    return 0;
}

void UnkStruct_0200568c::func_02002414(s32 a, s32 b, s32 c) {}

s32 UnkStruct_0200568c::func_02002410() {
    return 0;
}

s32 UnkStruct_0200568c::func_0200240c() {
    return 0;
}

s32 UnkStruct_0200568c::func_02002408() {
    return 0;
}

void UnkStruct_0200568c::func_02002404() {}

void UnkStruct_0200568c::func_02002400() {}

Unk02005450B **UnkStruct_0200568c::func_020023fc() {
    return 0;
}

s32 UnkStruct_0200568c::func_020023f8(s32 a, s32 b, s32 c) {
    return 0;
}

void UnkStruct_0200568c::func_020023f4() {}

void UnkStruct_0200568c::func_020023c8(s32 a) {
    if (a != 0) {
        mUnk_418 |= 0x800;
    } else {
        mUnk_418 &= ~0x800;
    }
}

s32 UnkStruct_0200568c::func_020023c4() {
    return 1;
}

void UnkStruct_0200568c::func_020023b8() {
    func_02004a24((UnkStruct_02007bc4 *) this);
}

s32 UnkStruct_0200568c::func_020023c0() {
    return 0;
}

Vec3 UnkStruct_0200568c::func_02002398() {
    return *func_02002544();
}
