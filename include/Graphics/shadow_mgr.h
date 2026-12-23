#pragma once

#include "types.h"

struct Shadow;
struct TexturePiece;
struct ShadowMgr;

#define SHADOW_COUNT 12
// Header of a shadow texture file.
struct ShadowHeader {
    /* 0x00 */ u8 pad_00[2];
    /* 0x02 */ u8 mSizeShiftS;
    /* 0x03 */ u8 mSizeShiftT;
    /* 0x04 */ u8 pad_04[2];
    /* 0x06 */ u16 mFlags;
    /* 0x08 */ s16 mOffsetX;
    /* 0x0a */ s16 mOffsetY;
};

struct ShadowHeaderRef {
    /* 0x00 */ ShadowHeader *mHeader;
};

struct ShadowHeaderLink {
    /* 0x00 */ ShadowHeaderRef *mRef;
};

struct ShadowImage {
    /* 0x00 */ TexturePiece *mData;
    /* 0x04 */ u16 mByteCount;
};

struct ShadowPalette {
    /* 0x00 */ const void *mData;
    /* 0x04 */ u16 mByteCount;
};

struct ShadowFile {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ ShadowHeaderLink *mHeader;
    /* 0x08 */ ShadowImage *mImage;
    /* 0x0c */ ShadowPalette *mPalette;
};

void SetupShadowDraw(ShadowMgr *mgr);
void LoadShadowTextures(ShadowMgr *mgr);
void SetupShadowTexture(ShadowMgr *mgr, ShadowFile *file, s32 sizeClass);
void DrawQueuedShadows(ShadowMgr *mgr);
Shadow *ConstructDefaultShadow(Shadow *shadow);

extern u16 gLastShadowTexture;
extern u16 gLastShadowAlpha;
