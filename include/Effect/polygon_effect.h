#pragma once

#include "types.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect_set_ref.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Collision/hit_area_effect_bonus.h"
#include "Effect/effect_stop_by_serial.h"
#include "Character/character_handle.h"
#include "Math/sin_cos.h"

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
