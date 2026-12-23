#include "main/code_0206b59c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectScaleBySerial(EffectMgr *manager, EffectHandle *handle, Vec3 *scale) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            effect->mEffectScaleX = scale->x;
            effect->mEffectScaleY = scale->y;
            effect->mEffectScaleZ = scale->z;
            RefreshEffectScale(effect);
        }
        effect = effect->mNextEffect;
    }
}

s32 GetEffectScaleXBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            if (effect->mState != EFFECT_STATE_FREE) {
                return effect->mEffectScaleX;
            }
        }
        effect = effect->mNextEffect;
    }
    return 0x1000;
}

// Always 1.0: the walk reads no object
s32 GetEffectAxisScaleBySerial(EffectMgr *manager, EffectHandle *handle, s32 axis) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        effect = effect->mNextEffect;
    }
    return 0x1000;
}

s32 GetEffectScaleYBySerial(EffectMgr *manager, EffectHandle *handle) {
    return GetEffectAxisScaleBySerial(manager, handle, EFFECT_AXIS_Y);
}

s32 GetEffectScaleZBySerial(EffectMgr *manager, EffectHandle *handle) {
    return GetEffectAxisScaleBySerial(manager, handle, EFFECT_AXIS_Z);
}

void SetEffectAlphaMaxBySerial(EffectMgr *manager, EffectHandle *handle, s32 alpha) {
    u8 alphaByte = alpha;
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial) {
            effect->mAlphaMax = alphaByte;
        }
        effect = effect->mNextEffect;
    }
}

void SetEffectHiddenBySerial(EffectMgr *manager, EffectHandle *handle, BOOL hidden) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            if (hidden != 0) {
                effect->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
            } else {
                effect->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
            }
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mHidden = TRUE;
            }
        }
    }
}
