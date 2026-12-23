#include "main/code_0206eb08.h"
#include "main/code_0206a318.h"
#include "main/code_0206b748.h"

#pragma thumb off

void SetEffectUniformScale(Unk0206a318C *handle, s32 scale) {
    SetEmitterUniformScale(handle, scale);
    if (handle->mUnk_00 != NULL) {
        SetEffectUniformScaleBySerial(handle->mUnk_00->mManager, handle, scale);
    }
}
