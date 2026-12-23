#include "double_to_decimal_digits.h"
#include "double_sign_and_exponent_functions.h"

u32 CountLowZeroBits(u32 x, ...) {
    u8 *bytePtr;
    u32 count;
    if (x != 0) {
        bytePtr = (u8 *) (&x);
        count = 0;
        while (*bytePtr == 0) {
            bytePtr++;
            count += 8;
        }

        *bytePtr = ~(*bytePtr);
        if (*bytePtr & 1) {
            do {
                count++;
                *bytePtr >>= 1;
            } while (*bytePtr & 1);
        }
        return count;
    }
    return 32;
}

s32 DigitsRoundCompare(const DecimalDigits *out, s32 digitCount) {
    const u8 *digit;
    const u8 *end;
    digit = out->mDigits + digitCount;
    if (*digit > 5) {
        return 1;
    }
    if (*digit < 5) {
        return -1;
    }
    end = out->mDigits + out->mDigitCount;
    digit++;
    while (digit < end) {
        if (*digit != 0) {
            return 1;
        }
        digit++;
    }
    return (out->mDigits[digitCount - 1] & 1) ? 1 : -1;
}

void DigitsIncrement(DecimalDigits *out, s32 digitCount) {
    u8 *first;
    u8 *digit;
    u8 z;

    first = out->mDigits;
    digit = first + digitCount - 1;
    z = 0;
    for (;;) {
        if (*digit < 9) {
            *digit = *digit + 1;
            return;
        }
        if (digit == first) {
            *digit = 1;
            out->mExponent++;
            return;
        }
        *digit-- = z;
    }
}

void DigitsRoundTo(DecimalDigits *out, s32 digitCount) {
    s32 comparison;

    if (digitCount <= 0) {
        return;
    }
    if (digitCount >= out->mDigitCount) {
        return;
    }
    comparison = DigitsRoundCompare(out, digitCount);
    out->mDigitCount = digitCount;
    if (comparison < 0) {
        return;
    }
    DigitsIncrement(out, digitCount);
}

void DigitsFromU64(DecimalDigits *out, u64 value) {
    u8 *first;
    u8 *last;
    u8 digit;
    u8 index;

    out->mSign[0] = 0;
    out->mDigitCount = 0;
    while (value != 0) {
        index = out->mDigitCount;
        out->mDigitCount++;
        out->mDigits[index] = value % 10;
        value /= 10;
    }
    first = out->mDigits;
    last = first + out->mDigitCount - 1;
    while (first < last) {
        digit = *first;
        *first = *last;
        *last = digit;
        first++;
        last--;
    }
    out->mExponent = out->mDigitCount - 1;
}

void DigitsMultiply(DecimalDigits *out, const DecimalDigits *firstFactor, const DecimalDigits *secondFactor) {
    u8 buf[0x44];
    u32 acc;
    s32 column;
    u8 *digit;
    u8 *end;
    s32 i;
    s32 lo;
    s32 k;
    s32 termCount;
    const u8 *pa;
    const u8 *pb;
    acc = 0;
    column = firstFactor->mDigitCount + secondFactor->mDigitCount - 1;
    digit = buf + column + 1;
    end = digit;
    out->mSign[0] = 0;
    for (; column > 0; column--) {
        lo = secondFactor->mDigitCount - 1;
        k = column - lo - 1;
        if (k < 0) {
            k = 0;
            lo = column - 1;
        }
        pa = firstFactor->mDigits + k;
        pb = secondFactor->mDigits + lo;
        termCount = lo + 1;
        i = firstFactor->mDigitCount - k;
        if (termCount > i) {
            termCount = i;
        }
        for (; termCount > 0; termCount--, pa++, pb--) {
            acc += *pa * *pb;
        }

        *--digit = acc % 10;
        acc /= 10;
    }
    out->mExponent = firstFactor->mExponent + secondFactor->mExponent;
    if (acc != 0) {
        *--digit = acc;
        out->mExponent++;
    }
    i = 0;
    while (i < 32 && digit < end) {
        out->mDigits[i] = *digit;
        i++;
        digit++;
    }

    out->mDigitCount = i;
    if (digit >= end) {
        return;
    }
    if (*digit < 5) {
        return;
    }
    if (*digit == 5) {
        u8 *rest = digit + 1;
        while (rest < end) {
            if (*rest != 0) {
                goto up;
            }
            rest++;
        }

        if ((digit[-1] & 1) == 0) {
            return;
        }
    }
up:
    DigitsIncrement(out, out->mDigitCount);
}

void DigitsFromString(DecimalDigits *out, const char *str, s16 exponent) {
    const u8 *source = (const u8 *) str;
    s32 count;
    const u8 *next;
    u32 roundChar;
    u32 restChar;
    out->mExponent = exponent;
    out->mSign[0] = 0;
    count = 0;
    while (count < 32 && *source != 0) {
        out->mDigits[count++] = *(source++) - '0';
    }

    out->mDigitCount = count;
    if (*source == 0) {
        return;
    }
    if (*source < 5) {
        return;
    }
    roundChar = *source;
    if (roundChar <= 5) {
        next = source;
        next += 1;
        source = next;
        restChar = *source;
        if (restChar != 0) {
            do {
                if (restChar != '0') {
                    goto up;
                }
                source++;
            } while ((restChar = *source) != 0);
        }
        if ((out->mDigits[count - 1] & 1) == 0) {
            return;
        }
    }
up:
    DigitsIncrement(out, out->mDigitCount);
}

void DigitsPowerOfTwo(DecimalDigits *out, s32 exponent) {
    DecimalDigits factor;
    DecimalDigits copy;

    switch (exponent) {
        case -64:
            DigitsFromString(out, "542101086242752217003726400434970855712890625", -20);
            return;
        case -53:
            DigitsFromString(out, "11102230246251565404236316680908203125", -16);
            return;
        case -32:
            DigitsFromString(out, "23283064365386962890625", -10);
            return;
        case -16:
            DigitsFromString(out, "152587890625", -5);
            return;
        case -8:
            DigitsFromString(out, "390625", -3);
            return;
        case -7:
            DigitsFromString(out, "78125", -3);
            return;
        case -6:
            DigitsFromString(out, "15625", -2);
            return;
        case -5:
            DigitsFromString(out, "3125", -2);
            return;
        case -4:
            DigitsFromString(out, "625", -2);
            return;
        case -3:
            DigitsFromString(out, "125", -1);
            return;
        case -2:
            DigitsFromString(out, "25", -1);
            return;
        case -1:
            DigitsFromString(out, "5", -1);
            return;
        case 0:
            DigitsFromString(out, "1", 0);
            return;
        case 1:
            DigitsFromString(out, "2", 0);
            return;
        case 2:
            DigitsFromString(out, "4", 0);
            return;
        case 3:
            DigitsFromString(out, "8", 0);
            return;
        case 4:
            DigitsFromString(out, "16", 1);
            return;
        case 5:
            DigitsFromString(out, "32", 1);
            return;
        case 6:
            DigitsFromString(out, "64", 1);
            return;
        case 7:
            DigitsFromString(out, "128", 2);
            return;
        case 8:
            DigitsFromString(out, "256", 2);
            return;
    }
    DigitsPowerOfTwo(&factor, (exponent + (s32) ((u32) (exponent & 0x80000000) >> 31)) >> 1);
    DigitsMultiply(out, &factor, &factor);
    if (exponent & 1) {
        copy = *out;
        if (exponent > 0) {
            DigitsFromString(&factor, "2", 0);
        } else {
            DigitsFromString(&factor, "5", -1);
        }
        DigitsMultiply(out, &copy, &factor);
    }
}

static inline int CountLowZeroMantissaBits(double value) {
    u32 *words = (u32 *) &value;

    if (words[0] != 0) {
        return CountLowZeroBits(words[0]);
    }
    return CountLowZeroBits(words[1] | 0x100000) + 32;
}

void DoubleToDigits(DecimalDigits *out, double x) {
    DecimalDigits mantissaDigits;
    DecimalDigits powerDigits;
    int binaryExponent;
    double mantissa;
    u8 sign;
    int zeroBits;
    int shift;

    sign = (__HI(x) & 0x80000000) != 0;
    if (x == 0.0) {
        out->mSign[0] = sign;
        out->mExponent = 0;
        out->mDigitCount = 1;
        out->mDigits[0] = 0;
        return;
    }
    if (__fpclassifyd(x) <= FP_INFINITE) {
        out->mSign[0] = sign;
        out->mExponent = 0;
        out->mDigitCount = 1;
        out->mDigits[0] = __fpclassifyd(x) == FP_NAN ? 'N' : 'I';
        return;
    }
    if (sign) {
        x = 0.0 - x;
    }
    mantissa = frexp(x, &binaryExponent);
    zeroBits = CountLowZeroMantissaBits(mantissa);
    shift = 53 - zeroBits;
    DigitsPowerOfTwo(&powerDigits, binaryExponent - shift);
    DigitsFromU64(&mantissaDigits, ldexp(mantissa, shift));
    DigitsMultiply(out, &mantissaDigits, &powerDigits);
    out->mSign[0] = sign;
}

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
