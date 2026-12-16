#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0202a140.h"
#include "main/code_02063924.h"

struct Unk02063384 {
    /* 000 */ u8 pad_000[0x38];
    /* 038 */ s32 mUnk_038;
    /* 03c */ s32 mUnk_03c;
    /* 040 */ s32 mUnk_040;
    /* 044 */ s32 mUnk_044;
    /* 048 */ u8 pad_048[0x10];
    /* 058 */ Unk02063b84 *mUnk_058;
    /* 05c */ Unk02063b84 *mUnk_05c;
    /* 060 */ Unk020295fc *mUnk_060[2];
    /* 068 */ Unk020295fc *mUnk_068[2];
    /* 070 */ Unk02063b84 *mUnk_070;
    /* 074 */ Unk02063924 *mUnk_074[15];
    /* 0b0 */ Unk02063b84 *mUnk_0b0[15];
    /* 0ec */ Unk02063b84 *mUnk_0ec[5];
    /* 100 */ u8 pad_100[9];
    /* 109 */ u8 mUnk_109;
    /* 10a */ u8 pad_10a[0x12];
    /* 11c */ s16 mUnk_11c;
    /* 11e */ s16 mUnk_11e;
    /* 120 */ s32 mUnk_120;
    /* 124 */ s32 mUnk_124;
    /* 128 */ u8 pad_128[4];
    /* 12c */ s32 mUnk_12c;
};

void func_02063384(Unk02063384 *a);
