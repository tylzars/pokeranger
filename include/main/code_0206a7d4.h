#pragma once

#include "types.h"
#include "main/code_02007818.h"
#include "main/code_0206549c.h"

typedef struct Unk0206a7d4B {
    /* 00 */ u32 mUnk_00_0 : 19;
    /* 00 */ u32 mUnk_00_19 : 5;
    /* 00 */ u32 mUnk_00_24 : 8;
    /* 04 */ u8 pad_04[0x28];
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 pad_2d[2];
    /* 2f */ u8 mUnk_2f;
    /* 30 */ u8 pad_30[8];
    /* 38 */ u32 mUnk_38_0 : 22;
    /* 38 */ u32 mUnk_38_22 : 7;
    /* 38 */ u32 mUnk_38_29 : 1;
    /* 38 */ u32 mUnk_38_30 : 2;
    /* 3c */ u8 pad_3c[2];
    /* 3e */ u16 mUnk_3e;
} Unk0206a7d4B;

typedef struct Unk0206a7d4 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ Vec3 mUnk_10;
    /* 1c */ Vec3 mUnk_1c;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u8 pad_2c[0x2];
    /* 2e */ u16 mUnk_2e;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s16 mUnk_34;
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
    /* 3a */ u8 mUnk_3a;
    /* 3b */ u8 pad_3b[2];
    /* 3d */ u8 mUnk_3d_0 : 4;
    /* 3d */ u8 mUnk_3d_4 : 3;
    /* 3d */ u8 mUnk_3d_7 : 1;
    /* 3e */ u8 mUnk_3e_0 : 5;
    /* 3e */ u8 mUnk_3e_5 : 1;
    /* 3e */ u8 mUnk_3e_6 : 1;
    /* 3e */ u8 mUnk_3e_7 : 1;
    /* 3f */ u8 pad_3f;
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41_0 : 7;
    /* 41 */ u8 mUnk_41_7 : 1;
    /* 42 */ s16 mUnk_42;
    /* 44 */ u16 mUnk_44;
    /* 46 */ u8 pad_46[0x2];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ Unk02003260G mUnk_50;
    /* 58 */ s32 mUnk_58;
    /* 5c */ void (*mUnk_5c)(struct Unk0206549c *, struct Unk0206549c *);
} Unk0206a7d4;

void func_0206a7d4(s32 a, u32 b, Unk02003260A *c, u16 d, u16 e, Unk0206a7d4 *f, Unk0206a7d4B *g);
