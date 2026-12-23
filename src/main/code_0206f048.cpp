#include "main/code_0206a318.h"

#pragma thumb off

void SetEffectHandle(Unk0206a318C *handle, Unk0206a318B *emitter) {
    handle->mUnk_00 = emitter;
    if (emitter != NULL) {
        handle->mUnk_04 = emitter->mUnk_4c;
    } else {
        handle->mUnk_04 = 0;
    }
}
