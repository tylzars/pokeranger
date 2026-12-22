#pragma once

#include "types.h"

// One shadow quad.
#define SHADOW_FULL_ALPHA 16
#define SHADOW_SIZE_SS 0
#define SHADOW_SIZE_S 1
#define SHADOW_SIZE_M 2
#define SHADOW_SIZE_L 3
struct Unk02090a0c {
    Unk02090a0c(s32 a);

    /* 00 */ s32 mSize;
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ s32 mScaleX;
    /* 14 */ s32 mScaleY;
    /* 18 */ s32 mScaleZ;
    /* 1c */ u8 pad_1c[0x4];
    /* 20 */ u16 mTextureAddress;
    /* 22 */ u16 mPaletteAddress;
    /* 24 */ s32 mOffsetX;
    /* 28 */ s32 mOffsetY;
    /* 2c */ s16 mQuadWidth;
    /* 2e */ s16 mQuadHeight;
    /* 30 */ u8 mSizeShiftS : 4;
    /* 30 */ u8 mSizeShiftT : 4;
    /* 31 */ u8 mAlpha;
    /* 32 */ u8 mSizeClass;
    /* 33 */ u8 mUnk_33;
};

void SetShadowScale(Unk02090a0c *shadow, s32 size);

struct Unk02090a0c;

void func_02090a4c(Unk02090a0c *shadow, s32 size);

struct Unk02090bd4 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ Vec3 mUnk_04;
    /* 10 */ u8 pad_10[0x21];
    /* 31 */ u8 mAlpha;
    /* 32 */ u8 pad_32;
    /* 33 */ u8 mUnk_33;
};

void func_02090bd4(Unk02090bd4 *shadow, s32 rate);

s32 func_02090bfc(void *shadow);

Unk02090a0c *func_02090c04(Unk02090a0c *shadow, s32 size);
