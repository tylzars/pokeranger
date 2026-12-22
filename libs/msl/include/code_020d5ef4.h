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

#ifdef __cplusplus
}
#endif
