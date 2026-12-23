#include "main/code_0206a318.h"

#pragma thumb off

void SetEmitterUniformScale(EffectHandle *handle, s32 scale) {
    s32 serial;
    EffectEmitter *emitter;
    BOOL isSame = FALSE;
    BOOL isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter != NULL && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        serial = handle->mUnk_04;
        if (emitter->mSerial == serial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter != NULL) {
        emitter->mScaleX = scale;
        emitter->mScaleY = scale;
        emitter->mScaleZ = scale;
    }
}
