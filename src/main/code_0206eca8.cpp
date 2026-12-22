#include "main/code_0206eca8.h"
#include "main/code_0206b564.h"

#pragma thumb off

int IsEffectTimerZero(Unk0206a318C *handle) {
    BOOL isUsed;
    BOOL isSame;
    Unk0206a318B *emitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mUnk_00;
    if (emitter && emitter->mUnk_00 != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mUnk_4c == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        if (emitter->mUnk_28 == 0) {
            return TRUE;
        }
    } else if (emitter) {
        if (GetEffectLifeBySerial(emitter->mUnk_58, handle) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}
