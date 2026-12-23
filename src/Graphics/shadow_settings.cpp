#include "Graphics/shadow_settings.h"
#include "Graphics/texture_vram.h"
#include "Graphics/shadow_mgr_class.h"
#include "fixed_divide_and_square_root.h"

#pragma thumb off

static const s32 gShadowSizeDivisors[4] = {
    0x1800,
    0x2000,
    0x3000,
    0x8000,
};

Shadow *InitShadow(Shadow *shadow, s32 size) {
    shadow->mAlpha = SHADOW_FULL_ALPHA;
    shadow->mHidden = 0;
    SetShadowSize(shadow, size);
    return shadow;
}
#pragma thumb on

#pragma thumb off

s32 GetShadowFullAlpha(Shadow *shadow) {
    return SHADOW_FULL_ALPHA;
}
#pragma thumb on

#pragma thumb off

void SetShadowAlphaRate(Shadow *shadow, s32 rate) {
    u32 fullAlpha;
    fullAlpha = GetShadowFullAlpha(shadow);
    shadow->mAlpha = (fullAlpha * rate) >> 5;
}
#pragma thumb on

#pragma thumb off

// Picks the texture by size, then sets scale, offsets and quad corners.
void SetShadowSize(Shadow *shadow, s32 size) {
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
    EnumInt sizeClass = (EnumInt) shadow->mSizeClass;
    shadow->mTextureAddress = GetVramTextureOffset(&gShadowMgr->mTextures[sizeClass]);
    sizeClass = (EnumInt) shadow->mSizeClass;
    shadow->mPaletteAddress = GetVramPaletteOffset(&gShadowMgr->mTextures[sizeClass]);
    sizeClass = (EnumInt) shadow->mSizeClass;
    s32 x = gShadowMgr->mSizeClasses[sizeClass].mOffsetX << 5;
    shadow->mOffsetX = MUL_FIXED12_ROUNDED(x, shadow->mScaleX);
    sizeClass = (EnumInt) shadow->mSizeClass;
    s32 y = gShadowMgr->mSizeClasses[sizeClass].mOffsetY << 5;
    shadow->mOffsetY = MUL_FIXED12_ROUNDED(y, shadow->mScaleY);
    sizeClass = (EnumInt) shadow->mSizeClass;
    shadow->mSizeShiftS = gShadowMgr->mSizeClasses[sizeClass].mSizeShiftS;
    sizeClass = (EnumInt) shadow->mSizeClass;
    shadow->mSizeShiftT = gShadowMgr->mSizeClasses[sizeClass].mSizeShiftT;
    shadow->mQuadWidth = (0x1000 << shadow->mSizeShiftS) >> 4;
    shadow->mQuadHeight = -(0x1000 << shadow->mSizeShiftT) >> 4;
}
#pragma thumb on

#pragma thumb off

void SetShadowScale(Shadow *shadow, s32 size) {
    shadow->mSize = size;
    shadow->mScaleZ = DivideFixed(shadow->mSize, gShadowSizeDivisors[shadow->mSizeClass]) << 4;
    shadow->mScaleY = shadow->mScaleZ;
    shadow->mScaleX = shadow->mScaleY;
}
#pragma thumb on
