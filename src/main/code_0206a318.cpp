#include "main/code_0206a318.h"
#include "main/code_0206e77c.h"

#pragma thumb off

static s32 gNextEffectSerial = 1;

EffectEmitter *AllocEffectEmitter(EffectMgr *manager) {
    u32 i;
    u32 count = manager->mEmitterCount;
    for (i = 0; i < count; i++) {
        if (manager->mEmitters[i].mEffectId == 0) {
            s32 serial = gNextEffectSerial++;
            if (gNextEffectSerial == 0) {
                gNextEffectSerial++;
            }
            manager->mEmitters[i].mSerial = serial;
            return &manager->mEmitters[i];
        }
    }
    return NULL;
}
