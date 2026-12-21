#pragma once

#include "types.h"
#include "ov002/code_020fb90c.h"
#include "main/code_02090d04.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"

struct Unk020fd920C {
    /* 00 */ s32 mUnk_00[3];
};

struct Unk020fd920B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ Vec3 mUnk_18;
    /* 24 */ Vec3 mUnk_24;
    /* 30 */ Vec3 mUnk_30;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
};

s32 func_ov002_020fd920(Unk020fb90c *a);
s32 func_ov002_020fd924(Unk020fb90c *a);
s32 func_ov002_020fd938(Unk020fb90c *a);
Vec3 func_ov002_020fd94c(Unk02003260C *a, Vec3 *b, Vec3 *c);
void func_ov002_020fdb6c(UnkStruct_020346f0 *a, Unk02092d04 *b);
void func_ov002_020fdb80(Unk02092d04 *a, UnkStruct_0200568c *b);
s32 func_ov002_020fdb88(Unk02092d04 *a);
void func_ov002_020fdb90(Unk02092d04 *a, UnkStruct_0200568c *b);
Vec3 func_ov002_020fdb98(UnkStruct_020346f0 *a, Unk02092d04 *b);
Vec3 func_ov002_020fdbd0(Unk02040018E *a, Vec3 *b);
void func_ov002_020fdc80(void *a, Unk02003260A *b, Unk02003260A *c);
void func_ov002_020fdcb4(void *a, Unk02003260A *b, Unk02003260A *c);
