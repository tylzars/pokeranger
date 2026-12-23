#include "itcm/code_01ffece4.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "registers.h"
#include "main/code_020904dc.h"
#include "main/code_020f4730.h"

#pragma thumb off

static inline void WriteShadowTexImageParam(s32 format, s32 field30, s32 sizeShiftS, s32 sizeShiftT, s32 field16,
                                            s32 field18, s32 field29, u32 address) {
    reg_G3_TEXIMAGE_PARAM = (address >> 3) | (format << 26) | (field30 << 30) | (sizeShiftS << 20) |
                            (sizeShiftT << 23) | (field16 << 16) | (field18 << 18) | (field29 << 29);
}

static inline void WriteShadowPaletteBase(u32 addr) {
    reg_G3_TEXPLTT_BASE = addr >> 4;
}

static inline void WriteShadowTranslation(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

static inline void WriteShadowScale(s32 x, s32 y, s32 z) {
    reg_G3_MTX_SCALE = x;
    reg_G3_MTX_SCALE = y;
    reg_G3_MTX_SCALE = z;
}

static inline void WriteShadowTexCoord(s16 coordS, s16 coordT) {
    reg_G3_TEXCOORD = (u16) coordS | ((u16) coordT << 16);
}

static inline void WriteShadowVertexXy(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | ((u16) y << 16);
}

extern "C" void DrawShadowQuad(void *record) {
    Shadow *shadow = (Shadow *) record;
    s32 texLeft;
    s32 texTop;
    s32 texRight;
    s32 texBottom;
    u32 alpha;
    if (shadow->mHidden != 0) {
        return;
    }
    alpha = shadow->mAlpha;
    if (alpha == 0) {
        return;
    }
    if (gShadowMgr != NULL && gShadowMgr->mHidden != 0) {
        return;
    }
    if (gLastShadowAlpha != alpha) {
        reg_G3_POLYGON_ATTR = 0x130000c0 | (alpha << 16);
        gLastShadowAlpha = shadow->mAlpha;
    }
    if (gLastShadowTexture != shadow->mTextureAddress) {
        WriteShadowTexImageParam(3, 1, shadow->mSizeShiftS, shadow->mSizeShiftT, 3, 3, 1, shadow->mTextureAddress);
        WriteShadowPaletteBase(shadow->mPaletteAddress);
        gLastShadowTexture = shadow->mTextureAddress;
    }
    texLeft = gShadowMgr->mSizeClasses[shadow->mSizeClass].mTexLeft >> 8;
    texTop = gShadowMgr->mSizeClasses[shadow->mSizeClass].mTexTop >> 8;
    texRight = gShadowMgr->mSizeClasses[shadow->mSizeClass].mTexRight >> 8;
    texBottom = gShadowMgr->mSizeClasses[shadow->mSizeClass].mTexBottom >> 8;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    WriteShadowTranslation(shadow->mPosition.x + shadow->mOffsetX, shadow->mPosition.y - shadow->mOffsetY,
                           shadow->mPosition.z);
    reg_G3_MTX_MODE = 1;
    WriteShadowScale(shadow->mScaleX, shadow->mScaleY, shadow->mScaleZ);
    reg_G3_BEGIN_VTXS = 1;
    WriteShadowTexCoord(texRight, texBottom);
    reg_G3_VTX_10 = 0;
    WriteShadowTexCoord(texRight, texTop);
    WriteShadowVertexXy(0, shadow->mQuadHeight);
    WriteShadowTexCoord(texLeft, texTop);
    WriteShadowVertexXy(shadow->mQuadWidth, shadow->mQuadHeight);
    WriteShadowTexCoord(texLeft, texBottom);
    WriteShadowVertexXy(shadow->mQuadWidth, 0);
    reg_G3_END_VTXS = 0;
    reg_G3_MTX_POP = 1;
}
extern "C" void WriteShiftedBgOffset(s32 layer, s32 shiftX, s32 shiftY) {
    u32 x, y;
    switch (layer) {
        case 0:
            GetMainBg0Offset(&x, &y);
            reg_G2_BG0OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 1:
            GetMainBg1Offset(&x, &y);
            reg_G2_BG1OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 2:
            GetMainBg2Offset(&x, &y);
            reg_G2_BG2OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 3:
            GetMainBg3Offset(&x, &y);
            reg_G2_BG3OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 4:
            GetSubBg0Offset(&x, &y);
            reg_G2S_DB_BG0OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 5:
            GetSubBg1Offset(&x, &y);
            reg_G2S_DB_BG1OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 6:
            GetSubBg2Offset(&x, &y);
            reg_G2S_DB_BG2OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
        case 7:
            GetSubBg3Offset(&x, &y);
            reg_G2S_DB_BG3OFS = ((x + shiftX) & 0x1ff) | (((y + shiftY) << 16) & 0x1ff0000);
            break;
    }
}
