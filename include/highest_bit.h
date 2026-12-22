#pragma once

#include "types.h"

#pragma thumb off
static s32 GetHighestBit(u32 a) {
    asm { clz a, a }
    return 31 - a;
}
#pragma thumb on
