#pragma once

#include "types.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Effect/polygon_effect_set_ref.h"
#include "Graphics/palette_blend.h"
#include "Graphics/texture_vram.h"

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
