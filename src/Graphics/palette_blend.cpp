#include "Graphics/palette_blend.h"
#include "Graphics/palette_blend_construct.h"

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
