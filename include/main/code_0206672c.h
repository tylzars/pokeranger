#pragma once

#include "types.h"

typedef struct Unk020f4590 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x8];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10[0xc];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ u8 pad_20[0x4];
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
