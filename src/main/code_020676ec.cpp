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

void SpawnCurveBeamEffect(PolygonEffectRef *ref, PolygonEffectMgr *mgr, Vec3 *start, Vec3 *end, Pokemon *owner,
                          s32 typeBits, u16 hitMask, s32 lifetime, s32 strength) {
    PolygonEffect *effect;
    EffectEmitter *emitter;
    Vec3 direction;
    Unk0206a318C handle;
    HitArea *area;
    HitAreaList *areas;
    s32 *words;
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
        effect->mEffectHandle.mUnk_00 = emitter;
        if (emitter != NULL) {
            effect->mEffectHandle.mUnk_04 = emitter->mSerial;
        } else {
            effect->mEffectHandle.mUnk_04 = 0;
        }
        SetCharacterHandle(&effect->mCharacter, NULL);
        effect->mCurveStart.x = start->x;
        effect->mCurveStart.y = start->y;
        effect->mCurveStart.z = start->z;
        effect->mCurveEnd.x = end->x;
        effect->mCurveEnd.y = end->y;
        effect->mCurveEnd.z = end->z;
        effect->mUnk_5c.x = start->x + ((end->x - start->x) >> 1);
        effect->mUnk_5c.y = start->y + ((end->y - start->y) >> 1);
        effect->mUnk_5c.z = start->z + ((end->z - start->z) >> 1);
        effect->mParams = 0;
        effect->mSortPosition.x = start->x;
        effect->mSortPosition.y = start->y;
        effect->mSortPosition.z = start->z;
        effect->mUnk_8c.x = effect->mSortPosition.x;
        effect->mUnk_8c.y = effect->mSortPosition.y;
        effect->mUnk_8c.z = effect->mSortPosition.z;
        effect->mAttachedEffectPosition.x = effect->mSortPosition.x;
        effect->mAttachedEffectPosition.y = effect->mSortPosition.y;
        effect->mAttachedEffectPosition.z = effect->mSortPosition.z;
        VEC_Subtract(start, end, &direction);
        VEC_Normalize(&direction, &direction);
        effect->mUnk_44 = direction.x << 1;
        effect->mUnk_48 = 0;
        effect->mUnk_4c = MUL_FIXED12_ROUNDED(direction.z << 1, direction.x < 0 ? -direction.x : direction.x);
        sixth = direction.x / 6;
        effect->mUnk_40 = sixth < 0 ? -sixth : sixth;
        words = (s32 *) &effect->mParams;
        effect->mUseHitAreas = hitMask;
        if (hitMask != 0 && gMapMgr->mCurrentMap != NULL) {
            for (index = 0; index < POLYGON_EFFECT_HIT_AREA_COUNT; index++) {
                areas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
                (words + 30)[index] = AddHitArea(areas, owner, NULL, NULL, 0x1000, 0x1000, strength);
                if ((words + 30)[index] != 0) {
                    area = FindHitArea(areas, (words + 30)[index]);
                    if (area != NULL) {
                        area->mKindBits = typeBits;
                        area->mTargetMask = hitMask;
                    }
                }
            }
        }
        SetEffectHandle(&handle,
                        SpawnEffect(&gMapMgr->mCurrentMap->mEffectMgr, 0x105, owner, &effect->mAttachedEffectPosition,
                                    0, 0, 0, hitMask, 0, EFFECT_END_ANIM_LOOPS));
        effect->mEffectHandle.mUnk_00 = handle.mUnk_00;
        effect->mEffectHandle.mUnk_04 = handle.mUnk_04;
        UpdatePolygonEffect(effect);
    }
    SetPolygonEffectRef(ref, effect);
}
