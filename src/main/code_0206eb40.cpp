#include "main/code_0206eb40.h"
#include "main/code_0206b798.h"
#include "main/code_0206e838.h"
#include "main/code_0206eefc.h"
#include "main/code_0206ee78.h"

#pragma thumb off

Vec3 *GetEffectPos(EffectHandle *handle) {
    if (handle->mEmitter != NULL) {
        if (handle->mEmitter != NULL && handle->mEmitter->mEffectId != 0 &&
            handle->mEmitter->mSerial == handle->mSerial) {
            if (IsSequenceEffectId(handle->mEmitter->mEffectId) == FALSE) {
                return &handle->mEmitter->mPos;
            }
        }
        return GetEffectPosBySerial(handle->mEmitter->mManager, handle);
    }
    return NULL;
}

// Moves the emitter, and puts the effects of move kind 9 at their offset from the point.
void PlaceFollowEffect(EffectHandle *handle, Vec3 *position) {
    SetEmitterPos(handle, position);
    if (handle->mEmitter != NULL) {
        PlaceFollowEffectBySerial(handle->mEmitter->mManager, handle, position);
    }
}

void SetEffectOffset(EffectHandle *handle, const Vec3 &offset) {
    SetEmitterOffset(handle, &offset);
    if (handle->mEmitter != NULL) {
        SetEffectOffsetBySerial(handle->mEmitter->mManager, handle, &offset);
    }
}
