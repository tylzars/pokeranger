#include "main/code_020b2bd4.h"

#pragma thumb on

#pragma optimization_level 0
u32 func_020b2bd4(Unk020b2bfc *a, u32 b, ...) {
    a->mUnk_04 *= 0x5d588b65;
    return (func_020b2bfc(a) * b) >> 16;
}
