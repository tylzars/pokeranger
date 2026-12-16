#pragma once

#include "types.h"
#include "main/code_020b63a0.h"
#include "main/code_02026ff0.h"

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

struct Unk02022808 {
    /* 0x0000 */ u8 pad_0000[0x4];
    /* 0x0004 */ Unk02022808F mUnk_0004;
    /* 0x0008 */ u8 pad_0008[0x44];
    /* 0x004c */ u32 mUnk_004c[18];
    /* 0x0094 */ Unk020b63a0 mUnk_0094[18];
    /* 0x016c */ Unk020b63a0 mUnk_016c;
    /* 0x0178 */ u8 pad_0178[0x20];
    /* 0x0198 */ Unk02022808G mUnk_0198;
    /* 0x019c */ u8 pad_019c[0x264];
    /* 0x0400 */ Unk02022808B mUnk_0400[128];
    /* 0x1000 */ s32 mUnk_1000;
    /* 0x1004 */ u8 pad_1004[4];
    /* 0x1008 */ s32 mUnk_1008;
    /* 0x100c */ u8 pad_100c[8];
    /* 0x1014 */ Unk02022808B mUnk_1014[5][128];
    /* 0x4c14 */ Unk02022808C mUnk_4c14[5];
    /* 0x4c78 */ s32 mUnk_4c78;
    /* 0x4c7c */ s32 mUnk_4c7c;
    /* 0x4c80 */ u8 pad_4c80[0x8];
    /* 0x4c88 */ s32 mUnk_4c88;
    /* 0x4c8c */ s32 mUnk_4c8c;
    /* 0x4c90 */ s32 mUnk_4c90;
    /* 0x4c94 */ s32 mUnk_4c94;
    /* 0x4c98 */ u8 pad_4c98[0x4];
    /* 0x4c9c */ s32 mUnk_4c9c;
    /* 0x4ca0 */ Vec3 mUnk_4ca0;
    /* 0x4cac */ Vec3 mUnk_4cac;
    /* 0x4cb8 */ Unk02026ff0B mUnk_4cb8[10];
    /* 0x4d30 */ Unk02026ff0B mUnk_4d30[10];
    /* 0x4da8 */ u8 pad_4da8[0xda0];
    /* 0x5b48 */ u8 mUnk_5b48[0x1c];
    /* 0x5b64 */ u16 mUnk_5b64;
    /* 0x5b66 */ u16 mUnk_5b66;
    /* 0x5b68 */ u8 pad_5b68[0x8690];
    /* 0xe1f8 */ s32 mUnk_e1f8;
    /* 0xe1fc */ u8 pad_e1fc[0xb8];
    /* 0xe2b4 */ s32 mUnk_e2b4;
    /* 0xe2b8 */ u8 pad_e2b8[0x108];
    /* 0xe3c0 */ s32 mUnk_e3c0;
    /* 0xe3c4 */ s32 mUnk_e3c4;
};

// Declared here until the code that defines them is added.
extern "C" {
s32 func_01ffa668(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
void func_01ffa4f4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 *i, s32 *j);
void func_01ff9f88(Unk02022808 *a, Unk02022808B *b, s32 c, s32 d);
void func_02026570(Unk02022808 *a);
void func_020232e0(Unk02022808 *a, s32 b, s32 c, s32 d);
}

void func_02022808(Unk02022808 *a);
