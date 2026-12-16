#pragma once

#include "types.h"
#include "main/code_02007048.h"

struct Unk02007960 {
    /* 0x00 */ Unk02007048 *mUnk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 pad_09;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mUnk_0c;
    /* 0x0e */ u8 pad_0e[0xe];
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ u32 mUnk_20;
};

void func_02007960(Unk02007960 *a);
