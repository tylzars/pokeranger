#pragma once

#include "types.h"

typedef struct Unk02066ea4 {
    /* 000 */ u8 pad_000[0x30];
    /* 030 */ s32 mUnk_30;
    /* 034 */ u8 mUnk_34;
    /* 035 */ u8 pad_035[0x140 - 0x35];
} Unk02066ea4;

Unk02066ea4 *func_02066ea4(Unk02066ea4 *p, s32 q);
