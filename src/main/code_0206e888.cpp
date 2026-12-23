#include "main/code_0206e888.h"
#include "main/code_0206b158.h"
#include "main/code_0206b530.h"
#include "main/code_0206b59c.h"
#include "main/code_0206ed30.h"

#pragma thumb off

// A handle outlives its emitter slot: the effects it made are still found by serial.
void SetEffectScale(Unk0206a318C *handle, Vec3 *scale) {
    SetEmitterScale(handle, scale);
    if (handle->mUnk_00 != NULL) {
        SetEffectScaleBySerial(handle->mUnk_00->mUnk_58_p, handle, scale);
    }
}

s32 GetEffectScaleX(Unk0206a318C *handle) {
    BOOL isSame;
    BOOL isUsed;
    Unk0206a318B *emitter;
    Unk0206a318B *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter && emitter->mUnk_00 != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mUnk_4c == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mUnk_34;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleXBySerial(emitter->mUnk_58_p, handle);
}

s32 GetEffectScaleY(Unk0206a318C *handle) {
    BOOL isSame;
    BOOL isUsed;
    Unk0206a318B *emitter;
    Unk0206a318B *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter && emitter->mUnk_00 != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mUnk_4c == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mUnk_36;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleYBySerial(emitter->mUnk_58_p, handle);
}

s32 GetEffectScaleZ(Unk0206a318C *handle) {
    BOOL isSame;
    BOOL isUsed;
    Unk0206a318B *emitter;
    Unk0206a318B *liveEmitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter && emitter->mUnk_00 != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mUnk_4c == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        liveEmitter = emitter;
    } else {
        liveEmitter = NULL;
    }
    if (liveEmitter) {
        return liveEmitter->mUnk_38;
    }
    if (emitter == NULL) {
        return 0x1000;
    }
    return GetEffectScaleZBySerial(emitter->mUnk_58_p, handle);
}

void SetEffectAlphaMax(Unk0206a318C *handle, s32 alpha) {
    SetEmitterAlphaMax(handle, alpha);
    if (handle->mUnk_00 != NULL && handle->mUnk_00->mUnk_58_p != NULL) {
        SetEffectAlphaMaxBySerial(handle->mUnk_00->mUnk_58_p, handle, alpha);
    }
}

void SetEffectHidden(void *rawHandle, s32 hidden) {
    Unk0206a318C *handle = (Unk0206a318C *) rawHandle;
    if (handle->mUnk_00 != NULL && handle->mUnk_00->mUnk_58_p != NULL) {
        SetEffectHiddenBySerial(handle->mUnk_00->mUnk_58_p, handle, hidden);
    }
}

void SetEffectViewCull(void *rawHandle, s32 canCull) {
    Unk0206a318C *handle = (Unk0206a318C *) rawHandle;
    if (handle->mUnk_00 != NULL && handle->mUnk_00->mUnk_58_p != NULL) {
        SetEffectViewCullBySerial(handle->mUnk_00->mUnk_58_p, handle, canCull);
    }
}

void RequestEffectFinish(Unk0206a318C *handle) {
    if (handle->mUnk_00 != NULL && handle->mUnk_00->mUnk_58_p != NULL) {
        RequestEffectFinishBySerial(handle->mUnk_00->mUnk_58_p, handle);
    }
}
