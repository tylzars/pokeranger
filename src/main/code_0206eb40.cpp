#include "main/code_0206eb40.h"
#include "main/code_0206b798.h"
#include "main/code_0206e838.h"
#include "main/code_0206eefc.h"
#include "main/code_0206ee78.h"

#pragma thumb off

Vec3 *GetEffectPos(Unk0206a318C *handle) {
    if (handle->mEmitter != NULL) {
        if (handle->mEmitter != NULL && handle->mEmitter->mEffectId != 0 &&
            handle->mEmitter->mSerial == handle->mUnk_04) {
            if (IsSequenceEffectId(handle->mEmitter->mEffectId) == 0) {
                return &handle->mEmitter->mPos;
            }
        }
        return GetEffectPosBySerial(handle->mEmitter->mManager, handle);
    }
    return NULL;
}

// Moves the emitter, and puts the effects of move kind 9 at their offset from the point.
void PlaceFollowEffect(Unk0206a318C *handle, Vec3 *position) {
    SetEmitterPos(handle, position);
    if (handle->mEmitter != NULL) {
        PlaceFollowEffectBySerial(handle->mEmitter->mManager, handle, position);
    }
}

void SetEffectOffset(Unk0206a318C *handle, const Vec3 &offset) {
    SetEmitterOffset(handle, &offset);
    if (handle->mEmitter != NULL) {
        SetEffectOffsetBySerial(handle->mEmitter->mManager, handle, &offset);
    }
}
