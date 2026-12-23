#include "main/code_0206ed30.h"

#pragma thumb off

void SetEmitterScale(Unk0206a318C *handle, Vec3 *scale) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mUnk_04) {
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

void SetEmitterAlphaMax(Unk0206a318C *handle, s32 alpha) {
    EffectEmitter *emitter;
    BOOL isSame;
    BOOL isUsed;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        emitter->mAlphaMax = (u8) alpha;
    }
}
