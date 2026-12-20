#pragma once

#include "types.h"

struct Unk020f4734B;
struct Unk020f4734E;

extern u8 data_020eb8bc[];
extern u8 data_020eb8d4[];
extern u8 data_020eb8e0[];
extern u8 data_020eb8ec[];
extern u8 data_020eb8fc[];

typedef struct Unk020f4734 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ Unk020f4734B *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ Unk020f4734E *mUnk_0c;
    /* 10 */ void *mUnk_10;
} Unk020f4734;

Unk020f4734 *func_02090c28(Unk020f4734 *a);
Unk020f4734 *func_02090c44(Unk020f4734 *a);

typedef struct Unk020f4734E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk020f4734E;
