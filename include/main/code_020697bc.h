#pragma once

#include "types.h"
#include "main/code_020b20b0.h"

struct Unk020f46b4B;

typedef struct Unk020697bc_Y {
    /* 00 */ u8 mUnk_00[1];
} Unk020697bc_Y;

typedef struct Unk020697bc_X {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ Unk020697bc_Y mUnk_08;
} Unk020697bc_X;

extern u8 data_020e8440[];
extern u8 data_020e8454[];

Unk020697bc_Y *func_020697bc(Unk020697bc_X *p, u8 *q);

typedef struct Unk020f46b4A {
    /* 00 */ u8 mUnk_00[3];
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 pad_04[0x29];
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 mUnk_2f;
    /* 30 */ s16 mUnk_30;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u32 mUnk_38_0 : 11;
    /* 38 */ u32 mUnk_38_11 : 11;
    /* 38 */ u32 mUnk_38_22 : 10;
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u8 pad_3e[2];
} Unk020f46b4A;

typedef struct Unk020f46b4 {
    /* 00 */ Unk020f46b4A *mUnk_00;
    /* 04 */ Unk020f46b4B *mUnk_04;
} Unk020f46b4;

Unk020f46b4A *func_020697e4(Unk020f46b4 *p, s32 q);

typedef struct Unk020f46b4B {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ u32 mUnk_8_0 : 7;
    /* 08 */ u32 mUnk_8_7 : 12;
    /* 08 */ u32 mUnk_8_19 : 13;
    /* 0c */ u32 mUnk_c_0 : 11;
    /* 0c */ u32 mUnk_c_11 : 10;
    /* 0c */ u32 mUnk_c_21 : 11;
    /* 10 */ u8 mUnk_10[3];
    /* 13 */ u8 mUnk_13_0 : 4;
    /* 13 */ u8 mUnk_13_4 : 4;
} Unk020f46b4B;

Unk020f46b4B *func_020697ec(Unk020f46b4 *p, s32 q);
Unk020697bc_Y *func_020697f8(Unk020697bc_X *p, u8 *q);
Unk020f46b4 *func_02069804(Unk020f46b4 *p);
Unk020f46b4 *func_02069824(Unk020f46b4 *p);

extern Unk020f46b4 *data_020f46b4;
