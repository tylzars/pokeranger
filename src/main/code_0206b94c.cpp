#include "main/code_0206b94c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

BOOL IsEffectAliveBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354 && effect->mUnk_339_0 != EFFECT_STATE_FREE) {
            return TRUE;
        }
        effect = effect->mUnk_360;
    }
    return FALSE;
}
