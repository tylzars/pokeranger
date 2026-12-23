#pragma once

#include "types.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"
#include "Character/character.h"
#include "Effect/effect_handle.h"
#include "Character/character_handle.h"
#include "Math/sin_cos.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Character/character_handle_struct.h"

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

struct EffectParticle {
    /* 00 */ s16 mOffsetX;
    /* 02 */ s16 mOffsetY;
    /* 04 */ s16 mVelocityX;
    /* 06 */ s16 mVelocityY;
    /* 08 */ u16 mColor;
    /* 0a */ s16 mScale;
    /* 0c */ s16 mShape;
};

struct ParticleEffectParams {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ u16 mSpinAngle;
    /* 0e */ u16 mFirstTiltAngle;
    /* 10 */ u16 mSwayAngle;
    /* 12 */ u16 mSecondTiltAngle;
    /* 14 */ EffectParticle mParticles[EFFECT_PARTICLE_COUNT];
};

struct CurveBeamParams {
    /* 00 */ u32 mElapsedFrames;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ Vec3 mStart;
    /* 20 */ Vec3 mMidpoint;
    /* 2c */ Vec3 mEnd;
    /* 38 */ Vec3 mSortPosition;
    /* 44 */ Vec3 mAttachedEffectPosition;
    /* 50 */ Vec3 mSpawnSortPosition;
    /* 5c */ u8 pad_5c[0x18];
    /* 74 */ u8 mUseHitAreas;
    /* 75 */ u8 pad_75[3];
    /* 78 */ s32 mHitAreaIds[POLYGON_EFFECT_HIT_AREA_COUNT];
};

struct JaggedBeamParams {
    /* 00 */ Vec3 mStart;
    /* 0c */ u8 mTextureKind : 4;
    /* 0c */ u8 mFlashing : 1;
    /* 0c */ u8 pad_c_5 : 3;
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
};

struct PolygonEffect : public ZSort {
    PolygonEffect();
    virtual ~PolygonEffect() {}
    virtual Vec3 *GetPosition();
    virtual void Draw();

    /* 030 */ s32 mId;
    /* 034 */ u8 mPresent;
    /* 035 */ u8 mKind;
    /* 036 */ u8 mDepthLayer;
    /* 037 */ u8 pad_037;
    /* 038 */ u16 mLifeTimer;
    /* 03a */ u8 pad_03a[2];
    union {
        /* 03c */ JaggedBeamParams mParams;
        /* 03c */ CurveBeamParams mCurveBeamParams;
        /* 03c */ ParticleEffectParams mParticleParams;
        /* 03c */ u16 mRepeatFrames;
    };
    /* 130 */ EffectHandle mEffectHandle;
    /* 138 */ CharacterHandle mCharacter;
};

PolygonEffect *FindPolygonEffectById(PolygonEffect *effects, s32 effectId);

struct PolygonEffect;
struct PolygonEffectRef;

u32 GetFlashPlttAddress(PolygonEffectMgr *mgr, s32 index);
void InitFlashPalettes(PolygonEffectMgr *mgr);
void FindOrLoadEffectTexture(PolygonEffectMgr *mgr, s32 textureIndex, u32 *texAddress, u32 *plttAddress);
void DrawParticlePolygonEffects(PolygonEffectMgr *mgr);
void AddPolygonEffectsToZSort(PolygonEffectMgr *mgr);
void UpdatePolygonEffects(PolygonEffectMgr *mgr);

void SpawnJaggedBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *position, Vec3 *direction,
                           u8 textureKind, s16 widthScale, Character *owner, s32 typeBits, u16 hitMask, s32 depthLayer,
                           s32 extent, s32 lifetime, s32 strength);

void SpawnParticleEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Character *character, s32 lifetime);
void SpawnRepeatingParticleEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Character *character, s32 lifetime);

extern s32 gLastPolygonEffectId;

typedef struct PolygonEffectRef {
    /* 00 */ struct PolygonEffect *mEffect;
    /* 04 */ s32 mId;
} PolygonEffectRef;

void SetPolygonEffectRef(PolygonEffectRef *ref, PolygonEffect *effect);

#define EFFECT_TEXTURE_SLOT_COUNT 3
// A cached effect texture and its palette
struct EffectTextureSlot {
    EffectTextureSlot();
    ~EffectTextureSlot();

    /* 00 */ void *mTexelData;
    /* 04 */ void *mPaletteData;
    /* 08 */ u32 mTexAddress;
    /* 0c */ u32 mPlttAddress;
    /* 10 */ TextureVram mVram;
    /* 1c */ s8 mTextureIndex;
    /* 1d */ u8 pad_1d[3];
};

typedef struct PolygonEffectMgr PolygonEffectMgr;
extern PolygonEffectMgr *gPolygonEffectMgr;

// Owns the polygon effects (beams and particles) and their textures
struct PolygonEffectMgr {
    PolygonEffectMgr();
    ~PolygonEffectMgr();

    /* 0000 */ PolygonEffect mEffects[POLYGON_EFFECT_COUNT];
    /* 0f00 */ EffectTextureSlot mTextureSlots[EFFECT_TEXTURE_SLOT_COUNT];
    /* 0f60 */ void *mWhitePaletteData;
    /* 0f64 */ void *mRedPaletteData;
    /* 0f68 */ u32 mWhitePlttAddress;
    /* 0f6c */ u32 mRedPlttAddress;
    /* 0f70 */ TextureVram mFlashVram[2];
};

void SetCurveBeamStart(PolygonEffectRef *ref, Vec3 *start);
BOOL IsCurveBeamComplete(PolygonEffectRef *ref);

class Character;

void SpawnCurveBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *start, Vec3 *end, Character *owner,
                          s32 typeBits, u16 hitMask, s32 lifetime, s32 strength);

PolygonEffect *FindFreePolygonEffect(PolygonEffect *effects);

void RemovePolygonEffectByRef(PolygonEffectRef *ref);

void ComputeCurveBeamPoint(s32 progress, s32 fraction, Vec3 *point);
void UpdateJaggedBeamEffect(PolygonEffect *effect);
void TurnJaggedBeam(PolygonEffect *effect);
void UpdateRepeatingParticleEffect(PolygonEffect *effect);
void UpdateParticleEffect(PolygonEffect *effect);
void UpdateCurveBeamEffect(PolygonEffect *effect);
void UpdatePolygonEffectLifeTimer(PolygonEffect *effect);
char *BuildPolygonEffectPath(char *path, const char *name);

void RemovePolygonEffect(PolygonEffect *effect);

void DrawPolygonEffectIfParticles(PolygonEffect *effect);
void AddPolygonEffectToZSort(PolygonEffect *effect);

void DrawJaggedBeamEffect(PolygonEffect *effect);

void DrawParticleEffect(PolygonEffect *effect);
void DrawCurveBeamEffect(PolygonEffect *effect);
void DrawWhiteQuadEffect(void);
void UpdatePolygonEffect(PolygonEffect *effect);
