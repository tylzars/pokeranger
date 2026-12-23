#include "main/code_02007558.h"

#pragma thumb off

void ResetPaletteBlend(Unk02007558 *blend) {
    blend->mUnk_0e = 0;
    blend->mUnk_10 = 0;
    blend->mUnk_0c = 0;
    ReleaseTextureVram(blend);
}
