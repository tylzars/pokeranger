#pragma once

#include "types.h"

typedef struct Unk02095a88 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ u8 mUnk_04[12];
} Unk02095a88;

u8 *func_02095a88(Unk02095a88 *p, s32 q, s32 r);
