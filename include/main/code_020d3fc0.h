#pragma once

#include "types.h"
#include "code_020d5044.h"

struct FormattedDigits {
    /* 0x00 */ u8 mSign;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ s16 mExponent;
    /* 0x04 */ u8 mDigitCount;
    /* 0x05 */ u8 mDigits[35];
};

void RoundDecimal(FormattedDigits *number, s32 keep);

u8 *FormatInteger(s32 value, u8 *bufferEnd, FmtSpec spec);
u8 *FormatLongLong(s64 value, u8 *bufferEnd, FmtSpec spec);

struct DigitOptions {
    /* 0x00 */ u8 mUnk_00;
    /* 0x02 */ s16 mDigitCount;
};

extern "C" void ComputeDoubleDigits(DigitOptions *a, double b, FormattedDigits *c);
u8 *FormatHexDouble(double value, u8 *bufferEnd, FmtSpec spec);

u8 *FormatDouble(double value, u8 *bufferEnd, FmtSpec spec);
