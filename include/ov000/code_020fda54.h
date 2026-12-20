#pragma once

#include "types.h"
#include "ov000/unk_types.h"
#include "registers.h"

static inline void func_ov000_020fdf3c_inline(u32 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = (a >> 3) | (d << 26) | 0x40000000 | (c << 20) | (b << 23) | (e << 16) | 0x20000000;
}
