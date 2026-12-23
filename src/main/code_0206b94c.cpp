#include "main/code_0206b94c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

BOOL IsEffectAliveBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mSerial == effect->mSerial && effect->mState != EFFECT_STATE_FREE) {
            return TRUE;
        }
        effect = effect->mNextEffect;
    }
    return FALSE;
}
