#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020b62ac.h"
#include "main/code_02003260.h"
#include "main/code_0206549c.h"

#pragma thumb off

PolygonEffectMgr *gPolygonEffectMgr;

BOOL IsCurveBeamComplete(PolygonEffectRef *ref) {
    PolygonEffect *effect = FindPolygonEffectById(gPolygonEffectMgr->mEffects, ref->mId);
    if (effect != NULL && effect->mKind == POLYGON_EFFECT_CURVE_BEAM &&
        effect->mCurveBeamParams.mElapsedFrames >= CURVE_BEAM_FRAME_COUNT) {
        return TRUE;
    }
    return FALSE;
}

void SetCurveBeamStart(PolygonEffectRef *ref, Vec3 *start) {
    PolygonEffect *effect = FindPolygonEffectById(gPolygonEffectMgr->mEffects, ref->mId);
    if (effect == NULL) {
        return;
    }
    if (effect->mKind != POLYGON_EFFECT_CURVE_BEAM) {
        return;
    }
    effect->mCurveBeamParams.mStart.x = start->x;
    effect->mCurveBeamParams.mStart.y = start->y;
    effect->mCurveBeamParams.mStart.z = start->z;
}

PolygonEffect::PolygonEffect() {
    mId = 0;
    mPresent = FALSE;
    mKind = POLYGON_EFFECT_NONE;
    mEffectHandle.mEmitter = NULL;
    mEffectHandle.mSerial = 0;
    mCharacter.mCharacter = NULL;
}

EffectTextureSlot::EffectTextureSlot() {
    ConstructTextureVram(&mVram);
}

PolygonEffectMgr::PolygonEffectMgr() {
    s32 i;
    __cxa_vec_ctor(mFlashVram, 2, 12, (void (*)(void *)) ConstructTextureVram, (void (*)(void *)) DestructTextureVram);
    gPolygonEffectMgr = this;
    mWhitePaletteData = AllocBlock(32);
    mRedPaletteData = AllocBlock(32);
    for (i = 0; i < EFFECT_TEXTURE_SLOT_COUNT; i++) {
        mTextureSlots[i].mTexelData = AllocBlock(1024);
        mTextureSlots[i].mPaletteData = AllocBlock(32);
        mTextureSlots[i].mTextureIndex = -1;
    }
    InitFlashPalettes(this);
}

PolygonEffectMgr::~PolygonEffectMgr() {
    s32 i;
    for (i = 0; i < EFFECT_TEXTURE_SLOT_COUNT; i++) {
        FreeBlock(mTextureSlots[i].mTexelData);
        FreeBlock(mTextureSlots[i].mPaletteData);
    }
    FreeBlock(mRedPaletteData);
    FreeBlock(mWhitePaletteData);
    gPolygonEffectMgr = NULL;
    __cxa_vec_cleanup(mFlashVram, 2, 12, (void (*)(void *)) DestructTextureVram);
}

EffectTextureSlot::~EffectTextureSlot() {
    DestructTextureVram(&mVram);
}
