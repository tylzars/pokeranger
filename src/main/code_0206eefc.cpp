#include "main/code_0206eefc.h"
#include "main/code_0206e838.h"

#pragma thumb off

void SetEmitterPos(Unk0206a318C *handle, Vec3 *position) {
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
        if (emitter->mSerial == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        if (IsPolygonEffectId(emitter->mEffectId)) {
            emitter->mPos.x = position->x;
            emitter->mPos.y = position->y;
            emitter->mPos.z = position->z;
        } else if (!IsSequenceEffectId(emitter->mEffectId)) {
            emitter->mPos.x = position->x;
            emitter->mPos.y = position->y;
            emitter->mPos.z = position->z;
        }
    }
}
