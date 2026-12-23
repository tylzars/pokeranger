#include "main/code_0206a318.h"

#pragma thumb off

static s32 gNextEffectSerial = 1;

EffectEmitter *AllocEffectEmitter(Unk0206a318 *manager) {
    u32 i;
    u32 count = manager->mUnk_1a;
    for (i = 0; i < count; i++) {
        if (manager->mUnk_04[i].mEffectId == 0) {
            s32 serial = gNextEffectSerial++;
            if (gNextEffectSerial == 0) {
                gNextEffectSerial++;
            }
            manager->mUnk_04[i].mSerial = serial;
            return &manager->mUnk_04[i];
        }
    }
    return NULL;
}
