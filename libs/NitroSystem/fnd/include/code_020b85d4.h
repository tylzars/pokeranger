#pragma once

#include "types.h"
#include "code_020b9328.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 BigNumberModPowOdd(BigNumber *result, BigNumber *base, BigNumber *exponent, BigNumber *modulus, BigNumberPool *pool,
                       BigNumberReducer *given);

#ifdef __cplusplus
}
#endif
