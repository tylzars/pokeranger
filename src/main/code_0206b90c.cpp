#include "main/code_0206b90c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

BOOL IsEffectFinishingBySerial(EffectMgr *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mSerial && effect->mFinishRequested != 0) {
            return TRUE;
        }
        effect = effect->mNextEffect;
    }
    return FALSE;
}
