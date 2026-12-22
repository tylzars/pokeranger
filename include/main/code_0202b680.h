#pragma once

#include "types.h"

struct Unk0202b680 {
    /* 0x0 */ u8 pad_00[8];
    /* 0x8 */ u32 mCharsBlock;
};

u32 GetBgCharsBlock(Unk0202b680 *background);
