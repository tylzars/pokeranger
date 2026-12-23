#include "main/code_0206b4ac.h"
#include "main/code_0206e858.h"

#pragma thumb off

void func_0206e858(Unk0206a318C *handle) {
    Unk0206a318B *emitter = handle->mUnk_00;
    if (emitter != NULL) {
        if (emitter->mUnk_58_p != NULL) {
            StopEffectBySerial(emitter->mUnk_58_p, handle);
        }
    }
}
