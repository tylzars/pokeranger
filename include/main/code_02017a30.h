#pragma once

#include "types.h"

struct Unk02003260A;
class UnkStruct_02007bc4;

struct Unk02017a30B {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ UnkStruct_02007bc4 *mUnk_04;
    /* 0x08 */ u8 pad_08[6];
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u8 pad_10[0x54];
    /* 0x64 */ u8 mUnk_64;
    /* 0x65 */ u8 pad_65[0x3];
};

struct Unk02017a30 {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ Vec3 mUnk_04;
    /* 0x10 */ Vec3 mUnk_10;
    /* 0x1c */ u8 pad_1c[0x4];
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ Unk02017a30B mUnk_24[47];
    /* 0x133c */ u8 pad_133c[0x4];
};

s32 func_02017a30(Unk02017a30 *a, u32 b);
s32 func_02017a5c(Unk02017a30 *a, u32 b);
