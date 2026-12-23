#include "main/code_0206efd8.h"
#include "main/code_0206b94c.h"

#pragma thumb off

BOOL IsEffectAlive(EffectHandle *handle) {
    BOOL isSame = FALSE;
    BOOL isUsed = FALSE;
    EffectEmitter *emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mSerial) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        if (emitter == NULL) {
            return FALSE;
        }
        return IsEffectAliveBySerial(emitter->mManager, handle);
    }
    return TRUE;
}
