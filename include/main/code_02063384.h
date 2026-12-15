#pragma once

#include "types.h"
#include "main/code_020295fc.h"
#include "main/code_0202a140.h"

struct Unk02063384 {
    /* 000 */ u8 pad_000[0x58];
    /* 058 */ void *mUnk_058;
    /* 05c */ void *mUnk_05c;
    /* 060 */ Unk020295fc *mUnk_060[2];
    /* 068 */ Unk020295fc *mUnk_068[2];
    /* 070 */ void *mUnk_070;
    /* 074 */ void *mUnk_074[15];
    /* 0b0 */ void *mUnk_0b0[15];
    /* 0ec */ void *mUnk_0ec[5];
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
