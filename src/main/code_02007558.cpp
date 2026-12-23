#include "main/code_02007558.h"

#pragma thumb off

void ResetPaletteBlend(void *self) {
    Unk02007558 *blend = (Unk02007558 *) self;
    blend->mUnk_0e = 0;
    blend->mUnk_10 = 0;
    blend->mUnk_0c = 0;
    ReleaseTextureVram(blend);
}
