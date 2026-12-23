#include "main/code_0206b748.h"
#include "main/code_0206d444.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectUniformScaleBySerial(Unk020519ccH *manager, Unk0206a318C *handle, s32 scale) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect; effect = effect->mUnk_360) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            effect->mUnk_2e8 = scale;
            effect->mUnk_2ea = scale;
            effect->mUnk_2ec = scale;
            RefreshEffectScale(effect);
        }
    }
}
