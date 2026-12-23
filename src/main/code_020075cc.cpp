#include "main/code_020075cc.h"
#include "main/code_02003260.h"

ColorFade *ConstructColorFade(ColorFade *fade) {
    SetColorFadeValue(fade, 0x7fff, 31);
    return fade;
}

ColorFade *ConstructColorFadeEx(ColorFade *fade, u32 color, u32 alpha) {
    SetColorFadeValue(fade, color, alpha);
    return fade;
}

void StartColorFade(ColorFade *fade, u32 color, u32 alpha, u32 frames) {
    if (frames == 0) {
        SetColorFadeValue(fade, color, alpha);
    } else {
        fade->mFadeFrameCount = frames;
        fade->mFadeTimer = fade->mFadeFrameCount;
        fade->mStartColor = fade->mColor;
        fade->mEndColor = color;
        fade->mStartAlpha = fade->mAlpha;
        fade->mEndAlpha = alpha;
    }
}
