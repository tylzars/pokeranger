#include "main/code_0206a318.h"

#pragma thumb off

void SetEffectHandle(EffectHandle *handle, EffectEmitter *emitter) {
    handle->mEmitter = emitter;
    if (emitter != NULL) {
        handle->mSerial = emitter->mSerial;
    } else {
        handle->mSerial = 0;
    }
}
