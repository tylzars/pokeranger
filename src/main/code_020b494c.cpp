#include "main/code_020b494c.h"
#include "main/code_020b132c.h"
#include "code_020c1504.h"
#include "code_020c3de4.h"
#include "main/code_02053f40.h"
#include "code_020c7ce8.h"

#pragma thumb off
#pragma optimize_for_size off

void UnkStruct_020b4e9c::func_v1() {
    reg_G3_MTX_POP = 1;
}

s32 UnkStruct_020b4e9c::func_v0() {
    Vec3 a = {0, 0, 0};
    Vec3 b = data_020df538;
    Vec3 c = data_020df544;
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G3_MTX_MODE = 0;
    LoadOrWriteMatrix44(0xddb, 0xddb, 1, 0x1000, 0x190000, 0x1000, 1, 0);
    G3i_LookAt_(&a, &c, &b, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    return 1;
}

UnkStruct_020b4d5c::UnkStruct_020b4d5c() {
    func_020b1468(&mUnk_04, 0, 0, 0);
    func_020b1468(&mUnk_10, 0, 0, 0x1000);
    func_020b1468(&mUnk_1c, 0, 0x1000, 0);
    mUnk_28 = 0x1000;
    mUnk_2c = 0x190000;
    mUnk_40 = 0;
    mUnk_30 = 0x1000;
    *(u16 *) &mUnk_34 = 0x1555;
    mUnk_38 = 0x800;
    mUnk_3c = 0xddb;
}

s32 UnkStruct_020b4d5c::func_v0() {
    reg_G3_VIEWPORT = 0xbfff0000;
    switch (mUnk_40) {
        case 0:
            LoadOrWriteMatrix44(mUnk_38, mUnk_3c, mUnk_30, mUnk_28, mUnk_2c, 0x1000, 1, 0);
            break;
        case 2:
            func_020b4a14(this, mUnk_30, mUnk_34, mUnk_38, mUnk_3c, mUnk_28, mUnk_2c, 0);
            break;
    }
    G3i_LookAt_(&mUnk_04, &mUnk_1c, &mUnk_10, 1, 0);
    reg_G3_MTX_STORE = 0;
    reg_G3_MTX_PUSH = 0;
    return 1;
}

// non-matching: size: the second to fourth parameters in sl, r9, r8 vs r9, r8 and a stack slot at [sp, #0]; the stores
// to 0x04000290 and 0x04000298 go through other registers and the constant 0 comes from r3 vs r1 / lr; 4 bytes smaller
void func_020b4a14(UnkStruct_020b4d5c *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, Unk020b4a14 *h) {
    s64 i;
    s32 j;
    s64 k;
    s32 l;
    s64 m;
    s32 n;
    FX_InvAsync(e - d);
    reg_G3_MTX_MODE = 0;
    if (h != 0) {
        h->mUnk_00[1] = 0;
        h->mUnk_00[2] = 0;
        h->mUnk_00[3] = 0;
        h->mUnk_00[4] = 0;
        h->mUnk_00[6] = 0;
        h->mUnk_00[7] = 0;
        h->mUnk_00[8] = 0;
        h->mUnk_00[9] = 0;
        h->mUnk_00[11] = 0;
        h->mUnk_00[15] = 0x1000;
    }
    i = FX_GetDivResult();
    j = (s32) ((i * 0x2000 + 0x800) >> 12);
    reg_CP_DIV_NUMER = (u64) 0x1000 << 32;
    reg_CP_DIV_DENOM = (u32) (b - c);
    reg_G3_MTX_LOAD_4x4 = j;
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (h != 0) {
        h->mUnk_00[0] = j;
    }
    reg_G3_MTX_LOAD_4x4 = 0;
    k = FX_GetDivResult();
    l = (s32) ((k * 0x2000 + 0x800) >> 12);
    reg_CP_DIV_NUMER = (u64) 0x1000 << 32;
    reg_CP_DIV_DENOM = (u32) (f - g);
    reg_G3_MTX_LOAD_4x4 = l;
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (h != 0) {
        h->mUnk_00[5] = l;
    }
    reg_G3_MTX_LOAD_4x4 = 0;
    reg_G3_MTX_LOAD_4x4 = 0;
    m = FX_GetDivResult();
    n = (s32) ((m * 0x2000 + 0x800) >> 12);
    reg_G3_MTX_LOAD_4x4 = n;
    reg_G3_MTX_LOAD_4x4 = 0;
    if (h != 0) {
        h->mUnk_00[10] = n;
    }
    {
        s32 o = (s32) (((s64) - (e + d) * i + 0x800) >> 12);
        s32 p = (s32) (((s64) - (b + c) * k + 0x800) >> 12);
        s32 q = (s32) (((s64) (g + f) * m + 0x800) >> 12);
        if (h != 0) {
            h->mUnk_00[12] = o;
            h->mUnk_00[13] = p;
            h->mUnk_00[14] = q;
        }
        reg_G3_MTX_LOAD_4x4 = o;
        reg_G3_MTX_LOAD_4x4 = p;
        reg_G3_MTX_LOAD_4x4 = q;
        reg_G3_MTX_LOAD_4x4 = 0x1000;
    }
}

void func_020b49e0(UnkStruct_020b4d5c *a, Vec3 *b) {
    Vec3 c;
    c = *b;
    func_020b144c(&a->mUnk_04, &c);
}

void func_020b4998(Unk020b4998 *a) {
    if (data_020f4ffc != 0) {
        a->mUnk_80 = data_020f4ffc;
    } else {
        a->mUnk_80 = 0;
    }
    if (data_020f4ff8 != 0) {
        data_020f4ff8(a);
    }
}

void func_020b4988(s32 a) {
    data_020f5000 = a;
}

void *func_020b4974(void *a) {
    data_020f5000 = 0;
    return a;
}

void func_020b494c(void *a) {
    func_020c7ce8(func_020b4998, 0);
    DC_FlushAll();
    DC_WaitWriteBufferEmpty();
}
