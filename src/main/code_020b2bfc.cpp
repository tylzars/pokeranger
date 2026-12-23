#include "main/code_020b2bfc.h"

#pragma thumb on

#pragma optimization_level 0
u32 NextRandom(RandomState *random) {
    random->mValue *= RANDOM_MULTIPLIER;
    return (random->mValue >> 16) & 0xffff;
}

#pragma thumb off
