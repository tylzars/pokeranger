#pragma once

#include "types.h"
#include "matrix_3x3_basic_3.h"
#include "code_020c1750.h"
#include "fixed_vector_math_4.h"
#include "main/unk_types.h"
#include "main/code_020346f0.h"

typedef struct Unk02068fa4_B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_c_0 : 4;
    /* 0c */ u8 mUnk_c_4 : 1;
    /* 0c */ u8 mUnk_c_5 : 3;
    /* 0d */ u8 mUnk_0d;
    /* 0e */ s16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ u8 mUnk_1a;
    /* 1b */ u8 mUnk_1b;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20[4];
} Unk02068fa4_B;

typedef struct Unk02068fa4 {
    /* 00 */ u8 mUnk_00[0x38];
    /* 38 */ u16 mUnk_38;
    /* 3a */ u8 mUnk_3a[2];
    /* 3c */ Unk02068fa4_B mUnk_3c;
} Unk02068fa4;

typedef struct Unk02068fa4_E {
    /* 00 */ u8 mUnk_00[0x14];
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ s16 mUnk_1a;
    /* 1c */ u8 mUnk_1c[4];
    /* 20 */ s16 mUnk_20;
} Unk02068fa4_E;

typedef struct Unk02068fa4_C {
    /* 00 */ u8 mUnk_00[0xc];
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
} Unk02068fa4_C;

typedef struct Unk02068fa4_F {
    /* 00 */ u8 mUnk_00[0x3c];
    /* 3c */ Unk02068fa4_C mUnk_3c;
} Unk02068fa4_F;

typedef struct Unk02068fa4_G {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u8 mUnk_04[0x10];
    /* 14 */ Vec3 mUnk_14;
    /* 20 */ u8 mUnk_20[0xc];
    /* 2c */ Vec3 mUnk_2c;
    /* 38 */ u8 mUnk_38[0x3c];
    /* 74 */ u8 mUnk_74;
    /* 75 */ u8 mUnk_75[3];
    /* 78 */ s32 mUnk_78[4];
} Unk02068fa4_G;

typedef struct Unk02068fa4_H {
    /* 000 */ u8 mUnk_00[0x3c];
    /* 03c */ u32 mUnk_3c;
    /* 40 */ u8 mUnk_40[0x84];
    /* c4 */ u8 mUnk_c4[0x6c];
    /* 130 */ u8 mUnk_130[1];
} Unk02068fa4_H;

typedef struct Unk02068fa4_I {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c[0x38];
    /* 44 */ u8 mUnk_44;
} Unk02068fa4_I;

typedef struct Unk02068fa4_J {
    /* 000 */ u8 mUnk_00[0x798];
    /* 798 */ u8 mUnk_798[1];
} Unk02068fa4_J;

typedef struct Unk02068fa4_K {
    /* 0000 */ s32 mUnk_00;
    /* 0004 */ u8 mUnk_04[0x6000 - 4];
    /* 6000 */ u8 mUnk_6000[0xf2c];
    /* 6f2c */ Unk02068fa4_J *mUnk_6f2c;
} Unk02068fa4_K;

typedef struct Unk02068fa4_L {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk02068fa4_L;

typedef struct Unk020691fc {
    /* 00 */ u8 mUnk_00[0x3c];
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u8 mUnk_3e[0xfa];
    /* 138 */ void *mUnk_138;
} Unk020691fc;

extern s16 data_020df688[];
extern u8 data_020e8434[];
extern u8 data_020e843c[];
void func_020d59ac(void *a, void *b);
void func_020d5918(void *a, void *b);

u32 func_020b2bfc(void *a);
s32 func_020b2bb8(void *a, s32 b);
s32 func_020b2bd4(void *a, s32 b);
BOOL func_02007818(void *a);
Unk02068fa4_I *func_0206549c(void *a, s32 b);
Unk02068fa4_L func_02067418(void *a, void *b, s32 c);
void func_02067d10(Unk02068fa4 *a);
void func_0206ec18(void *a, Vec3 *b);
extern "C" s32 _u32_div_f(s32 a, s32 b);
void func_020695b0(s32 a, s32 b, Vec3 *c);

void func_02068fa4(Unk02068fa4 *p);
void func_020691d4(Unk02068fa4 *p);
void func_020691fc(Unk020691fc *p);
void func_02069260(Unk02068fa4_F *p);
void func_020693b8(Unk02068fa4_H *p);
void func_0206957c(Unk02068fa4 *p);
void *func_02069788(void *p, void *q);
