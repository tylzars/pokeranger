#pragma once

#include "types.h"
#include "Graphics/texture_vram.h"

typedef struct ShadowSizeClass {
    /* 00 */ signed char mOffsetX;
    /* 01 */ signed char mOffsetY;
    /* 02 */ u8 mSizeShiftS;
    /* 03 */ u8 mSizeShiftT;
    /* 04 */ s32 mTexLeft;
    /* 08 */ s32 mTexTop;
    /* 0c */ s32 mTexRight;
    /* 10 */ s32 mTexBottom;
} ShadowSizeClass;

struct ShadowMgr {
    ShadowMgr();
    ~ShadowMgr();

    /* 00 */ u8 mHidden;
    /* 01 */ u8 pad_01[0x3];
    /* 04 */ TextureVram mTextures[4];
    /* 34 */ ShadowSizeClass mSizeClasses[4];
    /* 84 */ void *mTextureFiles[4];
    /* 94 */ struct Shadow *mShadows;
    /* 98 */ u8 mShadowQueued[0xc];
};
extern ShadowMgr *gShadowMgr;
