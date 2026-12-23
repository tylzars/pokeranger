#pragma once

#include "types.h"

typedef struct DecimalDigits {
    /* 00 */ u8 mSign[2];
    /* 02 */ s16 mExponent;
    /* 04 */ u8 mDigitCount;
    /* 05 */ u8 mDigits[0x20];
} DecimalDigits;

typedef struct DigitFormat {
    /* 00 */ u8 mUnk_00[2];
    /* 02 */ s16 mDigitCount;
} DigitFormat;

#ifdef __cplusplus
extern "C" {
#endif

void ComputeDoubleDigits(DigitFormat *format, double value, DecimalDigits *decimal);
void DoubleToDigits(DecimalDigits *out, double x);
void DigitsPowerOfTwo(DecimalDigits *out, s32 exponent);
void DigitsFromString(DecimalDigits *out, const char *str, s16 exponent);
void DigitsMultiply(DecimalDigits *out, const DecimalDigits *firstFactor, const DecimalDigits *secondFactor);
void DigitsFromU64(DecimalDigits *out, u64 value);
void DigitsRoundTo(DecimalDigits *out, s32 digitCount);
void DigitsIncrement(DecimalDigits *out, s32 digitCount);
s32 DigitsRoundCompare(const DecimalDigits *out, s32 digitCount);
u32 CountLowZeroBits(u32 x, ...);

#ifdef __cplusplus
}
#endif
