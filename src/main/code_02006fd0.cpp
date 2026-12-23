#include "main/code_02006fd0.h"
#include "itcm/code_01ff8a34.h"

#pragma thumb off

s32 UpdateBillboardPalette(Billboard *billboard) {
    s32 result;
    if ((*(const u16 *) &billboard->mDrawFlags & BILLBOARD_FLAG_PALETTE_DIRTY) > 0) {
        billboard->mDrawFlags &= ~BILLBOARD_FLAG_PALETTE_DIRTY;
        result = BlendBillboardPalette(&billboard->mPaletteBlend, billboard->mData);
    } else {
        result = 0;
    }
    return result;
}
