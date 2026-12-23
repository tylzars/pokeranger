#include "Graphics/color_fade.h"
#include "Graphics/color_fade_class.h"
#include "Character/character_mgr.h"

WhiteColorFade::WhiteColorFade() {
    SetColorFadeValue(this, 0x7fff, 31);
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

#pragma thumb off

void SetColorFadeValue(ColorFade *fade, u32 color, u32 alpha) {
    fade->mColor = fade->mStartColor = fade->mEndColor = color;
    fade->mAlpha = fade->mStartAlpha = fade->mEndAlpha = alpha;
    fade->mFadeTimer = fade->mFadeFrameCount = 0;
}

#pragma thumb on
