#include "main/code_0203f224.h"
#include "fixed_vector_math.h"
#include "main/code_0203f27c.h"
#include "main/code_02016f20.h"

// State time for one hit type, scaled by this object's rate for it; 0 for no effect.
s32 UnkStruct_020346f0::func_0203f224(u32 b) {
    s32 r = func_0203f27c(b);
    u32 v;
    if (r == 0) {
        return 0;
    }
    enum Unk0203f224A { Unk0203f224A_0 };
    Unk0203f224A k = (Unk0203f224A) mUnk_4b8->mUnk_02;
    v = (data_020f398c->mUnk_08 + k)[b * 20];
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
