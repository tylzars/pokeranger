#pragma once

#include "types.h"
#include "code_020ba6f4.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 BigNumberModPowReciprocal(BigNumber *result, BigNumber *base, BigNumber *exponent, BigNumber *modulus,
                              BigNumberPool *pool);

#ifdef __cplusplus
}
#endif
