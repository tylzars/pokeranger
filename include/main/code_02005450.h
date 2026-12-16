#pragma once

#include "types.h"

struct Unk02005450C {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u16 mUnk_04;
};

struct Unk02005450B {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ Unk02005450C *mUnk_04;
    /* 0x08 */ Unk02005450C *mUnk_08;
    /* 0x0c */ Unk02005450C *mUnk_0c;
};

struct Unk02005450 {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ u16 mUnk_84;
};

void func_02005450(Unk02005450 *a, Unk02005450B **b, s32 c, s32 d);
