#include "main/code_020194b0.h"

u32 func_020194f4(Unk020194b0 *a) {
    u32 v = a->mUnk_000;
    if (v == 0) {
        return 0xc1;
    }
    if (v == 1) {
        return 0xbf;
    }
    return 0;
}

void Unk020194b0::func_020194d4(u32 b, u32 c) {
    if (b != 0) {
        b &= 0xffff;
        if (b != 0) {
            mUnk_424[b] = c;
        }
    }
}

u32 Unk020194b0::func_020194b0(u32 b) {
    if (b != 0) {
        b &= 0xffff;
        if (b != 0) {
            return mUnk_424[b];
        }
    }
    return 0;
}
