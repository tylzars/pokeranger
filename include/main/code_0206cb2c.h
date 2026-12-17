#pragma once

#include "types.h"
#include "main/code_020655e0.h"

class UnkStruct_0206cb2c {
public:
    virtual void func_v0();
    virtual void func_v1();
    virtual Vec3 *func_v2();
};

struct Unk0206e45c {
    /* 00 */ Vec3 mUnk_00;
    /* 0c */ Vec3 mUnk_0c;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u8 pad_2c[0x8];
    /* 34 */ Unk020655e0B *mUnk_34;
    /* 38 */ u8 pad_38[0xd];
    /* 45 */ u8 mUnk_45;
    /* 46 */ u8 pad_46[0x2];
    /* 48 */ s32 mUnk_48;
};

Unk0206e45c *func_0206e45c(Unk020655e0B *a);
void func_0206e5b0(Vec3 *a, s32 b);
s32 func_0206f1c8(Unk0206f484 *a);
void func_0206df10(Unk020655e0B *a);
void func_0206c598(Unk020655e0B *a);

s32 func_0206cb2c(Unk020655e0B *a);
void func_0206cba4(Unk020655e0B *a);
void func_0206ccd0(Unk020655e0B *a);
void func_0206cd50(Unk020655e0B *a);
void func_0206cdc0(Unk020655e0B *a, u32 b, u16 c);
void func_0206ceb0(Unk020655e0B *a);
void func_0206cf8c(Unk020655e0B *a);
void func_0206d140(Unk020655e0B *a);
void func_0206d30c(Unk020655e0B *a);
s32 func_0206d374(Unk020655e0B *a, s32 b);
