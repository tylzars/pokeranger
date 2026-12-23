#include "main/code_0206fa70.h"
#include "main/code_02048acc.h"
#include "main/code_0206e29c.h"
#include "cpu_copy_fill_2.h"

#pragma thumb on

EffectSoundRequest *gEffectSoundQueue;

BOOL TryTakeArrivedEffect(FlyingEffectSet *flyingEffects) {
    if (flyingEffects->mArrivedCount != 0) {
        flyingEffects->mArrivedCount = flyingEffects->mArrivedCount - 1;
        return TRUE;
    }
    return FALSE;
}

void UpdateFlyingEffects(FlyingEffectSet *flyingEffects) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (flyingEffects->mEffects[i].UpdateFlight() != FALSE) {
            flyingEffects->mArrivedCount = flyingEffects->mArrivedCount + 1;
        }
    }
}

EffectSoundQueue::EffectSoundQueue() {
    gEffectSoundQueue = mRequests;
    MI_CpuFill8(this, 0, 12);
}

EffectSoundQueue::~EffectSoundQueue() {
    gEffectSoundQueue = NULL;
}
