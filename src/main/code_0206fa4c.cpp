#include "main/code_0206fa4c.h"

#pragma thumb on

void QueueEffectSound(EffectSoundRequest *queue, s32 soundId) {
    s32 i;
    for (i = 0; i < EFFECT_SOUND_QUEUE_COUNT; i++) {
        if (soundId == queue[i].mSoundId) {
            return;
        }
        if (queue[i].mSoundId == 0) {
            queue[i].mSoundId = soundId;
            queue[i].mDelayTimer = EFFECT_SOUND_DELAY;
            return;
        }
    }
}
