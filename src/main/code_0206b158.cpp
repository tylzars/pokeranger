#include "main/code_0206b158.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectHitCallbackBySerial(EffectMgr *manager, Unk0206a318C *handle,
                                  void (*callback)(Unk02024a4c *, Unk020655e0 *)) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mUnk_04 == effect->mSerial) {
            SetEffectHitCallback(effect, callback);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        Unk0206e77c *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mUnk_04 == emitter->mSerial) {
                emitter->mHitCallback = callback;
            }
        }
    }
}

void SetEffectViewCullBySerial(EffectMgr *manager, Unk0206a318C *handle, s32 cull) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mUnk_04 == effect->mSerial) {
            effect->mCullDisabled = (u8) (cull == 0 ? 1 : 0);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        Unk0206e77c *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mUnk_04 == emitter->mSerial) {
                emitter->mCullDisabled = (u8) (cull == 0 ? 1 : 0);
            }
        }
    }
}

EffectControl *FindFirstEffectBySerial(EffectMgr *manager, Unk0206a318C *handle) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mUnk_04 == effect->mSerial) {
            manager->mFindMatchIndex = 1;
            return effect;
        }
    }
    return NULL;
}

void AddEffectHitArea(Unk0206a944 *manager, EffectEmitter *emitter, EffectControl *effect) {
    HitArea *area;
    effect->mTargetMask = emitter->mTargetMask;
    if (emitter->mTargetMask != 0 && manager->mHitAreas != NULL) {
        Unk02003260A *character = IsCharacterHandleValid(&emitter->mOwner) != 0 ? emitter->mOwner.mCharacter : 0;
        s32 extent;
        s32 holeExtent;
        s32 size;
        effect->mHitAreaSerial =
            AddHitArea(manager->mHitAreas, character, &emitter->mPos, 0, 0x1000, 0x1000, emitter->mStrength);
        area = FindHitArea(manager->mHitAreas, effect->mHitAreaSerial);
        if (area != NULL) {
            area->mKindBits = effect->mHitKindBits;
            area->mTargetMask = emitter->mTargetMask;
            area->mPosX = emitter->mPos.x;
            area->mPosY = emitter->mPos.y;
            area->mPosZ = emitter->mPos.z;
            if (effect->mHitAreaDisabled != 0) {
                area->mFlags &= ~1;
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
            area->mVelocityX = emitter->mVelocity.x;
            area->mVelocityY = emitter->mVelocity.y;
            area->mVelocityZ = emitter->mVelocity.z;
            area->mEffect = effect;
            if (emitter->mHitCallback != NULL) {
                area->mHitCallback = emitter->mHitCallback;
            }
        }
    }
}
