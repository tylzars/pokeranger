#include "main/code_0206b4ac.h"
#include "main/code_0206e858.h"

#pragma thumb off

void StopEffect(Unk0206a318C *handle) {
    EffectEmitter *emitter = handle->mEmitter;
    if (emitter != NULL) {
        if (emitter->mManager != NULL) {
            StopEffectBySerial(emitter->mManager, handle);
        }
    }
}
