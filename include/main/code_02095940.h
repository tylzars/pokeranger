#pragma once

#include "types.h"

typedef struct Unk02095940B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
} Unk02095940B;

typedef struct Unk02095940 {
    /* 00 */ Unk02095940B *mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
} Unk02095940;

void func_02095940(Unk02095940 *channels, s32 channel);
