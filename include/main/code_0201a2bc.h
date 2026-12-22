#pragma once

#include "types.h"

struct Unk0201a2bcB {
    /* 0x0 */ u32 mUnk_00;
    /* 0x4 */ u32 mUnk_04;
};

struct Unk0201a2bc {
    /* 0x00 */ u8 pad_00[0x7c];
    /* 0x7c */ Unk0201a2bcB mUnk_7c[1];
};

u64 GetStat64(Unk0201a2bc *stats, u32 statId);
