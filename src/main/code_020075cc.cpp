#include "main/code_020075cc.h"
#include "main/code_02003260.h"

Unk020075cc *func_020075fc(Unk020075cc *fade) {
    func_02007590(fade, 0x7fff, 31);
    return fade;
}

Unk020075cc *func_020075f0(Unk020075cc *fade, u32 color, u32 alpha) {
    func_02007590(fade, color, alpha);
    return fade;
}

void func_020075cc(Unk020075cc *fade, u32 color, u32 alpha, u32 frames) {
    if (frames == 0) {
        func_02007590(fade, color, alpha);
    } else {
        fade->mFadeFrameCount = frames;
        fade->mUnk_0c = fade->mFadeFrameCount;
        fade->mStartColor = fade->mUnk_00;
        fade->mUnk_04 = color;
        fade->mStartAlpha = fade->mUnk_06;
        fade->mEndAlpha = alpha;
    }
}
