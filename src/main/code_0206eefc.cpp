#include "main/code_0206eefc.h"
#include "main/code_0206e838.h"

#pragma thumb off

void SetEmitterPos(Unk0206a318C *handle, Vec3 *position) {
    Unk0206a318B *emitter;
    BOOL isSame;
    BOOL isUsed;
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
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter) {
        if (IsPolygonEffectId(emitter->mUnk_00)) {
            emitter->mUnk_04.x = position->x;
            emitter->mUnk_04.y = position->y;
            emitter->mUnk_04.z = position->z;
        } else if (!IsSequenceEffectId(emitter->mUnk_00)) {
            emitter->mUnk_04.x = position->x;
            emitter->mUnk_04.y = position->y;
            emitter->mUnk_04.z = position->z;
        }
    }
}
