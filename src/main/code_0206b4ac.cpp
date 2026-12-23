#include "main/code_0206b4ac.h"
#include "main/code_0206e29c.h"
#include "main/code_0206e34c.h"

#pragma thumb off

void StopEffectBySerial(EffectMgr *manager, EffectHandle *handle) {
    EffectControl *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mNextEffect) {
        if (handle->mSerial == effect->mSerial) {
            StopActiveEffect(effect);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        EffectEmitter *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mEffectId = 0;
            }
        }
    }
}
