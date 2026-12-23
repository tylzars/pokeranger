#include "main/code_0206b748.h"
#include "main/code_0206d444.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void SetEffectUniformScaleBySerial(EffectMgr *manager, EffectHandle *handle, s32 scale) {
    EffectControl *effect;
    for (effect = manager->mActiveList; effect; effect = effect->mNextEffect) {
        if (handle->mUnk_04 == effect->mSerial) {
            effect->mEffectScaleX = scale;
            effect->mEffectScaleY = scale;
            effect->mEffectScaleZ = scale;
            RefreshEffectScale(effect);
        }
    }
}
