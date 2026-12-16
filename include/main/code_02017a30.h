#pragma once

#include "types.h"

struct Unk02003260A;
class UnkStruct_02007bc4;

struct Unk02017a30C {
    /* 0x00 */ Unk02017a30C *mUnk_00;
    /* 0x04 */ Unk02017a30C *mUnk_04;
    /* 0x08 */ u32 mUnk_08;
    /* 0x0c */ Vec3 mUnk_0c;
    /* 0x18 */ s32 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ u8 mUnk_20;
    /* 0x21 */ u8 pad_21[0x3];
};

struct Unk02017a30B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ UnkStruct_02007bc4 *mUnk_04;
    /* 0x08 */ u8 pad_08[6];
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ Unk02017a30C *mUnk_14;
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ u8 mUnk_1c;
    /* 0x1d */ u8 pad_1d[0x3];
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ Vec3 mUnk_24;
    /* 0x30 */ u8 mUnk_30;
    /* 0x31 */ u8 mUnk_31;
    /* 0x32 */ u8 mUnk_32;
    /* 0x33 */ u8 pad_33[0x9];
    /* 0x3c */ s32 mUnk_3c;
    /* 0x40 */ u8 pad_40[0x24];
    /* 0x64 */ u8 mUnk_64;
    /* 0x65 */ u8 mUnk_65;
    /* 0x66 */ u8 pad_66[0x2];
};

struct Unk02017a30 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Vec3 mUnk_04;
    /* 0x10 */ Vec3 mUnk_10;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ Unk02017a30B mUnk_24[24];
    /* 0x9e4 */ s32 mUnk_9e4;
    /* 0x9e8 */ s32 mUnk_9e8;
    /* 0x9ec */ s32 mUnk_9ec;
    /* 0x9f0 */ s32 mUnk_9f0;
    /* 0x9f4 */ s32 mUnk_9f4;
    /* 0x9f8 */ s16 mUnk_9f8;
    /* 0x9fa */ s16 mUnk_9fa;
    /* 0x9fc */ s32 mUnk_9fc;
    /* 0xa00 */ Unk02017a30C mUnk_a00[64];
    /* 0x1300 */ s8 mUnk_1300[64];
};

s32 func_02017a30(Unk02017a30 *a, u32 b);
s32 func_02017a5c(Unk02017a30 *a, u32 b);
