#include "code_020c1378.h"

// Starts a fade from the current value to target over steps.
void NNSi_SndFaderSet(NNSSndFader *fade, s32 target, s32 steps) {
    fade->mOrigin = NNSi_SndFaderGet(fade);
    fade->mTarget = target;
    fade->mFrame = steps;
    fade->mCounter = 0;
}

// Returns NNSSndFader.mOrigin moved toward NNSSndFader.mTarget by NNSSndFader.mCounter of NNSSndFader.mFrame steps;
// NNSSndFader.mTarget once the counter has reached the step count.
s32 NNSi_SndFaderGet(NNSSndFader *fade) {
    s32 start;

    if (fade->mCounter >= fade->mFrame) {
        return fade->mTarget;
    }
    start = fade->mOrigin;
    return start + fade->mCounter * (fade->mTarget - start) / fade->mFrame;
}
