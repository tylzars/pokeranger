#pragma once

#include "types.h"
#include "main/code_0201a5c8.h"
#include "main/code_020194b0.h"

struct Unk02019218 {
    /* 0x000 */ u8 pad_000[0x635];
    /* 0x635 */ u8 mUnk_635[1];
};

extern PlayStats *gPlayStats;

s32 func_02019218(PlayerRecord *a, u32 b);
s32 func_02019250(PlayerRecord *a, u32 b);
