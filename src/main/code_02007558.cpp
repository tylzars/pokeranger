#include "main/code_02007558.h"

#pragma thumb off

void ResetPaletteBlend(PaletteBlend *blend) {
    blend->mWhiteWeights = 0;
    blend->mTintColor = 0;
    blend->mTintWeight = 0;
    ReleaseTextureVram(&blend->mVram);
}
