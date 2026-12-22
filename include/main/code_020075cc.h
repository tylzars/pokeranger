#pragma once

#include "types.h"

// A colour and alpha blended to new values over a number of frames.
struct Unk020075cc {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mStartColor;
    /* 0x04 */ u16 mUnk_04;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mStartAlpha;
    /* 0x08 */ u8 mEndAlpha;
    /* 0x09 */ u8 pad_09[3];
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mFadeFrameCount;
};

void func_020075cc(Unk020075cc *fade, u32 color, u32 alpha, u32 frames);
Unk020075cc *func_020075f0(Unk020075cc *fade, u32 color, u32 alpha);
Unk020075cc *func_020075fc(Unk020075cc *fade);
