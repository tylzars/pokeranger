#include "main/code_02006fd0.h"
#include "itcm/code_01ff8a34.h"

#pragma thumb off

s32 UpdateBillboardPalette(Billboard *billboard) {
    s32 result;
    if ((*(const u16 *) &billboard->mUnk_84 & 0x100) > 0) {
        billboard->mUnk_84 &= ~0x100;
        result = BlendBillboardPalette((PaletteBlendBuffer *) &billboard->mUnk_8c, billboard->mUnk_30);
    } else {
        result = 0;
    }
    return result;
}
