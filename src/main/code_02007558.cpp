#include "main/code_02007558.h"
#include "main/code_02007574.h"

#pragma thumb off

PaletteBlend::PaletteBlend() {
    ResetPaletteBlend(this);
}

void ResetPaletteBlend(PaletteBlend *blend) {
    blend->mWhiteWeights = 0;
    blend->mTintColor = 0;
    blend->mTintWeight = 0;
    ReleaseTextureVram(&blend->mVram);
}

#pragma thumb on
