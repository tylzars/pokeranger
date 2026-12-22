#include "main/code_02007230.h"
#include "registers.h"

#pragma thumb off

static inline void func_02007230_inline(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    reg_G3_POLYGON_ATTR = (b << 4) | a | (c << 6) | f | (d << 24) | (e << 16);
}

void func_02007230(Unk02007230 *a, Unk02007230 *b, u32 c) {
    if (b->mUnk_00 != 0) {
        func_02007230_inline(a->mUnk_04 = b->mUnk_04, a->mUnk_08 = b->mUnk_08, a->mUnk_0c = b->mUnk_0c, a->mUnk_10 = c,
                             a->mUnk_14 = b->mUnk_14, a->mUnk_18 = b->mUnk_18);
        a->mUnk_00 = 1;
    } else if (a->mUnk_00 != 0) {
        func_02007230_inline(a->mUnk_04, a->mUnk_08, a->mUnk_0c, a->mUnk_10 = c, a->mUnk_14, a->mUnk_18);
    } else {
        func_02007230_inline(0, 0, 3, a->mUnk_10 = c, 0x1e, 0);
    }
}
