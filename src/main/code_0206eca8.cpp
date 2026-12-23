#include "main/code_0206eca8.h"
#include "main/code_0206b564.h"

#pragma thumb off

BOOL IsEffectTimerZero(Unk0206a318C *handle) {
    BOOL isUsed;
    BOOL isSame;
    EffectEmitter *emitter;
    isSame = FALSE;
    isUsed = FALSE;
    emitter = handle->mEmitter;
    if (emitter && emitter->mEffectId != 0) {
        isUsed = TRUE;
    }
    if (isUsed) {
        if (emitter->mSerial == handle->mUnk_04) {
            isSame = TRUE;
        }
    }
    if (isSame) {
        if (emitter->mDurationTimer == 0) {
            return TRUE;
        }
    } else if (emitter) {
        if (GetEffectLifeBySerial(emitter->mManager, handle) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}
