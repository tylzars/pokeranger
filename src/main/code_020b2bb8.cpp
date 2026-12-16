#include "main/code_020b2bb8.h"

#pragma thumb on

s32 func_020b2bb8(Unk020b2bfc *a, s32 b, ...) {
    return func_020b2bd4(*(Unk020b2bfc **) &a, b * 2 - 1) - (b - 1);
}
