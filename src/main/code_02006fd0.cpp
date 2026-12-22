#include "main/code_02006fd0.h"
#include "itcm/code_01ff8a34.h"

#pragma thumb off

s32 func_02006fd0(Billboard *a) {
    s32 r;
    if ((*(const u16 *) &a->mUnk_84 & 0x100) > 0) {
        a->mUnk_84 &= ~0x100;
        r = BlendBillboardPalette((PaletteBlendBuffer *) &a->mUnk_8c, a->mUnk_30);
    } else {
        r = 0;
    }
    return r;
}
