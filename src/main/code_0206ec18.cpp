#include "main/code_0206ec18.h"
#include "main/code_0206eefc.h"
#include "main/code_0206b8cc.h"

#pragma thumb off

void func_0206ec18(Unk0206a318C *handle, Vec3 *position) {
    SetEmitterPos(handle, position);
    if (handle->mUnk_00 != NULL) {
        SetEffectPosBySerial(handle->mUnk_00->mUnk_58, handle, position);
    }
}
