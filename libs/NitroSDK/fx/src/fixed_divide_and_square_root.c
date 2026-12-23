#include "fixed_divide_and_square_root.h"

s32 DivideFixed(s32 numer, s32 denom) {
    FX_DivAsync(numer, denom);
    return FX_GetDivResult();
}

s32 InvertFixed(s32 denom) {
    FX_InvAsync(denom);
    return FX_GetDivResult();
}

// Square root of a 20.12 value, 0 for values that are not positive.
s32 FX_Sqrt(s32 value) {
    if (value > 0) {
        reg_CP_SQRTCNT = 1;
        reg_CP_SQRT_PARAM = (u64) value << 32;
        return FX_GetSqrtResult();
    }
    return 0;
}

s32 ComputeInverseSqrt(s32 value) {
    s64 inverse;

    if (value > 0) {
        FX_InvAsync(value);
        FX_SqrtAsync(value);
        inverse = FX_GetDivResultFx64c();
        while (reg_CP_SQRTCNT & REG_CP_SQRTCNT_BUSY_MASK) {
        }
        return (s64) (inverse * (u64) reg_CP_SQRT_RESULT + 0x20000000000LL) >> 42;
    }
    return 0;
}

// Waits for the divider and returns the raw 64-bit quotient.
s64 FX_GetDivResultFx64c(void) {
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    return (s64) reg_CP_DIV_RESULT;
}

// Waits for the divider and returns the quotient rounded to 20.12.
s32 FX_GetDivResult(void) {
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    return ((s64) reg_CP_DIV_RESULT + 0x80000) >> 20;
}

// Starts 1.0 / denom on the divider without waiting.
void FX_InvAsync(s32 denom) {
    reg_CP_DIVCNT = 1;
    reg_CP_DIV_NUMER = 0x100000000000ULL;
    reg_CP_DIV_DENOM = (u32) denom;
}

void FX_SqrtAsync(s32 value) {
    if (value > 0) {
        reg_CP_SQRTCNT = 1;
        reg_CP_SQRT_PARAM = (u64) value << 32;
    } else {
        reg_CP_SQRTCNT = 1;
        reg_CP_SQRT_PARAM = 0;
    }
}

// Waits for the square root unit and returns the result rounded to 20.12.
s32 FX_GetSqrtResult(void) {
    while (reg_CP_SQRTCNT & REG_CP_SQRTCNT_BUSY_MASK) {
    }
    return (reg_CP_SQRT_RESULT + 0x200) >> 10;
}

// Starts numer / denom on the divider without waiting.
void FX_DivAsync(s32 numer, s32 denom) {
    reg_CP_DIVCNT = 1;
    reg_CP_DIV_NUMER = (u64) (u32) numer << 32;
    reg_CP_DIV_DENOM = (u32) denom;
}

// Integer division on the divider.
s32 FX_DivS32(s32 numer, s32 denom) {
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = numer;
    reg_CP_DIV_DENOM = (u32) denom;
    while (reg_CP_DIVCNT & REG_CP_DIVCNT_BUSY_MASK) {
    }
    return reg_CP_DIV_RESULT_L;
}
