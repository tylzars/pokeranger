#include "main/code_0206b530.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RequestEffectFinishBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            effect->mUnk_339_3 = EFFECT_FINISH_REQUESTED;
        }
        effect = effect->mUnk_360;
    }
}
