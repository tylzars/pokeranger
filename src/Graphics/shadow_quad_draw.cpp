#include "Graphics/shadow_quad_draw.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "registers.h"
#include "Graphics/shadow_mgr.h"
#include "Graphics/shadow_mgr_class.h"
#include "Graphics/geometry_commands.h"

#pragma thumb off

static inline void WriteShadowTexImageParam(s32 format, s32 field30, s32 sizeShiftS, s32 sizeShiftT, s32 field16,
                                            s32 field18, s32 field29, u32 address) {
    reg_G3_TEXIMAGE_PARAM = (address >> 3) | (format << 26) | (field30 << 30) | (sizeShiftS << 20) |
                            (sizeShiftT << 23) | (field16 << 16) | (field18 << 18) | (field29 << 29);
}

static inline void WriteShadowPaletteBase(u32 addr) {
    reg_G3_TEXPLTT_BASE = addr >> 4;
}

// Draws a shadow as one textured quad, unless it or all shadows are hidden.
extern "C" void DrawShadowQuad(Shadow *shadow) {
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
    // Alpha and texture are only written again when they differ from the last shadow's.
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
    WriteTranslation(shadow->mPosition.x + shadow->mOffsetX, shadow->mPosition.y - shadow->mOffsetY,
                           shadow->mPosition.z);
    reg_G3_MTX_MODE = 1;
    WriteScale(shadow->mScaleX, shadow->mScaleY, shadow->mScaleZ);
    reg_G3_BEGIN_VTXS = 1;
    WriteTexCoord(texRight, texBottom);
    reg_G3_VTX_10 = 0;
    WriteTexCoord(texRight, texTop);
    WriteVertexXY(0, shadow->mQuadHeight);
    WriteTexCoord(texLeft, texTop);
    WriteVertexXY(shadow->mQuadWidth, shadow->mQuadHeight);
    WriteTexCoord(texLeft, texBottom);
    WriteVertexXY(shadow->mQuadWidth, 0);
    reg_G3_END_VTXS = 0;
    reg_G3_MTX_POP = 1;
}
