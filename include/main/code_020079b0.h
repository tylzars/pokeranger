#pragma once

#include "types.h"

// Steps a billboard's animation at its own rate and picks the direction from an angle.
struct Unk020079b0 {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u8 *mUnk_04;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 pad_09;
    /* 0x0a */ s16 mUnk_0a;
    /* 0x0c */ s16 mPrevAnimId;
    /* 0x0e */ s16 mUnk_0e;
    /* 0x10 */ s16 mUnk_10;
    /* 0x12 */ u8 pad_12[2];
    /* 0x14 */ s32 mUnk_14;
    /* 0x18 */ s32 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ s32 mUnk_20;
    /* 0x24 */ s32 mUnk_24;
};

void func_020079b0(Unk020079b0 *anim);
