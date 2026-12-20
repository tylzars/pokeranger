#pragma once

#include "types.h"
#include "main/code_02099bd8.h"

class UnkStruct_0209a610;

struct Unk0209a3a8 {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ Unk0209a610B mUnk_14;
    /* 0x20 */ Unk0209a610B mUnk_20;
    /* 0x2c */ s32 mUnk_2c;
    /* 0x30 */ s32 mUnk_30;
};

struct Unk0209a3a8B {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ const u8 *mUnk_04;
    /* 0x08 */ const u8 *mUnk_08;
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 mUnk_0d;
    /* 0x0e */ u8 pad_0e[0x2];
};

extern Unk0209a3a8B data_020ed664[];

void func_0209a3a8(UnkStruct_0209a610 *a, Unk0209a3a8 *b);
