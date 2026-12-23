#pragma once

#include "types.h"
#include "Sound/stream_and_waza_sound.h"
#include "Effect/flying_effect.h"

#define EFFECT_SOUND_QUEUE_COUNT 3
#define EFFECT_SOUND_DELAY 6
// A sound waiting to be played.
typedef struct EffectSoundRequest {
    /* 00 */ u16 mSoundId;
    /* 02 */ u16 mDelayTimer;
} EffectSoundRequest;

void QueueEffectSound(EffectSoundRequest *queue, s32 soundId);

void StopEffectSound(EffectSoundRequest *queue, s32 playingId, s32 unused);

s32 PlayEffectSound(EffectSoundRequest *queue, s32 soundId);

void AdvanceEffectSoundQueue(EffectSoundRequest *queue);

void UpdateFlyingEffects(FlyingEffectSet *flyingEffects);
BOOL TryTakeArrivedEffect(FlyingEffectSet *flyingEffects);

struct EffectSoundQueue {
    EffectSoundQueue();
    ~EffectSoundQueue();

    /* 0x00 */ EffectSoundRequest mRequests[3];
};
