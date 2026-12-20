#include "main/code_0203f224.h"
#include "fixed_vector_math.h"
#include "main/code_0203f27c.h"
#include "main/code_02016f20.h"

// non-matching: regs, order: the byte load through mUnk_4b8 comes before the load of data_020f398c; r1, r2 and r5 hold
// different values; 6 words
s32 func_0203f224(UnkStruct_020346f0 *a, u32 b) {
    s32 r = func_0203f27c(a, b);
    u32 v;
    if (r == 0) {
        return 0;
    }
    v = data_020f398c->mUnk_08[a->mUnk_4b8->mUnk_02 + b * 20];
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
