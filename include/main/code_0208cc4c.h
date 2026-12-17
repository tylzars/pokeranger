#pragma once

#include "types.h"

typedef struct Unk020ea2ec {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[4];
} Unk020ea2ec;

typedef struct Unk020ea2f0 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ u8 pad_02[6];
} Unk020ea2f0;

extern Unk020ea2ec data_020ea2ec[];
extern Unk020ea2f0 data_020ea2f0[];

s32 func_0208cc4c(void *p, s32 q);
