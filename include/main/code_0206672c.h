#pragma once

#include "types.h"

typedef struct Unk020f4590 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x4];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
} Unk020f4590;

typedef struct Unk020f4594 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x20];
} Unk020f4594;

extern Unk020f4590 data_020f4590[];
extern Unk020f4594 data_020f4594[];

s32 func_0206672c(s32 p);
void func_02066744(s32 p, s32 q);
s32 func_0206675c(s32 p);
