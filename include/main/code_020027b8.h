#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"

extern u8 data_020e480c[];
extern u8 data_020e4b00[];
extern u8 data_020e4b60[];
extern u8 data_020ef120[];
extern u8 data_020ef150[];
extern u8 data_020ef180[];

struct Unk020027b8 {
    /* 0x00 */ const void *mUnk_00;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 pad_05[0x3];
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ s32 mUnk_0c;
    /* 0x10 */ s32 mUnk_10;
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ s32 mUnk_18;
    /* 0x1c */ u8 mUnk_1c;
    /* 0x1d */ u8 mUnk_1d;
    /* 0x1e */ u16 mUnk_1e;
    /* 0x20 */ u8 mUnk_20[8];
    /* 0x28 */ u8 mUnk_28;
    /* 0x29 */ u8 mUnk_29;
    /* 0x2a */ u8 mUnk_2a;
};

Unk020027b8 *func_020027b8(void *a, s32 b);
