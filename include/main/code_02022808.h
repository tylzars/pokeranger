#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_0206b158.h"
#include "main/code_0206b98c.h"
#include "main/code_020b63a0.h"
#include "main/code_02026ff0.h"
#include "main/code_02007048.h"
#include "main/code_02028004.h"
#include "main/code_02065670.h"
#include "main/code_02066774.h"

struct Unk02024a4c;

struct Unk02022808D {
    /* 0x0 */ s32 mUnk_00;
    /* 0x4 */ s32 mUnk_04;
    /* 0x8 */ s32 mUnk_08;
    /* 0xc */ s32 mUnk_0c;
};

struct Unk02022808B {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ Unk02022808D mUnk_04;
    /* 0x14 */ s32 mUnk_14;
};

struct Unk02022808C {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ u8 pad_12[2];
};

struct Unk02022808F {
    virtual s32 vfunc_00();
    virtual void vfunc_04();
};

struct Unk02022808G {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(s32 a);
};

struct Unk02022808H {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ Unk02003260G mUnk_18;
    /* 0x20 */ Unk020655e0C mUnk_20;
};

struct Unk02022808I {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s16 mUnk_04;
    /* 0x06 */ s16 mUnk_06;
    /* 0x08 */ s16 mUnk_08;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ s16 mUnk_0e;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ u8 pad_12[2];
};

struct Unk02022808K {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ s16 mUnk_02;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ s16 mUnk_08;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ s16 mUnk_0e;
};

struct Unk02022808J {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ Unk020655e0C mUnk_04;
};

struct Unk02022808L {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ Vec3 mUnk_08;
    /* 0x14 */ Unk020655e0C mUnk_14;
};

// the member at 0x55cc (vtable data_020e639c)
class Unk02022808M : public UnkStruct_02066b4c {
public:
    virtual ~Unk02022808M() {}
};

// the member at 0x5888 (vtable data_020e636c)
class Unk02022808N : public UnkStruct_02066b4c {
public:
    virtual ~Unk02022808N() {}
};

struct Unk02022808 {
    /* 0x0000 */ u8 pad_0000[0x4];
    /* 0x0004 */ Unk02022808F mUnk_0004;
    /* 0x0008 */ u8 pad_0008[0x2c];
    /* 0x0034 */ s32 mUnk_34;
    /* 0x0038 */ s32 mUnk_38;
    /* 0x003c */ s32 mUnk_3c;
    /* 0x0040 */ s32 mUnk_40;
    /* 0x0044 */ s32 mUnk_44;
    /* 0x0048 */ void *mUnk_48;
    /* 0x004c */ u32 mUnk_004c[18];
    /* 0x0094 */ Unk020b63a0 mUnk_0094[18];
    /* 0x016c */ Unk020b63a0 mUnk_016c;
    /* 0x0178 */ u8 mUnk_0178[0x20];
    /* 0x0198 */ Unk02022808G mUnk_0198;
    /* 0x019c */ u8 pad_019c[0x5c];
    /* 0x01f8 */ u8 mUnk_01f8;
    /* 0x01f9 */ u8 pad_01f9[0x207];
    /* 0x0400 */ Unk02022808B mUnk_0400[128];
    /* 0x1000 */ s32 mUnk_1000;
    /* 0x1004 */ s32 mUnk_1004;
    /* 0x1008 */ s32 mUnk_1008;
    /* 0x100c */ s32 mUnk_100c;
    /* 0x1010 */ s32 mUnk_1010;
    /* 0x1014 */ Unk02022808B mUnk_1014[5][128];
    /* 0x4c14 */ Unk02022808C mUnk_4c14[5];
    /* 0x4c78 */ s32 mUnk_4c78;
    /* 0x4c7c */ s32 mUnk_4c7c;
    /* 0x4c80 */ u8 mUnk_4c80;
    /* 0x4c81 */ u8 mUnk_4c81;
    /* 0x4c82 */ u8 mUnk_4c82;
    /* 0x4c83 */ u8 mUnk_4c83;
    /* 0x4c84 */ s16 mUnk_4c84;
    /* 0x4c86 */ s16 mUnk_4c86;
    /* 0x4c88 */ s32 mUnk_4c88;
    /* 0x4c8c */ s32 mUnk_4c8c;
    /* 0x4c90 */ s32 mUnk_4c90;
    /* 0x4c94 */ s32 mUnk_4c94;
    /* 0x4c98 */ s32 mUnk_4c98;
    /* 0x4c9c */ s32 mUnk_4c9c;
    /* 0x4ca0 */ Vec3 mUnk_4ca0;
    /* 0x4cac */ Vec3 mUnk_4cac;
    /* 0x4cb8 */ Unk02026ff0B mUnk_4cb8[10];
    /* 0x4d30 */ Unk02026ff0B mUnk_4d30[10];
    /* 0x4da8 */ u8 mUnk_4da8;
    /* 0x4da9 */ u8 pad_4da9[3];
    /* 0x4dac */ s32 mUnk_4dac;
    /* 0x4db0 */ s32 mUnk_4db0;
    /* 0x4db4 */ s64 mUnk_4db4;
    /* 0x4dbc */ s32 mUnk_4dbc;
    /* 0x4dc0 */ Unk02022808K mUnk_4dc0[128];
    /* 0x55c0 */ Vec3 mUnk_55c0;
    /* 0x55cc */ Unk02022808M mUnk_55cc;
    /* 0x5884 */ Unk02007048B *mUnk_5884;
    /* 0x5888 */ Unk02022808N mUnk_5888;
    /* 0x5b40 */ Unk02007048B *mUnk_5b40;
    /* 0x5b44 */ u8 pad_5b44[0x4];
    /* 0x5b48 */ Unk02028004 mUnk_5b48;
    /* 0xdd48 */ u8 pad_dd48[0x8];
    /* 0xdd50 */ s32 mUnk_dd50;
    /* 0xdd54 */ s32 mUnk_dd54;
    /* 0xdd58 */ u8 pad_dd58[0x8];
    /* 0xdd60 */ Unk02022808L mUnk_dd60[4];
    /* 0xddd0 */ Unk020655e0C mUnk_ddd0;
    /* 0xddd8 */ Unk02022808H mUnk_ddd8[4];
    /* 0xde78 */ Unk02022808I mUnk_de78[10];
    /* 0xdf40 */ Unk02022808J mUnk_df40[8];
    /* 0xdfa0 */ Unk02022808J mUnk_dfa0[10];
    /* 0xe018 */ Unk02022808J mUnk_e018[8];
    /* 0xe078 */ Unk02022808J mUnk_e078[10];
    /* 0xe0f0 */ Unk02022808J mUnk_e0f0[6];
    /* 0xe138 */ Unk020655e0C mUnk_e138[6];
    /* 0xe168 */ Unk020655e0C mUnk_e168[6];
    /* 0xe198 */ Unk020655e0C mUnk_e198[6];
    /* 0xe1c8 */ s32 mUnk_e1c8;
    /* 0xe1cc */ s32 mUnk_e1cc;
    /* 0xe1d0 */ s32 mUnk_e1d0;
    /* 0xe1d4 */ Vec3 mUnk_e1d4;
    /* 0xe1e0 */ Vec3 mUnk_e1e0;
    /* 0xe1ec */ Vec3 mUnk_e1ec;
    /* 0xe1f8 */ s32 mUnk_e1f8;
    /* 0xe1fc */ s32 mUnk_e1fc;
    /* 0xe200 */ u32 mUnk_e200;
    /* 0xe204 */ s32 mUnk_e204;
    /* 0xe208 */ Unk02022808D mUnk_e208[10];
    /* 0xe2a8 */ s32 mUnk_e2a8;
    /* 0xe2ac */ u8 mUnk_e2ac;
    /* 0xe2ad */ u8 pad_e2ad[3];
    /* 0xe2b0 */ s32 mUnk_e2b0;
    /* 0xe2b4 */ s32 mUnk_e2b4;
    /* 0xe2b8 */ s32 mUnk_e2b8;
    /* 0xe2bc */ s32 mUnk_e2bc;
    /* 0xe2c0 */ s32 mUnk_e2c0;
    /* 0xe2c4 */ u8 pad_e2c4[0xfc];
    /* 0xe3c0 */ s32 mUnk_e3c0;
    /* 0xe3c4 */ s32 mUnk_e3c4;
    /* 0xe3c8 */ u8 pad_e3c8[0x4];
    /* 0xe3cc */ s32 mUnk_e3cc;
};

// Declared here until the code that defines them is added.
extern "C" {
s32 func_01ffa668(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
void func_01ffa4f4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 *i, s32 *j);
void func_01ff9f88(Unk02022808 *a, Unk02022808B *b, s32 c, s32 d);
}

// Declared here until the code that defines them is added.
Vec3 *func_0206ebb0(Unk020655e0C *a);
s32 func_0206ea58(Unk020655e0C *a);
s32 func_0206efac(Unk020655e0C *a);
void func_0206e888(Unk020655e0C *a);
void func_02020550(Unk02022808 *a);
void func_02020764(Unk02022808 *a);
void func_020205ac(Unk02022808 *a, s32 b, s32 c);
void func_0206fa94(u8 *a);
s32 func_0206fab8(u8 *a);

void func_02022808(Unk02022808 *a);
