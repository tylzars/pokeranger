#include "main/code_0206b158.h"

#pragma thumb off

void SetEffectHitCallbackBySerial(Unk020519ccH *manager, Unk0206a318C *handle,
                                  void (*callback)(Unk02024a4c *, Unk020655e0 *)) {
    Unk020655e0B *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (handle->mUnk_04 == effect->mUnk_354) {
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

void SetEffectViewCullBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 cull) {
    Unk020655e0B *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            effect->mUnk_33b_6 = (u8) (cull == 0 ? 1 : 0);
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

Unk020655e0B *FindFirstEffectBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    Unk020655e0B *effect;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            manager->mUnk_0014 = 1;
            return effect;
        }
    }
    return NULL;
}

void AddEffectHitArea(Unk0206a944 *manager, Unk0206a318B *emitter, Unk020655e0B *effect) {
    HitArea *area;
    effect->mUnk_302 = emitter->mUnk_2e;
    if (emitter->mUnk_2e != 0 && manager->mHitAreas != NULL) {
        Unk02003260A *character = IsCharacterHandleValid(&emitter->mUnk_50) != 0 ? emitter->mUnk_50.mUnk_00 : 0;
        s32 extent;
        s32 holeExtent;
        s32 size;
        effect->mUnk_304 =
            AddHitArea(manager->mHitAreas, character, &emitter->mUnk_04, 0, 0x1000, 0x1000, emitter->mUnk_3a);
        area = FindHitArea(manager->mHitAreas, effect->mUnk_304);
        if (area != NULL) {
            area->mKindBits = effect->mUnk_2f8;
            area->mTargetMask = emitter->mUnk_2e;
            area->mPosX = emitter->mUnk_04.x;
            area->mPosY = emitter->mUnk_04.y;
            area->mPosZ = emitter->mUnk_04.z;
            if (effect->mUnk_33b_3 != 0) {
                area->mFlags &= ~1;
            }
            size = effect->mUnk_314 >> 4;
            extent = MUL_FIXED12_ROUNDED(effect->mUnk_30c, size);
            holeExtent = MUL_FIXED12_ROUNDED(effect->mUnk_310, size);
            if (effect->mUnk_2e8 != 0x1000) {
                extent = MUL_FIXED12_ROUNDED(extent, effect->mUnk_2e8);
                holeExtent = MUL_FIXED12_ROUNDED(holeExtent, effect->mUnk_2e8);
            }
            area->mExtent = extent;
            area->mHoleExtent = holeExtent;
            area->mScaledExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mExtent);
            area->mScaledHoleExtent = MUL_FIXED12_ROUNDED(area->mScale, area->mHoleExtent);
            area->mVelocityX = emitter->mUnk_1c.x;
            area->mVelocityY = emitter->mUnk_1c.y;
            area->mVelocityZ = emitter->mUnk_1c.z;
            area->mEffect = effect;
            if (emitter->mUnk_5c != NULL) {
                area->mHitCallback = emitter->mUnk_5c;
            }
        }
    }
}
