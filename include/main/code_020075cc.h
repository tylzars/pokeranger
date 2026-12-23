#pragma once

#include "types.h"

// A colour and alpha blended to new values over a number of frames.
struct ColorFade {
    /* 0x00 */ u16 mColor;
    /* 0x02 */ u16 mStartColor;
    /* 0x04 */ u16 mEndColor;
    /* 0x06 */ u8 mAlpha;
    /* 0x07 */ u8 mStartAlpha;
    /* 0x08 */ u8 mEndAlpha;
    /* 0x09 */ u8 pad_09[3];
    /* 0x0c */ u32 mFadeTimer;
    /* 0x10 */ u32 mFadeFrameCount;
};

struct Unk02092d04D : public ColorFade {
    Unk02092d04D();
    ~Unk02092d04D() {}
};

void StartColorFade(ColorFade *fade, u32 color, u32 alpha, u32 frames);
ColorFade *ConstructColorFadeEx(ColorFade *fade, u32 color, u32 alpha);
