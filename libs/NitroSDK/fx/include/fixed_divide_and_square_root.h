#pragma once

#include "types.h"
#include "registers.h"

typedef s32 fx32;
typedef s64 fx64;

#define DOT4_Q12(leftFirst, rightFirst, leftSecond, rightSecond, leftThird, rightThird, leftFourth, rightFourth)       \
    (((s64) (leftFirst) * (rightFirst) + (s64) (leftSecond) * (rightSecond) + (s64) (leftThird) * (rightThird) +       \
      (s64) (leftFourth) * (rightFourth)) >>                                                                           \
     12)

#ifdef __cplusplus
extern "C" {
#endif

s32 FX_DivS32(s32 numer, s32 denom);
void FX_DivAsync(fx32 numer, fx32 denom);
s32 FX_GetSqrtResult(void);
void FX_SqrtAsync(s32 value);
void FX_InvAsync(fx32 denom);
fx32 FX_GetDivResult(void);
fx64 FX_GetDivResultFx64c(void);
s32 ComputeInverseSqrt(s32 value);
s32 FX_Sqrt(s32 value);
s32 InvertFixed(s32 denom);
s32 DivideFixed(s32 numer, s32 denom);

#ifdef __cplusplus
}
#endif
