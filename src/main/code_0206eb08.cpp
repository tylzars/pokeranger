#include "main/code_0206eb08.h"
#include "main/code_0206a318.h"
#include "main/code_0206b748.h"

#pragma thumb off

void SetEffectUniformScale(EffectHandle *handle, s32 scale) {
    SetEmitterUniformScale(handle, scale);
    if (handle->mEmitter != NULL) {
        SetEffectUniformScaleBySerial(handle->mEmitter->mManager, handle, scale);
    }
}
