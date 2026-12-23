#include "main/code_0206b4ac.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopEffectBySerial(Unk020519ccH *manager, Unk0206a318C *handle) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (handle->mUnk_04 == effect->mUnk_354) {
            StopActiveEffect(effect);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        Unk0206e77c *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mUnk_04 == emitter->mSerial) {
                emitter->mEffectId = 0;
            }
        }
    }
}
