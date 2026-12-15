#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk02007354 {
    /* 0x0 */ u8 pad_00[4];
    /* 0x4 */ Unk02007354 *mUnk_04;
    /* 0x8 */ Unk02007354 *mUnk_08;
};

void func_02007354(Unk02007354 *a);
