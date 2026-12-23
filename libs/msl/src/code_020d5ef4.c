#include "code_020d5ef4.h"
#include "code_020d5fb0.h"

// Turns a double into rounded ASCII digits and a decimal exponent.
void ComputeDoubleDigits(DigitFormat *format, double value, DecimalDigits *decimal) {
    s32 digitCount;
    s32 i;

    digitCount = format->mDigitCount;
    DoubleToDigits(decimal, value);
    if (decimal->mDigits[0] > 9) {
        return;
    }
    if (digitCount > 32) {
        digitCount = 32;
    }
    DigitsRoundTo(decimal, digitCount);
    while (decimal->mDigitCount < digitCount) {
        decimal->mDigits[decimal->mDigitCount++] = 0;
    }
    decimal->mExponent = decimal->mExponent - (decimal->mDigitCount - 1);
    for (i = 0; i < decimal->mDigitCount; i++) {
        decimal->mDigits[i] += 0x30;
    }
}
