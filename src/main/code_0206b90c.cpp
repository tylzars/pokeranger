#include "main/code_0206b90c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

BOOL IsEffectFinishingBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354 && effect->mUnk_339_3 != 0) {
            return TRUE;
        }
        effect = effect->mUnk_360;
    }
    return FALSE;
}
