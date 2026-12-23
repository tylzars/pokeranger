#pragma once

#include "code_020d5ef4.h"

#ifdef __cplusplus
extern "C" {
#endif

void DoubleToDigits(DecimalDigits *out, double x);
void DigitsPowerOfTwo(DecimalDigits *out, s32 e);
void DigitsFromString(DecimalDigits *out, const char *source, s16 e);
void DigitsMultiply(DecimalDigits *out, DecimalDigits *a, DecimalDigits *b);
void DigitsFromU64(DecimalDigits *out, u64 v);
void DigitsRoundTo(DecimalDigits *out, s32 n);
void DigitsIncrement(DecimalDigits *out, s32 n);
s32 DigitsRoundCompare(DecimalDigits *out, s32 n);
u32 CountLowZeroBits(u32 x, ...);

#ifdef __cplusplus
}
#endif
