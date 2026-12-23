#include "sound_fader.h"
#include "sound_sequence_archive_entry_lookup.h"

void NNSi_SndFaderInit(NNSSndFader *fader) {
    NNSSndFader *unusedFader = fader;
    u32 copiedValue;
    u32 zeroValue;
    zeroValue = 0u;
    fader->mTarget = zeroValue;
    copiedValue = fader->mTarget;
    fader->mOrigin = copiedValue;
    fader->mFrame = zeroValue;
    copiedValue = fader->mFrame;
    fader->mCounter = copiedValue;
}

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

void NNSi_SndFaderUpdate(NNSSndFader *fade) {
    if (fade->mCounter < fade->mFrame) {
        fade->mCounter++;
    }
}

// Returns whether NNSSndFader.mCounter has reached NNSSndFader.mFrame.
u32 NNSi_SndFaderIsFinished(NNSSndFader *fade) {
    return fade->mCounter >= fade->mFrame;
}
