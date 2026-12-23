#include "main/code_0206ee78.h"
#include "main/code_0206e808.h"

#pragma thumb off

void SetEmitterOffset(Unk0206a318C *handle, const Vec3 *offset) {
    BOOL isSame;
    BOOL isUsed;
    Unk0206a318B *emitter;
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
        if (IsBillboardEffectId(emitter->mUnk_00)) {
            emitter->mUnk_10.x = offset->x;
            emitter->mUnk_10.y = offset->y;
            emitter->mUnk_10.z = offset->z;
        }
    }
}
