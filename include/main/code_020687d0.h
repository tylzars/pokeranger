#pragma once

#include "types.h"
#include "main/code_02066e28.h"

struct EffectParticle {
    /* 00 */ s16 mOffsetX;
    /* 02 */ s16 mOffsetY;
    /* 04 */ u8 pad_04[4];
    /* 08 */ u16 mColor;
    /* 0a */ s16 mScale;
    /* 0c */ s16 mShape;
};

struct EffectParticleView {
    /* 00 */ u8 pad_00[0x14];
    /* 14 */ EffectParticle mParticle;
};

struct ParticleEffectParams {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u16 mSpinAngle;
    /* 0e */ u16 mFirstTiltAngle;
    /* 10 */ u8 pad_10[2];
    /* 12 */ u16 mSecondTiltAngle;
    /* 14 */ EffectParticle mParticles[16];
};

struct CurveBeamParams {
    /* 00 */ s32 mElapsedFrames;
    /* 04 */ u8 pad_04[0x10];
    /* 14 */ s32 mStartX;
    /* 18 */ s32 mStartY;
    /* 1c */ s32 mStartZ;
    /* 20 */ u8 pad_20[0xc];
    /* 2c */ s32 mEndX;
    /* 30 */ s32 mEndY;
    /* 34 */ s32 mEndZ;
};

void DrawParticleEffect(PolygonEffect *effect);
void DrawCurveBeamEffect(PolygonEffect *effect);
void DrawWhiteQuadEffect(void);
void UpdatePolygonEffect(PolygonEffect *effect);
