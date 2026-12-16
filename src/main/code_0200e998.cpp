#include "main/code_0200e998.h"
#include "main/code_0201233c.h"
#include "main/code_0200f410.h"

#pragma thumb off

s32 func_0200e998(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 32;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 0;
    func_02005530(a, 0);
}

void func_0200e9dc(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 29;
    a->mUnk_60a = 0;
    func_020127d0(a, 23);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 0;
    a->mUnk_6ec = 0;
    a->mUnk_6e8 = 0x2000;
    a->mUnk_5fe = a->mUnk_5fe | 1;
}

void func_0200ea34(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 28;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    func_02005530(a, 0);
    a->mUnk_618 = 120;
    a->mUnk_615 = 1;
}

void func_0200ea90(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 27;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    func_02005530(a, 0);
    func_020140ac(a, 0x3244);
}

void func_0200eae8(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 26;
    a->mUnk_60a = 0;
    func_020127d0(a, 17);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    func_02005530(a, 0);
}

void func_0200eb30(UnkStruct_02007bc4 *a, Vec3 *b) {
    Vec3 v;
    Vec3 w;
    a->mUnk_5f0 = 37;
    a->mUnk_60a = 0;
    func_020127d0(a, 5);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 0;
    func_02004204(a, 0);
    v = *b;
    w = *a->vfunc_130();
    func_020b141c(&v, &w);
    if (VEC_Mag(&v) > 0) {
        func_020140ac(a, func_020c1b28(v.x, v.z));
    }
}

void func_0200ebf4(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 17;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 0;
}

void func_0200ec30(UnkStruct_02007bc4 *a, s32 b) {
    a->mUnk_5f0 = 16;
    a->mUnk_60a = 0;
    func_020127d0(a, 11);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
    a->mUnk_730 = b;
    func_020140ac(a, 0x3244);
}

void func_0200ec98(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 15;
    a->mUnk_60a = 0;
    func_020127d0(a, 7);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 0;
    a->mUnk_65c = 0;
    func_020140ac(a, 0x3244);
}

void func_0200ecf4(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 14;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 0;
    func_020140ac(a, 0x3244);
}

void func_0200ed4c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 13;
    a->mUnk_60a = 0;
    func_020127d0(a, 22);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 0;
    func_020140ac(a, -0x25b3);
}

void func_0200eda4(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 12;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 0;
}

void func_0200edec(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 11;
    a->mUnk_60a = 0;
    func_020127d0(a, 6);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 0;
}

void func_0200ee28(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 63;
    a->mUnk_60a = 0;
    func_020127d0(a, 4);
    func_0201014c(a);
    a->mUnk_601 = 1;
    a->mUnk_600 = 1;
}

void func_0200ee64(UnkStruct_02007bc4 *a, s32 b, s32 c) {
    a->mUnk_5f0 = 61;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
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
    func_020127d0(a, 1);
    func_0201014c(a);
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

void func_0200ef74(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 59;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
}

void func_0200efbc(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 58;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
}

void func_0200f004(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 57;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
    a->mUnk_734 = 0x2800;
    a->mUnk_702 = 30;
    a->mUnk_41f = 0;
}

void func_0200f064(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 56;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
}

void func_0200f0a4(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 55;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
    func_02004204(a, 1);
    func_02012574(a);
}

void func_0200f0fc(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 62;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
}

void func_0200f13c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 54;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
}

void func_0200f184(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 53;
    a->mUnk_60a = 0;
    func_020127d0(a, 3);
    func_0201014c(a);
    a->mUnk_601 = 0;
    func_02005530(a, 0);
    a->mUnk_600 = 1;
}

void func_0200f1cc(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 52;
    a->mUnk_60a = 0;
    func_020127d0(a, 1);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
}

void func_0200f20c(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 10;
    a->mUnk_60a = 0;
    func_020127d0(a, 18);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    func_02010184(a);
}

void func_0200f254(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 9;
    a->mUnk_60a = 0;
    func_020127d0(a, 18);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    func_02010184(a);
}

void func_0200f29c(UnkStruct_02007bc4 *a, Vec3 *b) {
    Vec3 v;
    func_0201044c(a);
    a->mUnk_5f0 = 25;
    a->mUnk_60a = 0;
    func_020127d0(a, 7);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    if (func_020583e8(&a->mUnk_2fc, a->vfunc_130(), 4) != 0) {
        v = *a->vfunc_130();
    } else {
        v = *a->vfunc_130();
        v.x += 0x6000;
        a->mUnk_384 = v.x;
        a->mUnk_388 = v.y;
        a->mUnk_38c = v.z;
    }
    func_0205bfa4(a->mUnk_2f8, &v);
    func_02011f04(a, b);
}

void func_0200f3a0(UnkStruct_02007bc4 *a) {
    a->mUnk_5f0 = 24;
    a->mUnk_60a = 0;
    func_020127d0(a, 7);
    func_0201014c(a);
    a->mUnk_601 = 0;
    a->mUnk_600 = 1;
    Vec3 v = *func_020077c8(&a->mUnk_754);
    func_02011f04(a, &v);
}
