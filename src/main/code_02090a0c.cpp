#include "main/code_02090a0c.h"
#include "main/code_020b62ac.h"
#include "main/code_020f4730.h"
#include "code_020c1734.h"

#pragma thumb off

static const s32 gShadowSizeDivisors[4] = {
    0x1800,
    0x2000,
    0x3000,
    0x8000,
};

Unk02090a0c *func_02090c04(Unk02090a0c *shadow, s32 size) {
    shadow->mAlpha = SHADOW_FULL_ALPHA;
    shadow->mUnk_33 = 0;
    func_02090a4c(shadow, size);
    return shadow;
}
#pragma thumb on

#pragma thumb off

s32 func_02090bfc(void *shadow) {
    return SHADOW_FULL_ALPHA;
}
#pragma thumb on

#pragma thumb off

void func_02090bd4(Unk02090a0c *shadow, s32 rate) {
    u32 fullAlpha;
    fullAlpha = func_02090bfc(shadow);
    shadow->mAlpha = (u32) (fullAlpha * rate) >> 5;
}
#pragma thumb on

#pragma thumb off

enum Unk02090a4cA { Unk02090a4cA_0 };

// Picks the texture by size, then sets scale, offsets and quad corners.
void func_02090a4c(Unk02090a0c *shadow, s32 size) {
    u32 width;
    size = size << 1;
    width = size >> 9;
    if (width < 14) {
        shadow->mSizeClass = SHADOW_SIZE_SS;
    } else if (width < 20) {
        shadow->mSizeClass = SHADOW_SIZE_S;
    } else if (width < 32) {
        shadow->mSizeClass = SHADOW_SIZE_M;
    } else {
        shadow->mSizeClass = SHADOW_SIZE_L;
    }
    SetShadowScale(shadow, size);
    Unk02090a4cA sizeClass = (Unk02090a4cA) shadow->mSizeClass;
    shadow->mTextureAddress = GetVramTextureOffset(&data_020f4730->mUnk_04[sizeClass]);
    sizeClass = (Unk02090a4cA) shadow->mSizeClass;
    shadow->mPaletteAddress = GetVramPaletteOffset(&data_020f4730->mUnk_04[sizeClass]);
    sizeClass = (Unk02090a4cA) shadow->mSizeClass;
    s32 x = data_020f4730->mUnk_34[sizeClass].mUnk_00 << 5;
    shadow->mOffsetX = ((s64) x * shadow->mScaleX + 0x800) >> 12;
    sizeClass = (Unk02090a4cA) shadow->mSizeClass;
    s32 y = data_020f4730->mUnk_34[sizeClass].mUnk_01 << 5;
    shadow->mOffsetY = ((s64) y * shadow->mScaleY + 0x800) >> 12;
    sizeClass = (Unk02090a4cA) shadow->mSizeClass;
    shadow->mSizeShiftS = data_020f4730->mUnk_34[sizeClass].mUnk_02;
    sizeClass = (Unk02090a4cA) shadow->mSizeClass;
    shadow->mSizeShiftT = data_020f4730->mUnk_34[sizeClass].mUnk_03;
    shadow->mQuadWidth = (0x1000 << shadow->mSizeShiftS) >> 4;
    shadow->mQuadHeight = -(0x1000 << shadow->mSizeShiftT) >> 4;
}
#pragma thumb on

#pragma thumb off

void SetShadowScale(Unk02090a0c *shadow, s32 size) {
    shadow->mSize = size;
    shadow->mScaleZ = DivideFixed(shadow->mSize, gShadowSizeDivisors[shadow->mSizeClass]) << 4;
    shadow->mScaleY = shadow->mScaleZ;
    shadow->mScaleX = shadow->mScaleY;
}
#pragma thumb on
