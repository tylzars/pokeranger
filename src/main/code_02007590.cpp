#include "main/code_02007590.h"

#pragma thumb off

void SetColorFadeValue(ColorFade *fade, u32 color, u32 alpha) {
    fade->mColor = fade->mStartColor = fade->mEndColor = color;
    fade->mAlpha = fade->mStartAlpha = fade->mEndAlpha = alpha;
    fade->mFadeTimer = fade->mFadeFrameCount = 0;
}
