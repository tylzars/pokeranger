#pragma once

#include "types.h"

struct Unk020d4618 {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ s16 mUnk_02;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05[35];
};

void func_020d4618(Unk020d4618 *a, s32 b);

struct Unk020d4de0 {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_12;
};

u8 *func_020d4de0(s32 a, u8 *b, Unk020d4de0 c);
u8 *func_020d4af8(s64 a, u8 *b, Unk020d4de0 c);

struct Unk020d4738 {
    /* 0x00 */ u8 mUnk_00;
    /* 0x02 */ s16 mUnk_02;
};

extern const u8 data_020f14ac[];
extern const u8 data_020f14b4[];
extern const u8 data_020f14bc[];
extern const u8 data_020f14c0[];
extern const u8 data_020f14c4[];
extern const u8 data_020f14cc[];
extern const u8 data_020f14d4[];
extern const u8 data_020f14d8[];
extern const u8 data_020f14dc[];

extern "C" void func_020d5ef4(Unk020d4738 *a, double b, Unk020d4618 *c);
u8 *func_020d4738(double a, u8 *b, Unk020d4de0 c);
