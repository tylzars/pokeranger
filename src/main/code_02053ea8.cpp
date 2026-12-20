#include "main/code_02053ea8.h"
#include "main/code_02007340.h"
#include "main/code_020b132c.h"
#include "main/code_02003260.h"

#pragma thumb on

UnkStruct_02053f40::UnkStruct_02053f40() {
    func_02007340(&mUnk_44);
    mUnk_60 = 0;
    mUnk_b4.mUnk_00 = 0;
    func_02053ea8();
}

// non-matching: size: the vtable pointer is stored (ldr, str, bx lr plus a pool word); 0xa bytes larger
UnkStruct_02053f40::~UnkStruct_02053f40() {}

void UnkStruct_02053f40::func_02053ea8() {
    mUnk_7c = 0;
    mUnk_80 = 0;
    mUnk_84 = 0;
    mUnk_88 = 0x1000;
    mUnk_a4 = 0;
    mUnk_8c = 0;
    mUnk_90 = 0;
    mUnk_94 = 0;
    mUnk_98 = 0;
    mUnk_9c = 0;
    mUnk_a0 = 0;
    Vec3 v;
    func_020b1468(&v, 0, 0, 0);
    Vec3 w;
    func_020b1468(&w, 0, 0xb50, -0xb50);
    Vec3 u;
    u.x = w.x;
    u.y = w.y;
    u.z = w.z;
    func_020b144c(&mUnk_1c, &u);
    mUnk_64 = v.x;
    mUnk_68 = v.y;
    mUnk_6c = v.z;
    func_02053c00();
}
