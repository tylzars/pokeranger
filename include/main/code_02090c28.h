#pragma once

#include "types.h"

struct Unk020f4734B;
struct YakumonoAnim;

typedef struct Unk020f4734 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Unk020f4734B *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ YakumonoAnim *mUnk_0c;
    /* 10 */ void *mUnk_10;
} Unk020f4734;

Unk020f4734 *func_02090c28(Unk020f4734 *tables);
Unk020f4734 *func_02090c44(Unk020f4734 *tables);

typedef struct YakumonoAnim {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} YakumonoAnim;
