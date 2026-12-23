#include "main/code_0206e888.h"
#include "main/code_0206b158.h"
#include "main/code_0206b530.h"
#include "main/code_0206b59c.h"
#include "main/code_0206ed30.h"

#pragma thumb off

// A handle outlives its emitter slot: the effects it made are still found by serial.
void SetEffectScale(EffectHandle *handle, Vec3 *scale) {
    SetEmitterScale(handle, scale);
    if (handle->mEmitter != NULL) {
        SetEffectScaleBySerial(handle->mEmitter->mManager, handle, scale);
    }
}

s32 GetEffectScaleX(EffectHandle *handle) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
    EffectEmitter *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mScaleX;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleXBySerial(emitter->mManager, handle);
}

s32 GetEffectScaleY(EffectHandle *handle) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
    EffectEmitter *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mScaleY;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleYBySerial(emitter->mManager, handle);
}

s32 GetEffectScaleZ(EffectHandle *handle) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
    EffectEmitter *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mScaleZ;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleZBySerial(emitter->mManager, handle);
}

void SetEffectAlphaMax(EffectHandle *handle, s32 alpha) {
    SetEmitterAlphaMax(handle, alpha);
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        SetEffectAlphaMaxBySerial(handle->mEmitter->mManager, handle, alpha);
    }
}

void SetEffectHidden(EffectHandle *handle, BOOL hidden) {
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        SetEffectHiddenBySerial(handle->mEmitter->mManager, handle, hidden);
    }
}

void SetEffectViewCull(EffectHandle *handle, BOOL canCull) {
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        SetEffectViewCullBySerial(handle->mEmitter->mManager, handle, canCull);
    }
}

void RequestEffectFinish(EffectHandle *handle) {
    if (handle->mEmitter != NULL && handle->mEmitter->mManager != NULL) {
        RequestEffectFinishBySerial(handle->mEmitter->mManager, handle);
    }
}
