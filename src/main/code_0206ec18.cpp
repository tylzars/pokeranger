#include "main/code_0206ec18.h"
#include "main/code_0206eefc.h"
#include "main/code_0206b8cc.h"

#pragma thumb off

void SetEffectPos(Unk0206a318C *handle, Vec3 *position) {
    SetEmitterPos(handle, position);
    if (handle->mEmitter != NULL) {
        SetEffectPosBySerial(handle->mEmitter->mManager, handle, position);
    }
}
