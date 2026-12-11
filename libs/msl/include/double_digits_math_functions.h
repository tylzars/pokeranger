#pragma once

#include "types.h"

#define DOUBLE_EXPONENT_MASK 0x7ff00000

#define DOUBLE_HIGH_MANTISSA_MASK 0xfffff

// Classifies the exponent field of value as 1 to 5.
static inline int __fpclassifyd(double value) {
    int exponentBits = *((int *) &value + 1) & DOUBLE_EXPONENT_MASK;

    switch (exponentBits) {
        case DOUBLE_EXPONENT_MASK:
            if ((*((int *) &value + 1) & DOUBLE_HIGH_MANTISSA_MASK) != 0 || *(int *) &value != 0) {
                return 1;
            }
            return 2;
        case 0:
            if ((*((int *) &value + 1) & DOUBLE_HIGH_MANTISSA_MASK) != 0 || *(int *) &value != 0) {
                return 5;
            }
            return 3;
    }
    return 4;
}

#ifdef __cplusplus
extern "C" {
#endif

double fabs(double value);
double frexp(double value, int *exponentOut);
double ldexp(double value, int exponentDelta);

#ifdef __cplusplus
}
#endif
