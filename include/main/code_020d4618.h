#pragma once

#include "types.h"
#include "code_020d5044.h"

struct Unk020d4618 {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ s16 mUnk_02;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05[35];
};

void RoundDecimal(Unk020d4618 *number, s32 keep);

u8 *FormatInteger(s32 value, u8 *bufferEnd, Unk020d4de0 spec);
u8 *FormatLongLong(s64 value, u8 *bufferEnd, Unk020d4de0 spec);

struct Unk020d4738 {
    /* 0x00 */ u8 mUnk_00;
    /* 0x02 */ s16 mUnk_02;
};

extern const char gUpperNegInfText[];
extern const char gLowerNegInfText[];
extern const char gUpperInfText[];
extern const char gLowerInfText[];
extern const char gUpperNegNanText[];
extern const char gLowerNegNanText[];
extern const char gUpperNanText[];
extern const char gLowerNanText[];

extern "C" void func_020d5ef4(Unk020d4738 *a, double b, Unk020d4618 *c);
u8 *FormatHexDouble(double value, u8 *bufferEnd, Unk020d4de0 spec);
