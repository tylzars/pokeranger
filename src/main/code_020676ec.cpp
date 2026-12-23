#include "main/code_020676ec.h"
#include "main/code_020679ec.h"
#include "main/code_02065328.h"
#include "main/code_0206549c.h"
#include "main/code_0206a390.h"
#include "main/code_02007818.h"
#include "main/code_020687d0.h"
#include "main/code_02067a20.h"
#include "main/code_02003260.h"
#include "fixed_vector_math_4.h"
#include "main/code_02066e28.h"
#include "main/code_02047210.h"

#pragma thumb off

// Takes a free polygon effect for the beam, with hit areas when hitMask is set; ref gets NULL if none.
void SpawnCurveBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *start, Vec3 *end, Character *owner,
                          s32 typeBits, u16 hitMask, s32 lifetime, s32 strength) {
    PolygonEffect *effect;
    CurveBeamParams *words;
    EffectEmitter *emitter;
    Vec3 direction;
    EffectHandle handle;
    HitArea *area;
    HitAreaList *areas;
    s32 index;
    s32 sixth;

    effect = FindFreePolygonEffect(mgr->mEffects);
    if (effect != NULL) {
        gLastPolygonEffectId++;
        if (gLastPolygonEffectId == 0) {
            gLastPolygonEffectId = 1;
        }
        effect->mId = gLastPolygonEffectId;
        effect->mPresent = TRUE;
        effect->mKind = POLYGON_EFFECT_CURVE_BEAM;
        effect->mDepthLayer = 1;
        effect->mLifeTimer = lifetime;
        emitter = NULL;
        effect->mEffectHandle.mEmitter = emitter;
        if (emitter != NULL) {
            effect->mEffectHandle.mSerial = emitter->mSerial;
        } else {
            effect->mEffectHandle.mSerial = 0;
        }
        SetCharacterHandle(&effect->mCharacter, NULL);
        effect->mCurveBeamParams.mStart.x = start->x;
        effect->mCurveBeamParams.mStart.y = start->y;
        effect->mCurveBeamParams.mStart.z = start->z;
        effect->mCurveBeamParams.mEnd.x = end->x;
        effect->mCurveBeamParams.mEnd.y = end->y;
        effect->mCurveBeamParams.mEnd.z = end->z;
        effect->mCurveBeamParams.mMidpoint.x = start->x + ((end->x - start->x) >> 1);
        effect->mCurveBeamParams.mMidpoint.y = start->y + ((end->y - start->y) >> 1);
        effect->mCurveBeamParams.mMidpoint.z = start->z + ((end->z - start->z) >> 1);
        effect->mCurveBeamParams.mElapsedFrames = 0;
        effect->mCurveBeamParams.mSortPosition.x = start->x;
        effect->mCurveBeamParams.mSortPosition.y = start->y;
        effect->mCurveBeamParams.mSortPosition.z = start->z;
        effect->mCurveBeamParams.mSpawnSortPosition.x = effect->mCurveBeamParams.mSortPosition.x;
        effect->mCurveBeamParams.mSpawnSortPosition.y = effect->mCurveBeamParams.mSortPosition.y;
        effect->mCurveBeamParams.mSpawnSortPosition.z = effect->mCurveBeamParams.mSortPosition.z;
        effect->mCurveBeamParams.mAttachedEffectPosition.x = effect->mCurveBeamParams.mSortPosition.x;
        effect->mCurveBeamParams.mAttachedEffectPosition.y = effect->mCurveBeamParams.mSortPosition.y;
        effect->mCurveBeamParams.mAttachedEffectPosition.z = effect->mCurveBeamParams.mSortPosition.z;
        VEC_Subtract(start, end, &direction);
        VEC_Normalize(&direction, &direction);
        effect->mCurveBeamParams.mUnk_08 = direction.x << 1;
        effect->mCurveBeamParams.mUnk_0c = 0;
        effect->mCurveBeamParams.mUnk_10 =
            MUL_FIXED12_ROUNDED(direction.z << 1, direction.x < 0 ? -direction.x : direction.x);
        sixth = direction.x / 6;
        effect->mCurveBeamParams.mUnk_04 = sixth < 0 ? -sixth : sixth;
        words = &effect->mCurveBeamParams;
        effect->mCurveBeamParams.mUseHitAreas = hitMask;
        if (hitMask != 0 && gMapMgr->mCurrentMap != NULL) {
            for (index = 0; index < POLYGON_EFFECT_HIT_AREA_COUNT; index++) {
                areas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
                words->mHitAreaIds[index] = AddHitArea(areas, owner, NULL, NULL, 0x1000, 0x1000, strength);
                if (words->mHitAreaIds[index] != 0) {
                    area = FindHitArea(areas, words->mHitAreaIds[index]);
                    if (area != NULL) {
                        area->mKindBits = typeBits;
                        area->mTargetMask = hitMask;
                    }
                }
            }
        }
        SetEffectHandle(&handle, SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x105, owner,
                                             &effect->mCurveBeamParams.mAttachedEffectPosition, 0, 0, 0, hitMask, 0,
                                             EFFECT_END_ANIM_LOOPS));
        effect->mEffectHandle.mEmitter = handle.mEmitter;
        effect->mEffectHandle.mSerial = handle.mSerial;
        UpdatePolygonEffect(effect);
    }
    SetPolygonEffectRef(ref, effect);
}
