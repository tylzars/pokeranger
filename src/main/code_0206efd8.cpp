#include "main/code_0206efd8.h"
#include "main/code_0206b94c.h"

#pragma thumb off

BOOL func_0206efd8(Unk0206a318C *handle) {
    BOOL isSame = FALSE;
    BOOL isUsed = FALSE;
    Unk0206a318B *emitter = handle->mUnk_00;
    if (emitter && emitter->mUnk_00 != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mUnk_4c == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (!isSame) {
        if (emitter == NULL) {
            return FALSE;
        }
        return IsEffectAliveBySerial(emitter->mUnk_58, handle);
    }
    return TRUE;
}
