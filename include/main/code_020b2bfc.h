#pragma once

#include "types.h"

struct Unk020b2bfc {
    Unk020b2bfc() {}
    Unk020b2bfc(s32 a) {
        mUnk_00 = a;
        mUnk_04 = a;
    }

    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
};

u32 func_020b2bfc(Unk020b2bfc *a);
