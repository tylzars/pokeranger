#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk0209a350 {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ u16 mUnk_24;
    /* 0x26 */ u16 mUnk_26;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ u8 pad_2a[0x2];
    /* 0x2c */ u32 mUnk_2c;
    /* 0x30 */ u32 mUnk_30;
    /* 0x34 */ u32 mUnk_34;
    /* 0x38 */ u32 mUnk_38;
    /* 0x3c */ u32 mUnk_3c;
    /* 0x40 */ u32 mUnk_40;
    /* 0x44 */ u8 pad_44[0x9];
    /* 0x4d */ u8 mUnk_4d;
};

void func_0209a350(Unk0209a350 *a);
