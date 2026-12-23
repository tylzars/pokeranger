#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk02017fd0 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk02003260G mUnk_04;
    /* 0x0c */ u16 mUnk_0c;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u8 pad_18[4];
    /* 0x1c */ u8 mUnk_1c;
    /* 0x1d */ u8 pad_1d[3];
    /* 0x20 */ u32 mUnk_20;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u32 mUnk_28;
    /* 0x2c */ u32 mUnk_2c;
    /* 0x30 */ u8 mUnk_30;
    /* 0x31 */ u8 mUnk_31;
    /* 0x32 */ u8 mUnk_32;
};

void ResetPartyMember(Unk02017fd0 *member);
