#pragma once

#include "types.h"
#include "main/code_02066e28.h"

struct Unk020687d0C {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ u8 pad_04[4];
    /* 08 */ u16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
};

struct Unk020687d0D {
    /* 00 */ u8 pad_00[0x14];
    /* 14 */ Unk020687d0C mUnk_14;
};

struct Unk020687d0B {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u8 pad_10[2];
    /* 12 */ u16 mUnk_12;
    /* 14 */ Unk020687d0C mUnk_14[16];
};

struct Unk02068b94B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x10];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u8 pad_20[0xc];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

void func_020687d0(PolygonEffect *a);
void func_02068b94(PolygonEffect *a);
void func_02068e78(void);
void func_02068f28(PolygonEffect *a);
