#include "main/code_0206ec50.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void AimEffectAtPoint(EffectHandle *handle, Vec3 *point) {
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
    AimEmitterAtPoint(emitter, point);
}
