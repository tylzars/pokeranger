#include "main/code_0206b158.h"
#include "main/code_0206e77c.h"
#include "main/code_02047210.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectHitCallbackBySerial(EffectMgr *manager, EffectHandle *handle, void (*callback)(HitArea *, HitArea *)) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            SetEffectHitCallback(effect, callback);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mHitCallback = callback;
            }
        }
    }
}

void SetEffectViewCullBySerial(EffectMgr *manager, EffectHandle *handle, s32 cull) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            effect->mCullDisabled = cull == 0 ? 1 : 0;
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mCullDisabled = cull == 0 ? 1 : 0;
            }
        }
    }
}

EffectControl *FindFirstEffectBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            manager->mFindMatchIndex = 1;
            return effect;
        }
    }
    return NULL;
}

// Gives a new effect a hit area in the name of the emitter's owner, if the emitter can hit anything.
void AddEffectHitArea(EffectMgr *manager, EffectEmitter *emitter, EffectControl *effect) {
    HitArea *area;
    effect->mTargetMask = emitter->mTargetMask;
    if (emitter->mTargetMask != 0 && manager->mHitAreas != NULL) {
        Character *character = emitter->mOwner.GetCharacter();
        s32 extent;
        s32 holeExtent;
        s32 size;
        effect->mHitAreaSerial = AddHitArea(&manager->mHitAreas->mActiveList, character, &emitter->mPos, 0, 0x1000,
                                            0x1000, emitter->mStrength);
        area = FindHitArea(&manager->mHitAreas->mActiveList, effect->mHitAreaSerial);
        if (area != NULL) {
            area->mKindBits = effect->mHitKindBits;
            area->mTargetMask = emitter->mTargetMask;
            area->mPos.x = emitter->mPos.x;
            area->mPos.y = emitter->mPos.y;
            area->mPos.z = emitter->mPos.z;
            if (effect->mHitAreaDisabled != 0) {
                area->mFlags &= ~HIT_AREA_FLAG_ENABLED;
            }
            size = effect->mStartSize >> 4;
            extent = MUL_FIXED12_ROUNDED(effect->mHitExtentScale, size);
            holeExtent = MUL_FIXED12_ROUNDED(effect->mHitHoleExtentScale, size);
            if (effect->mEffectScaleX != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, effect->mEffectScaleX);
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, effect->mEffectScaleX);
            }
            area->mExtent = extent;
            area->mHoleExtent = holeExtent;
            area->mScaledExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mExtent);
            area->mScaledHoleExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mHoleExtent);
            area->mVelocity.x = emitter->mVelocity.x;
            area->mVelocity.y = emitter->mVelocity.y;
            area->mVelocity.z = emitter->mVelocity.z;
            area->mEffect = effect;
            if (emitter->mHitCallback != NULL) {
                area->mHitCallback = emitter->mHitCallback;
            }
        }
    }
}
