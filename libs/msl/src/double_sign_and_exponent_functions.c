#include "double_sign_and_exponent_functions.h"

// Adds exponentDelta to the exponent field of value.
double ldexp(double value, int exponentDelta) {
    int highWord;
    int lowWord;
    int exponentField;

    if (__fpclassifyd(value) <= 2 || 0.0 == value) {
        return value;
    }
    highWord = *((int *) &value + 1);
    lowWord = *(int *) &value;
    exponentField = (highWord & DOUBLE_EXPONENT_MASK) >> 20;
    if (exponentField == 0) {
        if ((lowWord | (highWord & 0x7fffffff)) == 0) {
            return value;
        }
        value *= 18014398509481984.0;
        highWord = *((int *) &value + 1);
        exponentField = ((highWord & DOUBLE_EXPONENT_MASK) >> 20) - 54;
        if (exponentDelta < -50000) {
            return 1e-300 * value;
        }
    }
    if (exponentField == 0x7ff) {
        return value + value;
    }
    exponentField += exponentDelta;
    if (exponentField > 0x7fe) {
        return 1e300 * copysign(1e300, value);
    }
    if (exponentField > 0) {
        *((int *) &value + 1) = (highWord & 0x800fffff) | (exponentField << 20);
        return value;
    }
    if (exponentField <= -54) {
        if (exponentDelta > 50000) {
            return 1e300 * copysign(1e300, value);
        }
        return 1e-300 * copysign(1e-300, value);
    }
    exponentField += 54;
    *((int *) &value + 1) = (highWord & 0x800fffff) | (exponentField << 20);
    return value * 5.551115123125783e-17;
}

// Splits value into a fraction and the exponent count stored to *exponentOut.
double frexp(double value, int *exponentOut) {
    int absHigh;
    int highWord;
    int lowWord;

    highWord = *((int *) &value + 1);
    lowWord = *(int *) &value;
    absHigh = highWord & 0x7fffffff;
    *exponentOut = 0;
    if (absHigh >= DOUBLE_EXPONENT_MASK || (absHigh | lowWord) == 0) {
        return value;
    }
    if (absHigh < 0x100000) {
        value *= 18014398509481984.0;
        highWord = *((int *) &value + 1);
        absHigh = highWord & 0x7fffffff;
        *exponentOut = -54;
    }
    *exponentOut += (absHigh >> 20) - 1022;
    *((int *) &value + 1) = (highWord & 0x800fffff) | 0x3fe00000;
    return value;
}

// Clears the sign bit of value.
double fabs(double value) {
    *((u32 *) &value + 1) &= 0x7fffffff;
    return value;
}

// magnitude with the sign bit of sign.
double copysign(double magnitude, double sign) {
    __HI(magnitude) = (__HI(magnitude) & 0x7fffffff) | (__HI(sign) & 0x80000000);
    return magnitude;
}
