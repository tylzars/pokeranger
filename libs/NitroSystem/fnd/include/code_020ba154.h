#pragma once

#include "types.h"
#include "code_020b9328.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 BigNumberDivide(BigNumber *quotient, BigNumber *remainder, BigNumber *dividend, BigNumber *divisor,
                    BigNumberPool *pool);

#ifdef __cplusplus
}
#endif
