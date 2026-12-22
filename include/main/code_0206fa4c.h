#pragma once

#include "types.h"

#define EFFECT_SOUND_QUEUE_COUNT 3
#define EFFECT_SOUND_DELAY 6
// A sound waiting to be played.
typedef struct Unk0206fa4c {
    /* 00 */ u16 mSoundId;
    /* 02 */ u16 mDelayTimer;
} Unk0206fa4c;

void QueueEffectSound(Unk0206fa4c *queue, s32 soundId);
