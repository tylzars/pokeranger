#pragma once

#include "types.h"

struct Unk0202c654 {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 mLastStaggerNumber;
    /* 0x1c */ s32 mOddStaggerCount;
    /* 0x20 */ s32 mEvenStaggerCount;
};

s32 AllocStaggerNumber(Unk0202c654 *list);
