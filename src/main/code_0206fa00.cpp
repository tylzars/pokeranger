#include "main/code_0206fa00.h"
#include "main/code_0206f9dc.h"

#pragma thumb on

// Counts down queued sounds in order up to the first ready one, then plays and removes it.
void AdvanceEffectSoundQueue(EffectSoundRequest *queue) {
    s32 i;
    for (i = 0; i < EFFECT_SOUND_QUEUE_COUNT; i++) {
        if (queue[i].mSoundId != 0) {
            if (queue[i].mDelayTimer != 0) {
                queue[i].mDelayTimer = queue[i].mDelayTimer - 1;
            } else {
                PlayEffectSound(queue, queue[i].mSoundId);
                break;
            }
        }
    }
    for (; i < 2; i++) {
        queue[i].mSoundId = queue[i + 1].mSoundId;
        queue[i].mDelayTimer = queue[i + 1].mDelayTimer;
    }
    queue[2].mSoundId = 0;
}
