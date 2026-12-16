#pragma once

#include "types.h"

struct Unk02003260A;
class UnkStruct_02007bc4;

struct Unk02017a30B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ UnkStruct_02007bc4 *mUnk_04;
    /* 0x08 */ u8 pad_08[6];
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1c */ u8 mUnk_1c;
    /* 0x1d */ u8 pad_1d[0x3];
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u32 mUnk_28;
    /* 0x2c */ u32 mUnk_2c;
    /* 0x30 */ u8 pad_30[0x1];
    /* 0x31 */ u8 mUnk_31;
    /* 0x32 */ u8 pad_32[0x32];
    /* 0x64 */ u8 mUnk_64;
    /* 0x65 */ u8 mUnk_65;
    /* 0x66 */ u8 pad_66[0x2];
};

struct Unk02017a30C {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ Vec3 mUnk_0c;
    /* 0x18 */ u8 pad_18[0xc];
};

struct Unk02017a30 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Vec3 mUnk_04;
    /* 0x10 */ Vec3 mUnk_10;
    /* 0x1c */ u8 pad_1c[0x4];
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ Unk02017a30B mUnk_24[24];
    /* 0x9e4 */ s32 mUnk_9e4;
    /* 0x9e8 */ s32 mUnk_9e8;
    /* 0x9ec */ s32 mUnk_9ec;
    /* 0x9f0 */ s32 mUnk_9f0;
    /* 0x9f4 */ s32 mUnk_9f4;
    /* 0x9f8 */ s16 mUnk_9f8;
    /* 0x9fa */ u8 pad_9fa[0x6];
    /* 0xa00 */ Unk02017a30C mUnk_a00[64];
    /* 0x1300 */ u8 pad_1300[0x40];
};

s32 func_02017a30(Unk02017a30 *a, u32 b);
s32 func_02017a5c(Unk02017a30 *a, u32 b);
