#include "main/code_0206a318.h"

#pragma thumb off

void SetEmitterUniformScale(Unk0206a318C *handle, s32 scale) {
    s32 serial;
    Unk0206a318B *emitter;
    BOOL isSame = FALSE;
    BOOL isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter != NULL && emitter->mUnk_00 != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        serial = handle->mUnk_04;
        if (emitter->mUnk_4c == serial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        emitter = NULL;
    }
    if (emitter != NULL) {
        emitter->mUnk_34 = scale;
        emitter->mUnk_36 = scale;
        emitter->mUnk_38 = scale;
    }
}
