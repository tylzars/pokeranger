#include "main/code_02007590.h"

#pragma thumb off

void SetColorFadeValue(void *self, u32 color, u32 alpha) {
    Unk02007590 *fade = (Unk02007590 *) self;
    fade->mColor = fade->mStartColor = fade->mEndColor = color;
    fade->mAlpha = fade->mStartAlpha = fade->mEndAlpha = alpha;
    fade->mFadeTimer = fade->mFadeFrameCount = 0;
}
