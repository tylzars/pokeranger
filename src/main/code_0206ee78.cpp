#include "main/code_0206ee78.h"
#include "main/code_0206e808.h"

#pragma thumb off

void SetEmitterOffset(EffectHandle *handle, const Vec3 *offset) {
    BOOL isSame;
    BOOL isUsed;
    EffectEmitter *emitter;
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
        if (IsBillboardEffectId(emitter->mEffectId)) {
            emitter->mOffset.x = offset->x;
            emitter->mOffset.y = offset->y;
            emitter->mOffset.z = offset->z;
        }
    }
}
