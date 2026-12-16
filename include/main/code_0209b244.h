#pragma once

#include "types.h"
#include "main/code_0209b1a4.h"
#include "main/code_02003260.h"

struct Unk0209b244B {
    /* 000 */ u8 pad_000[0xc];
    /* 00c */ u32 mUnk_0c;
    /* 010 */ u8 pad_010[0x4];
    /* 014 */ u32 *mUnk_14;
    /* 018 */ u8 pad_018[4];
    /* 01c */ u32 *mUnk_1c;
    /* 020 */ u32 mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 mUnk_28;
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ u8 pad_034[0x108];
    /* 13c */ s32 mUnk_13c;
    /* 140 */ u8 pad_140[0x10];
    /* 150 */ s32 mUnk_150;
    /* 154 */ Unk02003260G mUnk_154;
};

void func_0209b244(Unk0209b1a4 *a, Unk0209b244B *b, s32 c);
