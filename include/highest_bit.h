#pragma once

#include "types.h"

#pragma thumb off
static s32 GetHighestBit(u32 value) {
    asm { clz value, value }
    return 31 - value;
}
#pragma thumb on
