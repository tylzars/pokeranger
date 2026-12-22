#include "main/code_02007590.h"

#pragma thumb off

void func_02007590(void *a, u32 b, u32 c) {
    Unk02007590 *x = (Unk02007590 *) a;
    x->mColor = x->mStartColor = x->mEndColor = b;
    x->mAlpha = x->mStartAlpha = x->mEndAlpha = c;
    x->mFadeTimer = x->mFadeFrameCount = 0;
}
