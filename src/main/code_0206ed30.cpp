#include "main/code_0206ed30.h"

#pragma thumb off

void SetEmitterScale(Unk0206a318C *handle, Vec3 *scale) {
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
        emitter->mUnk_34 = scale->x;
        emitter->mUnk_36 = scale->y;
        emitter->mUnk_38 = scale->z;
    }
}

void SetEmitterAlphaMax(Unk0206a318C *handle, s32 alpha) {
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
        emitter->mUnk_3e_0 = (u8) alpha;
    }
}
