#include "main/code_0206b4ac.h"
#include "main/code_0206e29c.h"

#pragma thumb off

void func_0206b4ac(Unk0206b4ac *manager, Unk0206b4acB *handle) {
    Unk020655e0B *effect;
    u32 i;
    for (effect = manager->mActiveList; effect != NULL; effect = effect->mUnk_360) {
        if (handle->mSerial == effect->mUnk_354) {
            StopActiveEffect(effect);
        }
    }
    for (i = 0; i < manager->mEmitterCount; i++) {
        Unk0206b4acC *emitter = &manager->mEmitters[i];
        if (emitter->mEffectId != 0) {
            if (handle->mSerial == emitter->mSerial) {
                emitter->mEffectId = 0;
            }
        }
    }
}
