#include "main/code_0206b94c.h"

#pragma thumb off

BOOL IsEffectAliveBySerial(Unk020655e0 *manager, Unk0206a318C *handle) {
    Unk020655e0B *effect = manager->mUnk_0c;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354 && effect->mUnk_339_0 != 0) {
            return TRUE;
        }
        effect = effect->mUnk_360;
    }
    return FALSE;
}
