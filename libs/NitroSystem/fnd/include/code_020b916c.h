#pragma once

#include "types.h"
#include "code_020ba6f4.h"
#include "code_020b9328.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 BigNumberDivideDoubleWord(u32 high, u32 low, u32 divisor);
s32 BigNumberComputeReciprocal(BigNumber *result, BigNumberReciprocal *reciprocal, s32 bits, BigNumberPool *pool);

#ifdef __cplusplus
}
#endif
