#pragma once

#include "types.h"
#include "main/code_020b62ac.h"

struct Unk02007558 : TextureVram {
    /* 0x0c */ u8 mUnk_0c;
    /* 0x0d */ u8 pad_0d;
    /* 0x0e */ u16 mUnk_0e;
    /* 0x10 */ u16 mUnk_10;
};

void ReleaseTextureVram(TextureVram *handle);
void ResetPaletteBlend(void *self);
