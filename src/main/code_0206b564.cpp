#include "main/code_0206b564.h"
#include "main/code_0206e34c.h"

#pragma thumb off

u16 GetEffectLifeBySerial(EffectMgr *manager, Unk0206a318C *handle) {
    EffectControl *effect = manager->mActiveList;
    while (effect != NULL) {
        if (handle->mUnk_04 == effect->mSerial) {
            return effect->mLifeTimer;
        }
        effect = effect->mNextEffect;
    }
    return 0xffff;
}
