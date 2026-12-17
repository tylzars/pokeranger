#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_02064824.h"
#include "main/code_0206a7d4.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bfc.h"

typedef struct Unk0206a944B {
    /* 00 */ u32 mUnk_00_0 : 11;
    /* 00 */ u32 mUnk_00_11 : 4;
    /* 00 */ u32 mUnk_00_15 : 4;
    /* 00 */ u32 mUnk_00_19 : 13;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ u8 pad_0c[0x21];
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 pad_2e[1];
    /* 2f */ u8 mUnk_2f;
    /* 30 */ u8 pad_30[4];
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u32 mUnk_38_0 : 11;
    /* 38 */ u32 mUnk_38_11 : 21;
} Unk0206a944B;

typedef struct Unk0206a944C {
    /* 00 */ u32 mUnk_00_0 : 11;
    /* 00 */ u32 mUnk_00_11 : 12;
    /* 00 */ u32 mUnk_00_23 : 5;
    /* 00 */ u32 mUnk_00_28 : 4;
    /* 04 */ u16 mUnk_04_0 : 5;
    /* 04 */ u16 mUnk_04_5 : 11;
    /* 06 */ u16 mUnk_06_0 : 5;
    /* 06 */ u16 mUnk_06_5 : 11;
    /* 08 */ u32 mUnk_08_0 : 7;
    /* 08 */ u32 mUnk_08_7 : 12;
    /* 08 */ u32 mUnk_08_19 : 12;
    /* 08 */ u32 mUnk_08_31 : 1;
    /* 0c */ u32 mUnk_0c_0 : 11;
    /* 0c */ u32 mUnk_0c_11 : 10;
    /* 0c */ u32 mUnk_0c_21 : 10;
    /* 0c */ u32 mUnk_0c_31 : 1;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u8 mUnk_12_0 : 4;
    /* 12 */ u8 mUnk_12_4 : 4;
    /* 13 */ u8 mUnk_13_0 : 4;
    /* 13 */ u8 mUnk_13_4 : 4;
} Unk0206a944C;

typedef struct Unk0206a944 {
    /* 00 */ Unk0206549cB *mUnk_00;
    /* 04 */ Unk0206a318B *mUnk_04;
    /* 08 */ Unk020655e0B *mUnk_08;
    /* 0c */ Unk020655e0B *mUnk_0c;
    /* 10 */ u8 pad_10[0xa];
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u8 pad_1c[2];
    /* 1e */ u16 mUnk_1e;
    /* 20 */ Unk020b2bfc *mUnk_20;
    /* 24 */ u8 pad_24[4];
    /* 28 */ Unk02064824 *mUnk_28;
} Unk0206a944;

Unk020655e0B *func_0206a944(Unk0206a944 *a, Unk0206a318B *b);
