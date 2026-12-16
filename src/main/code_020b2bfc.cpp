#include "main/code_020b2bfc.h"

#pragma thumb on

#pragma optimization_level 0
u32 func_020b2bfc(Unk020b2bfc *a) {
    a->mUnk_04 *= 0x5d588b65;
    return (a->mUnk_04 >> 16) & 0xffff;
}

#pragma thumb off
