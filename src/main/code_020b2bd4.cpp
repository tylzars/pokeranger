#include "main/code_020b2bd4.h"

#pragma thumb on

#pragma optimization_level 0
u32 func_020b2bd4(Unk020b2bfc *random, u32 limit, ...) {
    random->mUnk_04 *= RANDOM_MULTIPLIER;
    return (func_020b2bfc(random) * limit) >> 16;
}
