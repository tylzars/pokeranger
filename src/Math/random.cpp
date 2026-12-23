#include "Math/random.h"
#include "Math/random_next.h"
#include "Math/random_below.h"

#pragma optimization_level 0

u32 NextRandom(RandomState *random) {
    random->mValue *= RANDOM_MULTIPLIER;
    return (random->mValue >> 16) & 0xffff;
}

u32 RandomBelow(RandomState *random, u32 limit, ...) {
    random->mValue *= RANDOM_MULTIPLIER;
    return (NextRandom(random) * limit) >> 16;
}

// Random value from -(limit - 1) to limit - 1
s32 RandomSigned(RandomState *random, s32 limit, ...) {
    return RandomBelow(random, limit * 2 - 1) - (limit - 1);
}
