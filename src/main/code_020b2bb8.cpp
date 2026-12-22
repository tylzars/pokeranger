#include "main/code_020b2bb8.h"

#pragma thumb on

// Random value from -(limit - 1) to limit - 1
s32 func_020b2bb8(Unk020b2bfc *random, s32 limit, ...) {
    return func_020b2bd4(*(Unk020b2bfc **) &random, limit * 2 - 1) - (limit - 1);
}
