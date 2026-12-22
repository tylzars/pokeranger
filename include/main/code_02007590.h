#pragma once

#include "types.h"
#include "main/code_02003260.h"

struct Unk02007590 {
    /* 0x00 */ u16 mColor;
    /* 0x02 */ u16 mStartColor;
    /* 0x04 */ u16 mEndColor;
    /* 0x06 */ u8 mAlpha;
    /* 0x07 */ u8 mStartAlpha;
    /* 0x08 */ u8 mEndAlpha;
    /* 0x09 */ u8 pad_09[3];
    /* 0x0c */ s32 mFadeTimer;
    /* 0x10 */ s32 mFadeFrameCount;
};
