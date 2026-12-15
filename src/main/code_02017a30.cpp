#include "main/code_02017a30.h"

s32 func_02017a5c(Unk02017a30 *a, u32 b) {
    if (b < a->mUnk_20) {
        s32 r = 0;
        if (a->mUnk_24[b].mUnk_00 == 1) {
            if (a->mUnk_24[b].mUnk_0e == 0xff00) {
                r = 1;
            }
        }
        return r;
    }
    return 0;
}

s32 func_02017a30(Unk02017a30 *a, u32 b) {
    if (b < a->mUnk_20) {
        s32 r = 0;
        if (a->mUnk_24[b].mUnk_00 == 1) {
            if (a->mUnk_24[b].mUnk_0e == 0xff02) {
                r = 1;
            }
        }
        return r;
    }
    return 0;
}
