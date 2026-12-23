#include "main/code_0206efac.h"
#include "main/code_0206b90c.h"

#pragma thumb off

BOOL IsEffectFinishing(EffectHandle *handle) {
    if (handle->mEmitter == NULL) {
        return FALSE;
    }
    return IsEffectFinishingBySerial(handle->mEmitter->mManager, handle);
}
