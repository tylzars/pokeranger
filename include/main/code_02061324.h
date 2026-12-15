#pragma once

#include "types.h"

struct Unk02061324 {
    /* 00 */ u8 pad_00[0x11];
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 pad_18[4];
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
};

void func_02061324(Unk02061324 *a, s32 b);
void func_02061344(Unk02061324 *a, s32 b);
