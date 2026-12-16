#pragma once

#include "types.h"
#include "main/code_02007048.h"

struct Unk0200783c {
    /* 0x00 */ Unk02007048 *mUnk_00;
    /* 0x04 */ u8 pad_04[6];
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ s16 mUnk_0e;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ s32 mUnk_18;
};

void func_0200783c(Unk0200783c *a);
