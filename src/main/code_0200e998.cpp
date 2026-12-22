#include "main/code_0200e998.h"
#include "main/code_0201233c.h"
#include "main/code_0200f410.h"

#pragma thumb off

s32 UnkStruct_02007bc4::func_0200e998() {
    mUnk_5f0 = 32;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 0;
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::func_0200e9dc() {
    mUnk_5f0 = 29;
    mUnk_60a = 0;
    func_020127d0(23);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 0;
    mUnk_6ec = 0;
    mUnk_6e8 = 0x2000;
    mUnk_5fe = mUnk_5fe | 1;
}

void UnkStruct_02007bc4::func_0200ea34() {
    mUnk_5f0 = 28;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02005530(this, 0);
    mUnk_618 = 120;
    mUnk_615 = 1;
}

void UnkStruct_02007bc4::func_0200ea90() {
    mUnk_5f0 = 27;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02005530(this, 0);
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::func_0200eae8() {
    mUnk_5f0 = 26;
    mUnk_60a = 0;
    func_020127d0(17);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02005530(this, 0);
}

void UnkStruct_02007bc4::func_0200eb30(Vec3 *b) {
    Vec3 v;
    Vec3 w;
    mUnk_5f0 = 37;
    mUnk_60a = 0;
    func_020127d0(5);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 0;
    func_02004204(0);
    v = *b;
    w = *vfunc_130();
    func_020b141c(&v, &w);
    if (VEC_Mag(&v) > 0) {
        func_020140ac(this, func_020c1b28(v.x, v.z));
    }
}

void UnkStruct_02007bc4::func_0200ebf4() {
    mUnk_5f0 = 17;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 0;
}

void UnkStruct_02007bc4::func_0200ec30(s32 b) {
    mUnk_5f0 = 16;
    mUnk_60a = 0;
    func_020127d0(11);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 1;
    mUnk_730 = b;
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::func_0200ec98() {
    mUnk_5f0 = 15;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 0;
    mUnk_65c = 0;
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::func_0200ecf4() {
    mUnk_5f0 = 14;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 0;
    func_020140ac(this, 0x3244);
}

void UnkStruct_02007bc4::func_0200ed4c() {
    mUnk_5f0 = 13;
    mUnk_60a = 0;
    func_020127d0(22);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 0;
    func_020140ac(this, -0x25b3);
}

void UnkStruct_02007bc4::func_0200eda4() {
    mUnk_5f0 = 12;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 0;
}

void UnkStruct_02007bc4::func_0200edec() {
    mUnk_5f0 = 11;
    mUnk_60a = 0;
    func_020127d0(6);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 0;
}

void UnkStruct_02007bc4::func_0200ee28() {
    mUnk_5f0 = 63;
    mUnk_60a = 0;
    func_020127d0(4);
    func_0201014c();
    mUnk_601 = 1;
    mUnk_600 = 1;
}

void func_0200ee64(UnkStruct_02007bc4 *a, s32 b, s32 c) {
    a->mUnk_5f0 = 61;
    a->mUnk_60a = 0;
    a->func_020127d0(3);
    a->func_0201014c();
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
    a->mUnk_734 = 0x4000;
    if (b == 0) {
        b = 1;
    }
    a->mUnk_700 = b;
    a->mUnk_6fe = c;
}

void func_0200eed4(UnkStruct_02007bc4 *a, Vec3 *b, s32 c, s32 d, s32 e) {
    a->mUnk_5f0 = 60;
    a->mUnk_60a = 0;
    a->func_020127d0(1);
    a->func_0201014c();
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
    a->mUnk_734 = 0;
    a->mUnk_6f0 = b->x;
    a->mUnk_6f4 = b->y;
    a->mUnk_6f8 = b->z;
    a->mUnk_6fc = c;
    if (d == 0) {
        d = 1;
    }
    a->mUnk_6fe = d;
    a->mUnk_700 = e;
}

void UnkStruct_02007bc4::func_0200ef74() {
    mUnk_5f0 = 59;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200efbc() {
    mUnk_5f0 = 58;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f004() {
    mUnk_5f0 = 57;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 1;
    mUnk_734 = 0x2800;
    mUnk_702 = 30;
    mUnk_41f = 0;
}

void UnkStruct_02007bc4::func_0200f064() {
    mUnk_5f0 = 56;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f0a4() {
    mUnk_5f0 = 55;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 1;
    func_02004204(1);
    func_02012574();
}

void UnkStruct_02007bc4::func_0200f0fc() {
    mUnk_5f0 = 62;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f13c() {
    mUnk_5f0 = 54;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f184() {
    mUnk_5f0 = 53;
    mUnk_60a = 0;
    func_020127d0(3);
    func_0201014c();
    mUnk_601 = 0;
    func_02005530(this, 0);
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f1cc() {
    mUnk_5f0 = 52;
    mUnk_60a = 0;
    func_020127d0(1);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
}

void UnkStruct_02007bc4::func_0200f20c() {
    mUnk_5f0 = 10;
    mUnk_60a = 0;
    func_020127d0(18);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02010184();
}

void UnkStruct_02007bc4::func_0200f254() {
    mUnk_5f0 = 9;
    mUnk_60a = 0;
    func_020127d0(18);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    func_02010184();
}

void UnkStruct_02007bc4::func_0200f29c(Vec3 *b) {
    Vec3 v;
    func_0201044c();
    mUnk_5f0 = 25;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    if (func_020583e8(&mUnk_2fc, vfunc_130(), 4) != 0) {
        v = *vfunc_130();
    } else {
        v = *vfunc_130();
        v.x += 0x6000;
        mUnk_384 = v.x;
        mUnk_388 = v.y;
        mUnk_38c = v.z;
    }
    func_0205bfa4(mUnk_2f8, &v);
    func_02011f04(b);
}

void UnkStruct_02007bc4::func_0200f3a0() {
    mUnk_5f0 = 24;
    mUnk_60a = 0;
    func_020127d0(7);
    func_0201014c();
    mUnk_601 = 0;
    mUnk_600 = 1;
    Vec3 v = *func_020077c8(&mUnk_754);
    func_02011f04(&v);
}
