#include "main/code_020b2bb8.h"

#pragma thumb on
#pragma optimization_level 0

// Random value from -(limit - 1) to limit - 1
s32 RandomSigned(RandomState *random, s32 limit, ...) {
    return RandomBelow(random, limit * 2 - 1) - (limit - 1);
}
