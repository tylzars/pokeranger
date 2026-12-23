#include "main/code_0206b530.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void RequestEffectFinishBySerial(EffectMgr *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mSerial) {
            effect->mFinishRequested = EFFECT_FINISH_REQUESTED;
        }
        effect = effect->mNextEffect;
    }
}
