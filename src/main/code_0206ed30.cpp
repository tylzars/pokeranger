#include "main/code_0206ed30.h"

#pragma thumb off

void SetEmitterScale(EffectHandle *handle, Vec3 *scale) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        emitter->mScaleX = scale->x;
        emitter->mScaleY = scale->y;
        emitter->mScaleZ = scale->z;
    }
}

void SetEmitterAlphaMax(EffectHandle *handle, s32 alpha) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        emitter->mAlphaMax = alpha;
    }
}
