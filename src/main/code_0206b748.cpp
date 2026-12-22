#include "main/code_0206b748.h"
#include "main/code_0206d444.h"

#pragma thumb off

void SetEffectUniformScaleBySerial(Unk020655e0 *manager, Unk0206a318C *handle, s32 scale) {
    Unk020655e0B *effect;
    for (effect = manager->mUnk_0c; effect; effect = effect->mUnk_360) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            effect->mUnk_2e8 = scale;
            effect->mUnk_2ea = scale;
            effect->mUnk_2ec = scale;
            RefreshEffectScale(effect);
        }
    }
}
