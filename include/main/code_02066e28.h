#pragma once

#include "types.h"
#include "main/code_020071b0.h"
#include "main/code_02003260G.h"
#include "main/code_0206a318.h"

struct PolygonEffectMgr;

void RemoveAllPolygonEffects(PolygonEffectMgr *mgr);

// Kinds of polygon effect
#define POLYGON_EFFECT_NONE 0
#define POLYGON_EFFECT_WHITE_QUAD 1
#define POLYGON_EFFECT_CURVE_BEAM 2
#define POLYGON_EFFECT_PARTICLES 3
#define POLYGON_EFFECT_PARTICLE_REPEATER 4
#define POLYGON_EFFECT_JAGGED_BEAM 5
#define POLYGON_EFFECT_COUNT 12
#define POLYGON_EFFECT_HIT_AREA_COUNT 4
#define EFFECT_PARTICLE_COUNT 16
// Elapsed frames of a curve beam stop here, its shape then final
#define CURVE_BEAM_FRAME_COUNT 70
struct PolygonEffect : public ZSort {
    PolygonEffect();
    virtual ~PolygonEffect() {}
    virtual Vec3 *vfunc_08();
    virtual void Draw();

    /* 030 */ s32 mId;
    /* 034 */ u8 mPresent;
    /* 035 */ u8 mKind;
    /* 036 */ u8 mDepthLayer;
    /* 037 */ u8 pad_037;
    /* 038 */ u16 mLifeTimer;
    /* 03a */ u8 pad_03a[2];
    // First word of the per-kind parameters: a curve beam's elapsed frames, a jagged beam's start x
    /* 03c */ u32 mParams;
    /* 040 */ s32 mUnk_40;
    /* 044 */ s32 mUnk_44;
    union {
        /* 048 */ s32 mUnk_48;
        /* 048 */ u16 mUnk_48_h[2];
    };
    /* 04c */ s32 mUnk_4c;
    /* 050 */ Vec3 mCurveStart;
    /* 05c */ Vec3 mUnk_5c;
    /* 068 */ Vec3 mCurveEnd;
    /* 074 */ Vec3 mSortPosition;
    /* 080 */ Vec3 mAttachedEffectPosition;
    /* 08c */ Vec3 mUnk_8c;
    /* 098 */ u8 pad_098[0x18];
    /* 0b0 */ u8 mUseHitAreas;
    /* 0b1 */ u8 pad_0b1[3];
    /* 0b4 */ s32 mHitAreaIds[POLYGON_EFFECT_HIT_AREA_COUNT];
    /* 0c4 */ u8 pad_0c4[0x6c];
    /* 130 */ Unk0206a318C mEffectHandle;
    /* 138 */ CharacterHandle mCharacter;
};

PolygonEffect *FindPolygonEffectById(PolygonEffect *effects, s32 effectId);

struct Unk02003260A;
struct PolygonEffect;
struct PolygonEffectRef;

struct Unk02066ea4B {
    /* 00 */ s32 mStartX;
    /* 04 */ s32 mStartY;
    /* 08 */ s32 mStartZ;
    /* 0c */ u8 mTextureKind : 4;
    /* 0c */ u8 mUnk_0c_4 : 4;
    /* 0d */ u8 mElapsedFrames;
    /* 0e */ u16 mHeadingPerFrame;
    /* 10 */ u8 pad_10[0x2];
    /* 12 */ u16 mHeading;
    /* 14 */ u16 mLengthPerFrame;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ s16 mWidthScale;
    /* 1a */ u8 pad_1a;
    /* 1b */ u8 mUseHitAreas;
    /* 1c */ s32 mLength;
    /* 20 */ s32 mHitAreaIds[POLYGON_EFFECT_HIT_AREA_COUNT];
};

struct RepeatingParticleParams {
    /* 00 */ u16 mRepeatFrames;
};

struct Unk02066ea4E {
    /* 00 */ u16 mOffsetX;
    /* 02 */ u16 mOffsetY;
    /* 04 */ u16 mVelocityX;
    /* 06 */ u16 mVelocityY;
    /* 08 */ u16 mColor;
    /* 0a */ u16 mScale;
    /* 0c */ u16 mShape;
};

struct Unk02066ea4D {
    /* 00 */ u8 pad_00[0x48];
    /* 48 */ u16 mAngles[4];
    /* 50 */ Unk02066ea4E mParticles[EFFECT_PARTICLE_COUNT];
};

u32 GetFlashPlttAddress(PolygonEffectMgr *mgr, s32 index);
void InitFlashPalettes(PolygonEffectMgr *mgr);
void FindOrLoadEffectTexture(PolygonEffectMgr *mgr, s32 textureIndex, u32 *texAddress, u32 *plttAddress);
void DrawParticlePolygonEffects(PolygonEffectMgr *mgr);
void AddPolygonEffectsToZSort(PolygonEffectMgr *mgr);
void UpdatePolygonEffects(PolygonEffectMgr *mgr);

void SpawnJaggedBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *position, Vec3 *direction,
                           u8 textureKind, s16 widthScale, Unk02003260A *owner, s32 typeBits, u16 hitMask,
                           s32 depthLayer, s32 extent, s32 lifetime, s32 strength);

void SpawnParticleEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Unk02003260A *character, s32 lifetime);
void SpawnRepeatingParticleEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Unk02003260A *character, s32 lifetime);

extern s32 gLastPolygonEffectId;
