#pragma once

#include "types.h"
#include "main/code_020346f0.h"

struct Unk0203f27cC {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 pad_08[3];
    /* 0x0b */ u8 mUnk_0b;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 mUnk_0e;
    /* 0x0f */ u8 mUnk_0f;
    /* 0x10 */ u8 mUnk_10;
    /* 0x11 */ u8 mUnk_11;
};

struct Unk0203f27cB {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ Unk0203f27cC *mUnk_38;
};

u32 func_0203f27c(UnkStruct_020346f0 *a, u32 b);
