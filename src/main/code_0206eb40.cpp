#include "main/code_0206eb40.h"
#include "main/code_0206b798.h"
#include "main/code_0206e838.h"
#include "main/code_0206eefc.h"
#include "main/code_0206ee78.h"

#pragma thumb off

Vec3 *GetEffectPos(Unk0206a318C *handle) {
    if (handle->mUnk_00 != NULL) {
        if (handle->mUnk_00 != NULL && handle->mUnk_00->mUnk_00 != 0 && handle->mUnk_00->mUnk_4c == handle->mUnk_04) {
            if (IsSequenceEffectId(handle->mUnk_00->mUnk_00) == 0) {
                return &handle->mUnk_00->mUnk_04;
            }
        }
        return GetEffectPosBySerial(handle->mUnk_00->mUnk_58_p, handle);
    }
    return NULL;
}

// Moves the emitter, and puts the effects of move kind 9 at their offset from the point.
void PlaceFollowEffect(Unk0206a318C *handle, Vec3 *position) {
    SetEmitterPos(handle, position);
    if (handle->mUnk_00 != NULL) {
        PlaceFollowEffectBySerial(handle->mUnk_00->mUnk_58_p, handle, position);
    }
}

void SetEffectOffset(void *rawHandle, const Vec3 *offset) {
    Unk0206a318C *handle = (Unk0206a318C *) rawHandle;
    SetEmitterOffset(handle, offset);
    if (handle->mUnk_00 != NULL) {
        SetEffectOffsetBySerial(handle->mUnk_00->mUnk_58_p, handle, offset);
    }
}
