#pragma once

#include "types.h"
#include "Graphics/texture_vram.h"

struct PaletteBlend {
    PaletteBlend();
    ~PaletteBlend() {}

    /* 0x00 */ TextureVram mVram;
    /* 0x0c */ u8 mTintWeight;
    /* 0x0d */ u8 pad_0d;
    /* 0x0e */ u16 mWhiteWeights;
    /* 0x10 */ u16 mTintColor;
    /* 0x12 */ u8 pad_12[0x2];
    /* 0x14 */ u16 mColors[0x100];
};

void ReleaseTextureVram(TextureVram *handle);

void ResetPaletteBlend(PaletteBlend *blend);
