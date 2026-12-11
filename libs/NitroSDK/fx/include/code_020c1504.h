#pragma once

#include "registers.h"
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void FX_DivAsync(s32 numer, s32 denom);
s32 FX_GetSqrtResult(void);
void FX_SqrtAsync(s32 a);
void FX_InvAsync(s32 denom);
s32 FX_GetDivResult(void);
s64 FX_GetDivResultFx64c(void);
s32 ComputeInverseSqrt(s32 a);
s32 FX_Sqrt(s32 value);

#ifdef __cplusplus
}
#endif
