#include "main/code_0203f224.h"
#include "fixed_vector_math.h"
#include "main/code_0203f27c.h"
#include "main/code_02016f20.h"

// non-matching: regs, order: from +0x14 the load of data_020f398c (ldr r1, [r1, #0]) before the load through mUnk_4b8
// (ldr r1, [r5, r1]) vs the mUnk_4b8 byte load first; the add at +0x26: r1, r1, r5 vs r1, r5, r1; 5 words differ
s32 func_0203f224(UnkStruct_020346f0 *a, u32 b) {
    s32 r = func_0203f27c(a, b);
    u32 v;
    if (r == 0) {
        return 0;
    }
    v = (a->mUnk_4b8->mUnk_02 + data_020f398c->mUnk_08)[b * 20];
    if (v == 0) {
        return 0;
    }
    r = FX_DivS32(v * r, 100);
    if (b != 1) {
        r *= 10;
    }
    if (r == 0) {
        r = 1;
    }
    return r;
}
