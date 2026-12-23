#include "Effect/effect_sound_queue_and_flights.h"
#include "Effect/effect_sound_queue_and_flight.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Effect/active_effect_stop.h"
#include "processor_copy_and_fill_loops.h"
#include "Effect/effect_sound_queue_add.h"
#include "Effect/effect_sound_queue_step.h"
#include "Effect/effect_sound_play.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Sound/stream_and_waza_sound.h"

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

s32 PlayEffectSound(EffectSoundRequest *queue, s32 soundId) {
    if (HasFreeWazaPlayer(gWazaSound) != FALSE) {
        return PlayWazaSound(gWazaSound, soundId);
    }
    return 0;
}

void StopEffectSound(EffectSoundRequest *queue, s32 playingId, s32 unused) {
    StopWazaSound(gWazaSound, playingId);
}
