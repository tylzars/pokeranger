#pragma once

#include "main/code_020697bc.h"
#include "main/code_02007818.h"
#include "main/code_020b11c4.h"
#include "main/code_020655e0.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e77c.h"

typedef Unk020655e0B Unk020698d4_N;

typedef struct Unk020698d4 {
    /* 00 */ u8 mUnk_00[0x4];
    /* 04 */ Unk0206e77c *mUnk_04;
    /* 08 */ u8 mUnk_08[0x4];
    /* 0c */ Unk020698d4_N *mUnk_0c;
    /* 10 */ u8 mUnk_10[0xa];
    /* 1a */ u16 mUnk_1a;
} Unk020698d4;

typedef struct Unk020698d4_P {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08[0x2c - 8];
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 mUnk_2d[0x3c - 0x2d];
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u16 mUnk_3e;
} Unk020698d4_P;

typedef struct Unk020698d4_Q {
    /* 00 */ u8 mUnk_00[4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14[0x3a - 0x14];
    /* 3a */ u8 mUnk_3a;
    /* 3b */ u8 mUnk_3b[5];
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41_0 : 7;
    /* 41 */ u8 mUnk_41_7 : 1;
    /* 42 */ u8 mUnk_42[2];
    /* 44 */ u16 mUnk_44;
    /* 46 */ u8 mUnk_46[2];
    /* 48 */ s32 mUnk_48;
    /* 4c */ u8 mUnk_4c[4];
    /* 50 */ Unk02003260G mUnk_50;
    /* 58 */ s32 mUnk_58;
} Unk020698d4_Q;

typedef struct Unk020698d4_R {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ Vec3 mUnk_08;
} Unk020698d4_R;

s32 func_020b11c4(void);
void func_02067214(Unk020698d4_R *r, void *a, Vec3 *b, s32 c, u8 d, s32 e, Unk02003260A *f, s32 g, u16 h, s32 i, s32 j,
                   s32 k, u8 l);

BOOL func_020698d4(Unk020698d4 *p, u32 q);
void func_02069928(Unk020698d4 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
BOOL func_020699d0(s32 a, s32 b, Unk02003260A *c, Vec3 *d, s32 e, s32 f, u16 g, Unk020698d4_Q *h, Unk020698d4_P *i);
s32 func_02069bec(s32 a);
