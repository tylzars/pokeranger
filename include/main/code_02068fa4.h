#pragma once

#include "types.h"
#include "main/code_020655e0.h"
#include "main/code_0206b4ac.h"
#include "main/code_02007818.h"
#include "main/code_02066e28.h"

typedef struct JaggedBeamParams {
    /* 00 */ s32 mStartX;
    /* 04 */ s32 mStartY;
    /* 08 */ s32 mStartZ;
    /* 0c */ u8 mTextureKind : 4;
    /* 0c */ u8 mFlashing : 1;
    /* 0c */ u8 mUnk_c_5 : 3;
    /* 0d */ u8 mElapsedFrames;
    /* 0e */ s16 mHeadingPerFrame;
    /* 10 */ u16 mRandomSeed;
    /* 12 */ u16 mHeading;
    /* 14 */ s16 mLengthPerFrame;
    /* 16 */ s16 mHalfWidth;
    /* 18 */ s16 mWidthScale;
    /* 1a */ u8 mAlpha;
    /* 1b */ u8 mUseHitAreas;
    /* 1c */ s32 mLength;
    /* 20 */ s32 mHitAreaIds[POLYGON_EFFECT_HIT_AREA_COUNT];
} JaggedBeamParams;

typedef struct Unk02068fa4 {
    /* 00 */ u8 mUnk_00[0x34];
    /* 34 */ u8 mPresent;
    /* 35 */ u8 mKind;
    /* 36 */ u8 mUnk_36[2];
    /* 38 */ u16 mLifeTimer;
    /* 3a */ u8 mUnk_3a[2];
    /* 3c */ JaggedBeamParams mParams;
    /* 6c */ u8 pad_6c[0x44];
    /* b0 */ u8 mUseHitAreas;
    /* b1 */ u8 pad_b1[3];
    /* b4 */ s32 mHitAreaIds[POLYGON_EFFECT_HIT_AREA_COUNT];
    /* c4 */ u8 pad_c4[0x6c];
    /* 130 */ Unk0206a318C mEffectHandle;
} Unk02068fa4;

typedef struct Unk02068fa4_E {
    /* 00 */ u8 mUnk_00[0x14];
    /* 14 */ s16 mOffsetX;
    /* 16 */ s16 mOffsetY;
    /* 18 */ s16 mVelocityX;
    /* 1a */ s16 mVelocityY;
    /* 1c */ u8 mUnk_1c[4];
    /* 20 */ s16 mShape;
} Unk02068fa4_E;

typedef struct Unk02068fa4_C {
    /* 00 */ u8 mUnk_00[0xc];
    /* 0c */ u16 mSpinAngle;
    /* 0e */ u16 mFirstTiltAngle;
    /* 10 */ u16 mSwayAngle;
    /* 12 */ u16 mSecondTiltAngle;
} Unk02068fa4_C;

typedef struct Unk02068fa4_F {
    /* 00 */ u8 mUnk_00[0x3c];
    /* 3c */ Unk02068fa4_C mParams;
} Unk02068fa4_F;

typedef struct Unk02068fa4_G {
    /* 00 */ u32 mElapsedFrames;
    /* 04 */ u8 mUnk_04[0x10];
    /* 14 */ Vec3 mStart;
    /* 20 */ u8 mUnk_20[0xc];
    /* 2c */ Vec3 mEnd;
    /* 38 */ u8 mUnk_38[0x3c];
    /* 74 */ u8 mUseHitAreas;
    /* 75 */ u8 mUnk_75[3];
    /* 78 */ s32 mHitAreaIds[POLYGON_EFFECT_HIT_AREA_COUNT];
} Unk02068fa4_G;

typedef struct Unk02068fa4_H {
    /* 000 */ u8 mUnk_00[0x3c];
    /* 03c */ u32 mElapsedFrames;
    /* 40 */ u8 mUnk_40[0x84];
    /* c4 */ u8 mUnk_c4[0x6c];
    /* 130 */ Unk020655e0C mEffectHandle;
} Unk02068fa4_H;

typedef struct Unk02068fa4_J {
    /* 000 */ u8 mUnk_00[0x798];
    /* 798 */ u8 mUnk_798[1];
} Unk02068fa4_J;

typedef struct Unk02068fa4_K {
    /* 0000 */ s32 mUnk_00;
    /* 0004 */ u8 mUnk_04[0x6000 - 4];
    /* 6000 */ u8 mUnk_6000[0xf2c];
    /* 6f2c */ Unk02068fa4_J *mUnk_6f2c;
} Unk02068fa4_K;

typedef struct Unk02068fa4_L {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
} Unk02068fa4_L;

typedef struct Unk020691fc {
    /* 00 */ u8 mUnk_00[0x3c];
    /* 3c */ u16 mRepeatFrames;
    /* 3e */ u8 mUnk_3e[0xfa];
    /* 138 */ void *mCharacter;
} Unk020691fc;

extern s16 gSinCosTable[];

extern "C" s32 _u32_div_f(s32 a, s32 b);
void ComputeCurveBeamPoint(s32 progress, s32 fraction, Vec3 *point);
void UpdateJaggedBeamEffect(Unk02068fa4 *effect);
void TurnJaggedBeam(Unk02068fa4 *effect);
void UpdateRepeatingParticleEffect(Unk020691fc *effect);
void UpdateParticleEffect(Unk02068fa4_F *effect);
void UpdateCurveBeamEffect(Unk02068fa4_H *effect);
void UpdatePolygonEffectLifeTimer(Unk02068fa4 *effect);
char *BuildPolygonEffectPath(char *path, const char *name);
