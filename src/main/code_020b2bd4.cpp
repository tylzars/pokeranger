#include "main/code_020b2bd4.h"

#pragma thumb on

#pragma optimization_level 0
u32 RandomBelow(RandomState *random, u32 limit, ...) {
    random->mValue *= RANDOM_MULTIPLIER;
    return (NextRandom(random) * limit) >> 16;
}
