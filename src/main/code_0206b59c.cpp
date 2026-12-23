#include "main/code_0206b59c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectScaleBySerial(Unk020519ccH *manager, Unk0206a318C *handle, Vec3 *scale) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            effect->mUnk_2e8 = scale->x;
            effect->mUnk_2ea = scale->y;
            effect->mUnk_2ec = scale->z;
            RefreshEffectScale(effect);
        }
        effect = effect->mUnk_360;
    }
}

s32 GetEffectScaleXBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            if (effect->mUnk_339_0 != EFFECT_STATE_FREE) {
                return effect->mUnk_2e8;
            }
        }
        effect = effect->mUnk_360;
    }
    return 0x1000;
}

// Always 1.0: the walk reads no object
s32 GetEffectAxisScaleBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 axis) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        effect = effect->mUnk_360;
    }
    return 0x1000;
}

s32 GetEffectScaleYBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    return GetEffectAxisScaleBySerial(manager, handle, 1);
}

s32 GetEffectScaleZBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    return GetEffectAxisScaleBySerial(manager, handle, 2);
}

void SetEffectAlphaMaxBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 alpha) {
    u8 alphaByte = alpha;
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            effect->mUnk_2f4_0 = alphaByte;
        }
        effect = effect->mUnk_360;
    }
}

void SetEffectHiddenBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 hidden) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            if (hidden != 0) {
                effect->mDrawFlags |= 1;
            } else {
                effect->mDrawFlags &= ~1;
            }
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        Unk0206e77c *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mUnk_04 == emitter->mSerial) {
                emitter->mHidden = TRUE;
            }
        }
    }
}
